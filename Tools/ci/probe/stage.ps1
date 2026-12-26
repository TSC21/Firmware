# Fork only, not part of a pull request. The stage for the recording on Windows 11: a clean desktop, a Command Prompt in
# Windows Terminal, a camera, and somebody who types. Every script of the recording starts with it.
$ErrorActionPreference = 'Continue'
$ProgressPreference = 'SilentlyContinue'
foreach ($file in 'Screen.cs', 'Keyboard.cs') { Add-Type -TypeDefinition (Get-Content -Raw -Encoding UTF8 "$PSScriptRoot\$file") }
Add-Type -AssemblyName System.Windows.Forms, System.Drawing
Add-Type -Namespace Native -Name Desktop -MemberDefinition '[DllImport("user32", CharSet = CharSet.Unicode)] public static extern bool SystemParametersInfoW(uint what, uint number, string text, uint flags);'
[Screen]::SetProcessDpiAwarenessContext([IntPtr] -4) | Out-Null
$Out = (New-Item -ItemType Directory -Force shots).FullName

function Save-Screen([string] $Name) {
	$w, $h = [Screen]::Now() -split ' x '; $shot = [Drawing.Bitmap]::new([int] $w, [int] $h)
	[Drawing.Graphics]::FromImage($shot).CopyFromScreen(0, 0, 0, 0, $shot.Size)
	$shot.Save("$Out\$Name.png", [Drawing.Imaging.ImageFormat]::Png); $shot.Dispose(); Write-Host "$Name.png $w x $h"
}

function Set-Value([string] $Key, [string] $Name, $Value) {
	if (-not (Test-Path $Key)) { New-Item -Force $Key | Out-Null }
	try { Set-ItemProperty $Key $Name $Value -ErrorAction Stop } catch { Write-Host "not set: $Key $Name" }
}

# The desktop of a new user, without what Windows and the runner put on it
function Set-Stage([int] $Width, [int] $Height, [string] $Wallpaper) {
	$user = 'HKCU:\Software\Microsoft\Windows\CurrentVersion'; $policy = 'HKLM:\SOFTWARE\Policies\Microsoft'
	Set-Value "$policy\Windows\OOBE" DisablePrivacyExperience 1  # the question that a new user gets, over the whole screen
	Set-Value "$policy\Dsh" AllowNewsAndInterests 0
	Set-Value "$user\PushNotifications" ToastEnabled 0
	Set-Value "$user\UserProfileEngagement" ScoobeSystemSettingEnabled 0
	netsh.exe advfirewall set allprofiles settings inboundusernotification disable | Out-Null # no question about each program that listens
	Set-Value "$user\Search" SearchboxTaskbarMode 0
	Set-Value "$user\Explorer\Advanced" ShowTaskViewButton 0
	Set-Value "$user\Explorer\Advanced" HideIcons 1
	foreach ($name in 'AppsUseLightTheme', 'SystemUsesLightTheme') { Set-Value "$user\Themes\Personalize" $name 0 }
	# Something on this machine starts wsl.exe now and then, which opens a window and asks for an update. Not PX4: it is there before
	foreach ($wsl in Get-CimInstance Win32_Process -Filter "Name = 'wsl.exe'") { Write-Host "wsl.exe since $($wsl.CreationDate), started by $((Get-Process -Id $wsl.ParentProcessId -ErrorAction SilentlyContinue).Name) ($($wsl.ParentProcessId)): $($wsl.CommandLine)" }
	Set-Value 'HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion\Image File Execution Options\wsl.exe' Debugger "$env:SystemRoot\System32\systray.exe"
	Write-Host "screen: $([Screen]::Set($Width, $Height)) $([Screen]::Now())"
	Get-Process WWAHost, UserOOBEBroker, explorer -ErrorAction SilentlyContinue | Stop-Process -Force
	Start-Sleep 6
	if (-not (Get-Process explorer -ErrorAction SilentlyContinue)) { Start-Process explorer.exe; Start-Sleep 8 }
	if ($Wallpaper) { [Native.Desktop]::SystemParametersInfoW(20, 0, $Wallpaper, 3) | Out-Null }
	foreach ($line in [Screen]::Windows()) {
		$window, $process, $class, $place, $title = $line -split "`t"
		if ($class -notin 'Progman', 'WorkerW', 'Shell_TrayWnd', 'Shell_SecondaryTrayWnd') { [Screen]::ShowWindow([IntPtr] [long] $window, 0) | Out-Null; Write-Host "hidden: $line" }
	}
	Get-Process StartMenuExperienceHost -ErrorAction SilentlyContinue | Stop-Process -Force # a new user's start menu opens by itself
	Start-Sleep 2; [Windows.Forms.SendKeys]::SendWait('{ESC}')
	[Screen]::SetCursorPos($Width - 1, [int] ($Height / 2)) | Out-Null
}

