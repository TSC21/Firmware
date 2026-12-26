// Fork only, not part of a pull request.
//
// The screen of Windows for a recording: its resolutions, its windows, and the scaling of the desktop.
// Written for the compiler of Windows PowerShell 5.1, which knows C# 5.
using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;
using System.Text;

public static class Screen
{
	[StructLayout(LayoutKind.Sequential, CharSet = CharSet.Unicode)]
	struct Mode
	{
		[MarshalAs(UnmanagedType.ByValTStr, SizeConst = 32)] public string Device;
		public short SpecVersion, DriverVersion, Size, DriverExtra; public int Fields, X, Y, Orientation, FixedOutput;
		public short Color, Duplex, YResolution, TrueType, Collate;
		[MarshalAs(UnmanagedType.ByValTStr, SizeConst = 32)] public string Form;
		public short LogPixels; public int BitsPerPixel, Width, Height, Flags, Frequency;
		public int IcmMethod, IcmIntent, MediaType, DitherType, Reserved1, Reserved2, PanningWidth, PanningHeight;
	}

	[StructLayout(LayoutKind.Sequential)] public struct Rect { public int Left, Top, Right, Bottom; }

	delegate bool EachWindow(IntPtr window, IntPtr parameter);
	[DllImport("user32", CharSet = CharSet.Unicode)] static extern bool EnumDisplaySettingsW(string device, int number, ref Mode mode);
	[DllImport("user32", CharSet = CharSet.Unicode)] static extern int ChangeDisplaySettingsW(ref Mode mode, int flags);
	[DllImport("user32")] static extern bool EnumWindows(EachWindow each, IntPtr parameter);
	[DllImport("user32")] static extern bool IsWindowVisible(IntPtr window);
	[DllImport("user32", CharSet = CharSet.Unicode)] static extern int GetWindowTextW(IntPtr window, StringBuilder text, int count);
	[DllImport("user32", CharSet = CharSet.Unicode)] static extern int GetClassNameW(IntPtr window, StringBuilder text, int count);
	[DllImport("user32")] static extern uint GetWindowThreadProcessId(IntPtr window, out int process);
	[DllImport("user32")] public static extern bool GetWindowRect(IntPtr window, out Rect rect);
	[DllImport("dwmapi")] static extern int DwmGetWindowAttribute(IntPtr window, int attribute, out Rect rect, int size);
	[DllImport("dwmapi")] static extern int DwmGetWindowAttribute(IntPtr window, int attribute, out int value, int size);
	[DllImport("user32")] public static extern bool MoveWindow(IntPtr window, int x, int y, int width, int height, bool repaint);
	[DllImport("user32")] public static extern bool SetForegroundWindow(IntPtr window);
	[DllImport("user32")] public static extern bool ShowWindow(IntPtr window, int how);
	[DllImport("user32")] public static extern IntPtr GetForegroundWindow();
	[DllImport("user32")] public static extern bool SetProcessDpiAwarenessContext(IntPtr context);
	[DllImport("user32")] public static extern bool SetCursorPos(int x, int y);
	[DllImport("user32")] public static extern uint GetDpiForSystem();

	static Mode Empty() { Mode mode = new Mode(); mode.Size = (short)Marshal.SizeOf(typeof(Mode)); return mode; }

	public static string Now() { Mode mode = Empty(); EnumDisplaySettingsW(null, -1, ref mode); return mode.Width + " x " + mode.Height; }

	public static string[] Modes()
	{
		List<string> all = new List<string>(); Mode mode = Empty();
		for (int i = 0; EnumDisplaySettingsW(null, i, ref mode); i++) { string text = mode.Width + "x" + mode.Height; if (!all.Contains(text)) { all.Add(text); } }
		return all.ToArray();
	}

	// 0 if it has worked
	public static int Set(int width, int height)
	{
		Mode mode = Empty(); EnumDisplaySettingsW(null, -1, ref mode);
		mode.Width = width; mode.Height = height; mode.Fields = 0x80000 | 0x100000; // DM_PELSWIDTH, DM_PELSHEIGHT
		return ChangeDisplaySettingsW(ref mode, 0);
	}

	// Every window that one sees: handle, process, class, place without the invisible frame, title
	public static string[] Windows()
	{
		List<string> all = new List<string>();
		EnumWindows(delegate(IntPtr window, IntPtr parameter) {
			int hidden = 0; DwmGetWindowAttribute(window, 14, out hidden, 4); // DWMWA_CLOAKED
			if (!IsWindowVisible(window) || hidden != 0) { return true; }
			StringBuilder title = new StringBuilder(200), name = new StringBuilder(200); GetWindowTextW(window, title, 200); GetClassNameW(window, name, 200);
			int process; GetWindowThreadProcessId(window, out process); Rect r; if (DwmGetWindowAttribute(window, 9, out r, 16) != 0) { GetWindowRect(window, out r); }
			all.Add(window + "\t" + process + "\t" + name + "\t" + r.Left + "," + r.Top + " " + (r.Right - r.Left) + "x" + (r.Bottom - r.Top) + "\t" + title);
			return true;
		}, IntPtr.Zero);
		return all.ToArray();
	}

	// Moves a window so that what one sees of it has this place and size
	public static void Place(IntPtr window, int x, int y, int width, int height)
	{
		ShowWindow(window, 1); MoveWindow(window, x, y, width, height, true); System.Threading.Thread.Sleep(300);
		Rect all, seen; GetWindowRect(window, out all); if (DwmGetWindowAttribute(window, 9, out seen, 16) != 0) { return; }
		int left = seen.Left - all.Left, top = seen.Top - all.Top, right = all.Right - seen.Right, bottom = all.Bottom - seen.Bottom;
		MoveWindow(window, x - left, y - top, width + left + right, height + top + bottom, true);
	}

	// Moves the next window with this title to its place as soon as it exists. A program opens it where it wants
	public static void PlaceWhenItOpens(string title, int x, int y, int width, int height)
	{
		System.Threading.Thread thread = new System.Threading.Thread(delegate() {
			for (int seen = 0; seen < 300; System.Threading.Thread.Sleep(10)) {
				IntPtr found = IntPtr.Zero;
				EnumWindows(delegate(IntPtr window, IntPtr parameter) {
					StringBuilder text = new StringBuilder(200); GetWindowTextW(window, text, 200);
					if (text.ToString() == title) { found = window; return false; }
					return true;
				}, IntPtr.Zero);
				if (found == IntPtr.Zero) { continue; }
				Rect r; GetWindowRect(found, out r); seen++; // 7 pixels of the frame are invisible on the left, right and below
				if (r.Left != x - 7 || r.Top != y || r.Right - r.Left != width + 14 || r.Bottom - r.Top != height + 7) { MoveWindow(found, x - 7, y, width + 14, height + 7, true); }
			}
		});
		thread.IsBackground = true; thread.Start();
	}
}
