import XCTest

final class FlightUITests: XCTestCase {
    @MainActor
    func testFlight() {
        continueAfterFailure = false
        let app = XCUIApplication(bundleIdentifier: "org.px4.sitl.flight")
        app.launch()

        for name in ["takeoff", "out", "back", "land"] {
            let button = app.buttons[name]
            XCTAssertTrue(button.waitForExistence(timeout: 45), "Missing control: \(name)")
            let deadline = Date().addingTimeInterval(70)
            while !button.isEnabled && Date() < deadline {
                Thread.sleep(forTimeInterval: 0.2)
            }
            XCTAssertTrue(button.isEnabled && button.isHittable, "Unavailable control: \(name)")
            Thread.sleep(forTimeInterval: name == "takeoff" ? 4.0 : 0.8)
            button.press(forDuration: 0.4)
        }

        let mode = app.staticTexts["flight-mode"]
        let deadline = Date().addingTimeInterval(50)
        while mode.label != "Landed" && Date() < deadline {
            Thread.sleep(forTimeInterval: 0.2)
        }
        XCTAssertEqual(mode.label, "Landed")
        Thread.sleep(forTimeInterval: 4.0)
    }
}