# To the front, also if another program has the keyboard: Windows allows it after a key press
function Set-Front([IntPtr] $Window) {
	foreach ($try in 1, 2, 3) { [Windows.Forms.SendKeys]::SendWait('{ESC}'); [Screen]::SetForegroundWindow($Window) | Out-Null; Start-Sleep -Milliseconds 400; if ([Screen]::GetForegroundWindow() -eq $Window) { return } }
	Write-Host 'the window is not in front'
}

# A Command Prompt in Windows Terminal, the way Windows 11 shows it. The variables of the runner stay outside
# $Extra: variables for the programs in it
function Open-Terminal([int] $Columns, [int] $Rows, [double] $FontSize, [string] $Position, [string] $Folder, [string] $LineHeight = '1.12', [hashtable] $Extra = @{}) {
	$app = 'C:\Terminal'
	if (-not (Test-Path $app)) {
		curl.exe -fsSL https://github.com/microsoft/terminal/releases/download/v1.25.3551.0/Microsoft.WindowsTerminal_1.25.3551.0_arm64.zip -o terminal.zip
		Expand-Archive terminal.zip C:\terminal-zip; Move-Item (Get-ChildItem C:\terminal-zip -Directory | Select-Object -First 1).FullName $app
		New-Item -ItemType File "$app\.portable" | Out-Null; New-Item -ItemType Directory -Force "$app\settings" | Out-Null
	}
	$profile = @{ guid = '{0caa0dad-35be-5f56-a8ff-afceeeaa6101}'; name = 'Command Prompt'; commandline = '%SystemRoot%\System32\cmd.exe'; startingDirectory = $Folder; tabTitle = 'Command Prompt'; suppressApplicationTitle = $true; hidden = $false }
	$settings = @{ defaultProfile = $profile.guid; initialCols = $Columns; initialRows = $Rows; initialPosition = $Position; showAdminShield = $false; 'compatibility.reloadEnvironmentVariables' = $false; theme = 'dark'; confirmCloseAllTabs = $false
		profiles = @{ defaults = @{ font = @{ face = 'Cascadia Mono'; size = $FontSize; cellHeight = $LineHeight }; padding = '14, 8, 14, 8'; scrollbarState = 'hidden'; cursorShape = 'bar' }; list = @($profile) }
		disabledProfileSources = @('Windows.Terminal.Wsl', 'Windows.Terminal.Azure', 'Windows.Terminal.PowershellCore', 'Windows.Terminal.SSH', 'Windows.Terminal.VisualStudio') }
	[IO.File]::WriteAllText("$app\settings\settings.json", ($settings | ConvertTo-Json -Depth 6))
	$all = @{}; Get-ChildItem Env: | ForEach-Object { $all[$_.Name] = $_.Value }
	$keep = 'ALLUSERSPROFILE', 'APPDATA', 'CommonProgramFiles', 'CommonProgramFiles(x86)', 'CommonProgramW6432', 'COMPUTERNAME', 'ComSpec', 'HOMEDRIVE', 'HOMEPATH', 'LOCALAPPDATA', 'NUMBER_OF_PROCESSORS', 'OS', 'PATHEXT', 'PROCESSOR_ARCHITECTURE', 'PROCESSOR_IDENTIFIER', 'ProgramData', 'ProgramFiles', 'ProgramFiles(x86)', 'ProgramW6432', 'PUBLIC', 'SystemDrive', 'SystemRoot', 'TEMP', 'TMP', 'USERNAME', 'USERPROFILE', 'windir'
	foreach ($name in @($all.Keys)) { if ($keep -notcontains $name) { Remove-Item -LiteralPath "Env:$name" } }
	$env:Path = "$env:SystemRoot\System32;$env:SystemRoot;$env:SystemRoot\System32\Wbem;$env:SystemRoot\System32\WindowsPowerShell\v1.0;$env:ProgramFiles\Git\cmd;C:\pixi"; $env:PX4_SBOM_DISABLE = 1
	foreach ($name in $Extra.Keys) { Set-Item "Env:$name" $Extra[$name] }
	$terminal = Start-Process "$app\WindowsTerminal.exe" -WorkingDirectory $Folder -PassThru
	foreach ($name in $Extra.Keys) { Remove-Item "Env:$name" }; foreach ($name in $all.Keys) { Set-Item -LiteralPath "Env:$name" $all[$name] }
	for ($i = 0; $i -lt 60; $i++) {
		Start-Sleep 1; $terminal.Refresh()
		$shell = Get-CimInstance Win32_Process -Filter "Name = 'cmd.exe' AND ParentProcessId = $($terminal.Id)" | Select-Object -First 1
		if ($shell -and $terminal.MainWindowHandle -ne 0) { break }
	}
	if (-not $shell) { throw 'no Command Prompt' }
	Start-Sleep 3
	[Keyboard]::Use([int] $shell.ProcessId)
	return $terminal
}

