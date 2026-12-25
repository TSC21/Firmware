// Fork only, not part of a pull request.
//
// Opens console windows, types into them and reads their screen, as a person does. Nothing is
// redirected, so the programs in the window see an ordinary console. Written for the compiler of
// Windows PowerShell 5.1, which knows C# 5.
using System;
using System.ComponentModel;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading;

public static class Keyboard
{
	[StructLayout(LayoutKind.Sequential)]
	struct Coord { public short X, Y; }

	[StructLayout(LayoutKind.Sequential)]
	struct ScreenInfo { public Coord Size, Cursor; public ushort Attributes; public short Left, Top, Right, Bottom; public Coord Maximum; }

	// INPUT_RECORD with a KEY_EVENT_RECORD
	[StructLayout(LayoutKind.Sequential)]
	struct KeyRecord { public ushort Type, Padding; public int Down; public ushort Repeat, Key, Scan, Character; public uint State; }

	[StructLayout(LayoutKind.Sequential, CharSet = CharSet.Unicode)]
	struct StartupInfo
	{
		public int Size; public string Reserved, Desktop, Title;
		public int X, Y, Width, Height, Columns, Rows, Fill, Flags; public short Show, Reserved2;
		public IntPtr Reserved3, Input, Output, Error;
	}

	[StructLayout(LayoutKind.Sequential)]
	struct ProcessInfo { public IntPtr Process, Thread; public int ProcessId, ThreadId; }

	[DllImport("kernel32", SetLastError = true)] static extern bool FreeConsole();
	[DllImport("kernel32", SetLastError = true)] static extern bool AttachConsole(int process);
	[DllImport("kernel32", SetLastError = true)] static extern bool SetConsoleCtrlHandler(IntPtr handler, bool add);
	[DllImport("kernel32", SetLastError = true)] static extern bool GenerateConsoleCtrlEvent(uint what, uint group);
	[DllImport("kernel32", SetLastError = true)] static extern bool CloseHandle(IntPtr handle);
	[DllImport("kernel32", SetLastError = true)] static extern bool GetConsoleMode(IntPtr handle, out uint mode);
	[DllImport("kernel32", SetLastError = true)] static extern bool SetConsoleScreenBufferSize(IntPtr handle, Coord size);
	[DllImport("kernel32", SetLastError = true)] static extern bool GetConsoleScreenBufferInfo(IntPtr handle, out ScreenInfo info);
	[DllImport("kernel32", SetLastError = true)] static extern bool WriteConsoleInputW(IntPtr handle, KeyRecord[] records, int count, out int written);
	[DllImport("kernel32", SetLastError = true, CharSet = CharSet.Unicode)] static extern bool ReadConsoleOutputCharacterW(IntPtr handle, [Out] char[] text, int count, Coord from, out int read);
	[DllImport("kernel32", SetLastError = true, CharSet = CharSet.Unicode)] static extern IntPtr CreateFileW(string name, uint access, uint share, IntPtr security, uint disposition, uint flags, IntPtr template);
	[DllImport("kernel32", SetLastError = true, CharSet = CharSet.Unicode)] static extern bool CreateProcessW(string application, StringBuilder command, IntPtr processSecurity, IntPtr threadSecurity, bool inherit, uint flags, IntPtr environment, string folder, ref StartupInfo start, out ProcessInfo process);
	[DllImport("user32", CharSet = CharSet.Unicode)] static extern short VkKeyScanW(char character);
	[DllImport("user32")] static extern uint MapVirtualKeyW(uint code, uint type);

	static readonly IntPtr Invalid = new IntPtr(-1);
	static IntPtr input = Invalid, output = Invalid;

	// A new window, as from the start menu. Returns the id of its process
	public static int Open(string command, string folder)
	{
		StartupInfo start = new StartupInfo();
		start.Size = Marshal.SizeOf(typeof(StartupInfo));
		ProcessInfo process;

		// a program inherits whether Ctrl+C is ignored
		SetConsoleCtrlHandler(IntPtr.Zero, false);
		bool started = CreateProcessW(null, new StringBuilder(command), IntPtr.Zero, IntPtr.Zero, false, 0x10 /* CREATE_NEW_CONSOLE */, IntPtr.Zero, folder, ref start, out process);
		int error = Marshal.GetLastWin32Error();
		SetConsoleCtrlHandler(IntPtr.Zero, true);

		if (!started) { throw new Win32Exception(error, command); }

		CloseHandle(process.Thread);
		CloseHandle(process.Process);
		return process.ProcessId;
	}

