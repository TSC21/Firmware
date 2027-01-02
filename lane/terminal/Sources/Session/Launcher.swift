// A native macOS terminal for a single hosted simulator run.
// The driver's stdin is only a source of keystrokes. The shell runs inside SwiftTerm's PTY.
import AppKit
import SwiftTerm

final class SessionView: LocalProcessTerminalView {
    var bytes = [[Any]]()
    var finished = false
    var closing = false

    override func dataReceived(slice: ArraySlice<UInt8>) {
        if !finished {
            bytes.append([Date().timeIntervalSince1970, Data(slice).base64EncodedString()])
        }
        super.dataReceived(slice: slice)
    }

    override func processTerminated(_ source: LocalProcess, exitCode: Int32?) {
        super.processTerminated(source, exitCode: exitCode)
        exit(closing && exitCode == 0 ? 0 : 1)
    }
}

@MainActor
final class Recorder: NSObject, NSApplicationDelegate {
    let terminal = SessionView(frame: NSRect(x: 0, y: 0, width: 800, height: 400))
    let output = URL(fileURLWithPath: CommandLine.arguments[1], isDirectory: true)
    let columns = 54, rows = 14, padding: CGFloat = 12
    var window: NSWindow!
    var timer: Timer?
    var frames = [[Any]]()
    var width = 0, height = 0, bar = 0
    var signalled = false

    func applicationDidFinishLaunching(_ notification: Notification) {
        let background = NSColor(srgbRed: 0.99, green: 0.99, blue: 1.0, alpha: 1)
        terminal.font = NSFont(name: "Menlo", size: 23) ?? NSFont.monospacedSystemFont(ofSize: 23, weight: .regular)
        terminal.resize(cols: columns, rows: rows)
        let ideal = terminal.getOptimalFrameSize().integral
        let content = NSRect(origin: .zero, size: NSSize(width: ideal.width + 2 * padding, height: ideal.height + 2 * padding))
        window = NSWindow(contentRect: content, styleMask: [.titled, .closable, .miniaturizable, .resizable],
                          backing: .buffered, defer: false)
        window.title = "MAVSDK — SwiftTerm"
        window.backgroundColor = background
        window.appearance = NSAppearance(named: .aqua)
        window.contentView!.addSubview(terminal)
        terminal.frame = ideal.offsetBy(dx: padding, dy: padding)
        terminal.resize(cols: columns, rows: rows)
        terminal.nativeBackgroundColor = background
        terminal.nativeForegroundColor = NSColor(srgbRed: 0.09, green: 0.13, blue: 0.22, alpha: 1)
        terminal.caretColor = NSColor(srgbRed: 0.31, green: 0.27, blue: 0.85, alpha: 1)
        window.center()
        window.makeKeyAndOrderFront(nil)
        window.makeFirstResponder(terminal)
        NSApp.activate(ignoringOtherApps: true)

        let size = terminal.getWindowSize()
        precondition(Int(size.ws_col) == columns && Int(size.ws_row) == rows)
        let env = ProcessInfo.processInfo.environment
        let child = [
            "PATH=" + env["PATH"]!, "HOME=" + output.path, "HISTFILE=/dev/null", "LANG=en_US.UTF-8",
            "TERM=xterm-256color", "PS1=$ ", "BASH_SILENCE_DEPRECATION_WARNING=1",
            "PYTHON_BASIC_REPL=1", "PYTHON_COLORS=0", "CONNECTED=" + output.appendingPathComponent("connected").path,
            "URL=udpin://127.0.0.1:14540"
        ]
        terminal.startProcess(executable: "/bin/bash", args: ["--noprofile", "--norc", "-i"], environment: child)
        precondition(terminal.process.running)
        timer = Timer.scheduledTimer(timeInterval: 0.08, target: self, selector: #selector(snapshot), userInfo: nil, repeats: true)
        FileHandle.standardInput.readabilityHandler = { handle in
            let bytes = handle.availableData
            if bytes.isEmpty { handle.readabilityHandler = nil }
            DispatchQueue.main.async {
                if bytes.isEmpty {
                    self.finish()
                } else {
                    self.terminal.send(data: Array(bytes)[...])
                }
            }
        }
    }

    @objc func snapshot() {
        // Use only this window's own AppKit view tree, including its native title bar when available.
        let content = window.contentView!
        let view = content.superview ?? content
        precondition(view.window === window)
        window.displayIfNeeded()
        let bounds = view.bounds
        guard let bitmap = view.bitmapImageRepForCachingDisplay(in: bounds) else { exit(3) }
        let stamp = Date().timeIntervalSince1970
        view.cacheDisplay(in: bounds, to: bitmap)
        guard let png = bitmap.representation(using: .png, properties: [:]) else { exit(4) }
        if frames.isEmpty {
            width = bitmap.pixelsWide
            height = bitmap.pixelsHigh
            bar = Int(((bounds.height - content.bounds.height) * CGFloat(height) / bounds.height).rounded())
        }
        precondition(width == bitmap.pixelsWide && height == bitmap.pixelsHigh)
        let file = String(format: "terminal/%05d.png", frames.count)
        try! png.write(to: output.appendingPathComponent(file), options: .atomic)
        frames.append([stamp, file])
        if !signalled && !terminal.bytes.isEmpty {
            signalled = true
            try! Data("ready".utf8).write(to: output.appendingPathComponent("terminal-ready"))
        }
    }

    func finish() {
        timer?.invalidate()
        snapshot()
        terminal.finished = true
        precondition(signalled && frames.count > 1)
        let meta: [String: Any] = [
            "application": "SwiftTerm", "version": "1.15.0", "columns": columns, "rows": rows,
            "width": width, "height": height, "padding": padding, "titlebar": bar > 0, "bar_pixels": bar,
            "frames": frames, "video_starts": frames[0][0]
        ]
        try! JSONSerialization.data(withJSONObject: meta).write(to: output.appendingPathComponent("terminal.json"))
        try! JSONSerialization.data(withJSONObject: terminal.bytes).write(to: output.appendingPathComponent("shell.json"))
        // The capture has ended at the last prompt. Leave the Python interpreter and then the shell.
        terminal.closing = true
        terminal.send(data: [4])
        DispatchQueue.main.asyncAfter(deadline: .now() + 1) {
            self.terminal.send(data: [4])
        }
    }
}

@main
enum Launcher {
    @MainActor
    static func main() {
        guard CommandLine.arguments.count == 2, ProcessInfo.processInfo.environment["GITHUB_ACTIONS"] == "true" else { exit(2) }
        let app = NSApplication.shared
        let recorder = Recorder()
        app.setActivationPolicy(.regular)
        app.delegate = recorder
        withExtendedLifetime(recorder) {
            app.run()
        }
    }
}