# Types like a person: not evenly, and with a breath before Enter
$random = [Random]::new(7)
function Send-Line([string] $Text, [int] $Pause = 500) {
	foreach ($letter in $Text.ToCharArray()) { [Keyboard]::Type($letter); Start-Sleep -Milliseconds ($random.Next(28, 64) + $(if ($letter -eq ' ') { 45 } else { 0 })) }
	Start-Sleep -Milliseconds $Pause; [Keyboard]::Type("`r")
}

# --- The camera: the whole recording without any loss, 20 pictures per second. Everything that is logged has its time
$script:events = [Collections.Generic.List[string]]::new()
function Start-Camera([string] $Name, [int] $X, [int] $Y, [int] $Width, [int] $Height) {
	$start = [Diagnostics.ProcessStartInfo]::new('C:\ffmpeg\bin\ffmpeg.exe', "-hide_banner -y -f gdigrab -framerate 20 -draw_mouse 0 -offset_x $X -offset_y $Y -video_size ${Width}x$Height -i desktop -c:v libx264rgb -preset ultrafast -qp 0 `"$Out\$Name.mkv`"")
	$start.UseShellExecute = $false; $start.RedirectStandardInput = $true; $start.RedirectStandardError = $true; $start.CreateNoWindow = $true
	$script:camera = [Diagnostics.Process]::Start($start); $script:cameraLog = $camera.StandardError.ReadToEndAsync()
	while (-not (Test-Path "$Out\$Name.mkv") -or (Get-Item "$Out\$Name.mkv").Length -lt 1000) { Start-Sleep -Milliseconds 100; if ($camera.HasExited) { throw $cameraLog.Result } }
	$script:clock = [Diagnostics.Stopwatch]::StartNew(); $script:cameraName = $Name
}
function Stop-Camera {
	Write-Event 'camera stops'; $camera.StandardInput.Write('q'); if (-not $camera.WaitForExit(60000)) { $camera.Kill() }
	[IO.File]::WriteAllText("$Out\$cameraName-ffmpeg.log", $cameraLog.Result); [IO.File]::WriteAllLines("$Out\$cameraName-events.txt", $events)
	Write-Host (($cameraLog.Result -split "`n" | Select-Object -Last 4) -join "`n")
}
function Write-Event([string] $What) { $line = '{0,8:0.00}  {1}' -f $clock.Elapsed.TotalSeconds, $What; $events.Add($line); Write-Host $line }

# Waits until the window shows this text below the last command, and logs when that was
function Wait-Text([string] $Pattern, [int] $Seconds = 60) {
	$end = $clock.Elapsed.TotalSeconds + $Seconds
	while ($clock.Elapsed.TotalSeconds -lt $end) {
		if ([Keyboard]::Screen() -cmatch $Pattern) { Write-Event "seen: $Pattern"; return $true }
		Start-Sleep -Milliseconds 100
	}
	Write-Event "NOT seen: $Pattern"; Write-Host ([Keyboard]::Screen()); return $false
}

# --- Gazebo's window on a computer without a graphics card
# $Ruby: the ruby.exe that runs Gazebo. The DLL lies next to it, and QT_OPENGL_DLL keeps Qt from taking the one of System32
# by its full path (qwindowsglcontext.cpp:170 in Qt 5.15.15). The last variable is for the emulation of x64 on Arm only
function Set-SoftwareOpenGL([string] $Ruby, [string] $Layout) {
	if (-not (Test-Path C:\mesa\opengl32.dll)) {
		curl.exe -fsSL https://github.com/mmozeiko/build-mesa/releases/download/26.3.3/mesa-llvmpipe-x64-26.3.3.7z -o mesa.7z; & 'C:\Program Files\7-Zip\7z.exe' x mesa.7z -oC:\mesa -y | Out-Null
	}
	Copy-Item C:\mesa\opengl32.dll (Split-Path $Ruby) -Force
	$env:QT_OPENGL = 'desktop'; $env:QT_OPENGL_DLL = 'opengl32'; $env:GALLIUM_OVERRIDE_CPU_CAPS = 'sse4.1'
	New-Item -ItemType Directory -Force "$env:USERPROFILE\.gz\sim\8" | Out-Null; Copy-Item $Layout "$env:USERPROFILE\.gz\sim\8\gui.config" -Force
}