	// All other functions mean the window of this process
	public static void Use(int process)
	{
		Leave();

		for (int i = 0; !AttachConsole(process); i++) {
			if (i == 100) { throw new Win32Exception(Marshal.GetLastWin32Error(), "the window of process " + process); }

			Thread.Sleep(100);
		}

		SetConsoleCtrlHandler(IntPtr.Zero, true); // Ctrl+C is for the programs of the window
		input = CreateFileW("CONIN$", 0xC0000000, 3, IntPtr.Zero, 3, 0, IntPtr.Zero);
		output = CreateFileW("CONOUT$", 0xC0000000, 3, IntPtr.Zero, 3, 0, IntPtr.Zero);

		if (input == Invalid || output == Invalid) { throw new Win32Exception(Marshal.GetLastWin32Error(), "CONIN$, CONOUT$"); }

		// so that nothing scrolls away while it is read. Most windows have this size
		ScreenInfo info = Info();

		if (info.Size.Y < 9000) {
			info.Size.Y = 9000;

			if (!SetConsoleScreenBufferSize(output, info.Size)) { throw new Win32Exception(Marshal.GetLastWin32Error(), "SetConsoleScreenBufferSize"); }
		}
	}

	public static void Leave()
	{
		if (input != Invalid) { CloseHandle(input); }

		if (output != Invalid) { CloseHandle(output); }

		input = output = Invalid;
		FreeConsole();
	}

	public static void Type(string text)
	{
		KeyRecord[] records = new KeyRecord[2 * text.Length];

		for (int i = 0; i < text.Length; i++) {
			short code = VkKeyScanW(text[i]);
			bool known = code != -1;
			uint state = 0;

			if (known && (code & 0x100) != 0) { state |= 0x10; } // SHIFT_PRESSED

			if (known && (code & 0x200) != 0) { state |= 0x08; } // LEFT_CTRL_PRESSED

			if (known && (code & 0x400) != 0) { state |= 0x02; } // LEFT_ALT_PRESSED

			for (int down = 1; down >= 0; down--) {
				KeyRecord record = new KeyRecord();
				record.Type = 1; // KEY_EVENT
				record.Down = down;
				record.Repeat = 1;
				record.Key = (ushort)(known ? code & 0xff : 0);
				record.Scan = (ushort)MapVirtualKeyW(record.Key, 0);
				record.Character = text[i];
				record.State = state;
				records[2 * i + 1 - down] = record;
			}
		}

		// The buffer takes any number of events, but a program may read slowly
		for (int first = 0; first < records.Length;) {
			KeyRecord[] part = new KeyRecord[Math.Min(64, records.Length - first)];
			Array.Copy(records, first, part, 0, part.Length);
			int written;

			if (!WriteConsoleInputW(input, part, part.Length, out written) || written == 0) { throw new Win32Exception(Marshal.GetLastWin32Error(), "WriteConsoleInput"); }

			first += written;
		}
	}

	// A key without a character, such as an arrow
	public static void Press(int key)
	{
		KeyRecord[] records = new KeyRecord[2];

		for (int i = 0; i < 2; i++) {
			records[i].Type = 1; // KEY_EVENT
			records[i].Down = 1 - i;
			records[i].Repeat = 1;
			records[i].Key = (ushort)key;
			records[i].Scan = (ushort)MapVirtualKeyW((uint)key, 0);
			records[i].State = 0x100; // ENHANCED_KEY
		}

		int written;

		if (!WriteConsoleInputW(input, records, 2, out written)) { throw new Win32Exception(Marshal.GetLastWin32Error(), "WriteConsoleInput"); }
	}

	// What the window does with these keys: a signal for all its programs, or a character if one of
	// them has switched the signal off
	public static string CtrlC()
	{
		uint mode;

		if (!GetConsoleMode(input, out mode)) { throw new Win32Exception(Marshal.GetLastWin32Error(), "GetConsoleMode"); }

		if ((mode & 1) != 0) { // ENABLE_PROCESSED_INPUT
			if (!GenerateConsoleCtrlEvent(0, 0)) { throw new Win32Exception(Marshal.GetLastWin32Error(), "GenerateConsoleCtrlEvent"); }

			return "signal";
		}

		Type("\x03");
		return "character";
	}

	static ScreenInfo Info()
	{
		ScreenInfo info;

		if (!GetConsoleScreenBufferInfo(output, out info)) { throw new Win32Exception(Marshal.GetLastWin32Error(), "GetConsoleScreenBufferInfo"); }

		return info;
	}

	// The row of the cursor
	public static int Row { get { return Info().Cursor.Y; } }

	// The screen from this row to the cursor
	public static string Read(int row)
	{
		return Rows(row, Info().Cursor.Y);
	}

	// Everything that the window shows now, for programs that draw on it and may use a screen of their own
	public static string Screen()
	{
		CloseHandle(output);
		output = CreateFileW("CONOUT$", 0xC0000000, 3, IntPtr.Zero, 3, 0, IntPtr.Zero);
		ScreenInfo info = Info();
		return Rows(info.Top, info.Bottom);
	}

	static string Rows(int row, int last)
	{
		ScreenInfo info = Info();
		StringBuilder text = new StringBuilder();
		char[] line = new char[info.Size.X];

		for (; row <= last; row++) {
			Coord from = new Coord();
			from.Y = (short)row;
			int read;

			if (!ReadConsoleOutputCharacterW(output, line, line.Length, from, out read)) { throw new Win32Exception(Marshal.GetLastWin32Error(), "ReadConsoleOutputCharacter"); }

			text.Append(new string(line, 0, read).TrimEnd()).Append('\n');
		}

		return text.ToString();
	}
}
