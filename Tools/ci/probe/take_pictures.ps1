# Fork only, not part of a pull request.
#
# Takes the screenshots of docs/en/dev_setup/dev_env_windows_native.md on a real Windows desktop. It follows the guide
# and types what a reader types, so the pictures show nothing that the guide does not say.
#
# Before: the repository is in -Folder, pixi is on PATH, and px4_sitl_sih is built.
# After:  <Out>\px4_and_qgroundcontrol.png   the first flight, for the section "Build PX4 and Fly"
#         <Out>\multiple_instances.png       two vehicles in QGroundControl, for "Multiple Instances"
#         <Out>\screen-*.png                 the whole screen at each step, to see what went wrong
param(
	[string] $Folder = 'C:\px4',
	[string] $Out = 'pictures',
	[string] $QgcVersion = 'v5.1.5',
	[switch] $SoftwareOpenGL # QGroundControl's "GPU Safe Mode", if its window stays empty without a GPU
)
$ErrorActionPreference = 'Stop'
$Out = (New-Item -ItemType Directory -Force $Out).FullName
Add-Type -AssemblyName System.Windows.Forms, System.Drawing, Microsoft.VisualBasic
Add-Type -Namespace Native -Name Window -MemberDefinition @'
[DllImport("user32.dll")] public static extern bool MoveWindow(IntPtr window, int x, int y, int width, int height, bool repaint);
[DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr window);
[DllImport("user32.dll")] public static extern bool SetProcessDPIAware();
'@
[Native.Window]::SetProcessDPIAware() | Out-Null

# The width of the picture in the guide is 688, 1200 is sharp enough on a high-resolution display and stays small
function Save-Region([string] $Name, [int] $X, [int] $Y, [int] $Width, [int] $Height, [int] $ScaledWidth = 0) {
	$shot = [Drawing.Bitmap]::new($Width, $Height)
	$graphics = [Drawing.Graphics]::FromImage($shot)
	$graphics.CopyFromScreen($X, $Y, 0, 0, $shot.Size)
	if ($ScaledWidth) {
		$scaled = [Drawing.Bitmap]::new($ScaledWidth, [int] ($Height * $ScaledWidth / $Width))
		$graphics = [Drawing.Graphics]::FromImage($scaled)
		$graphics.InterpolationMode = 'HighQualityBicubic'
		$graphics.DrawImage($shot, 0, 0, $scaled.Width, $scaled.Height)
		$shot = $scaled
	}
	$shot.Save("$Out\$Name.png", [Drawing.Imaging.ImageFormat]::Png)
	Write-Host "$Name.png $($shot.Width) x $($shot.Height)"
}

function Wait-Window([Diagnostics.Process] $Process, [int] $Seconds = 90) {
	for ($i = 0; $i -lt $Seconds; $i++) {
		$Process.Refresh()
		if ($Process.HasExited) { throw "$($Process.ProcessName) has ended with $($Process.ExitCode)" }
		if ($Process.MainWindowHandle -ne 0) { return $Process.MainWindowHandle }
		Start-Sleep 1
	}
	throw 'No window'
}

# A new PowerShell window that runs the commands of the guide and stays open
function Open-PowerShell([string] $Commands) {
	Start-Process powershell.exe -PassThru -WorkingDirectory C:\ -ArgumentList '-NoLogo', '-NoProfile', '-NoExit', '-Command', $Commands
}

function Send-Text([IntPtr] $Window, [string] $Text) {
	[Native.Window]::SetForegroundWindow($Window) | Out-Null
	Start-Sleep -Milliseconds 500
	[Windows.Forms.SendKeys]::SendWait("$Text{ENTER}")
}

# Asks the running px4 until the answer has the text
function Wait-Px4([string] $Command, [string] $Text, [int] $Instance = 0, [int] $Seconds = 120) {
	$name, [string[]] $arguments = $Command -split ' ' # a plain string would be passed letter by letter
	for ($i = 0; $i -lt $Seconds; $i++) {
		$answer = & "$Folder\build\px4_sitl_sih\bin\px4-$name.exe" --instance $Instance @arguments 2>&1 | Out-String
		if ($answer -match $Text) { return }
		Start-Sleep 1
	}
	throw "px4-$Command never said $Text`n$answer"
}

# 1. The screen: 1920 x 1080, nothing else on it
Set-DisplayResolution -Width 1920 -Height 1080 -Force
Start-Sleep 3

# 2. QGroundControl, without its question about units at the first start (prompt 3)
$installer = "$env:TEMP\qgc.exe"
curl.exe --fail --location --silent --show-error --output $installer "https://github.com/mavlink/qgroundcontrol/releases/download/$QgcVersion/QGroundControl-installer-AMD64.exe"
Start-Process $installer '/S' -Wait
New-Item -ItemType Directory -Force "$env:APPDATA\QGroundControl" | Out-Null
Set-Content -Encoding ASCII "$env:APPDATA\QGroundControl\QGroundControl.ini" "[General]`r`nfirstRunPromptIdsShown=3"
$start = @{ FilePath = "$env:ProgramFiles\QGroundControl\bin\QGroundControl.exe"; PassThru = $true }
if ($SoftwareOpenGL) { $start.ArgumentList = '-swrast' }
$qgc = Start-Process @start
$qgcWindow = Wait-Window $qgc
Start-Sleep 15
Save-Region 'screen-1-qgroundcontrol' 0 0 1920 1080

# 3. The guide: build and start PX4, and take off when it is ready
$px4 = Open-PowerShell "cd $Folder"
$px4Window = Wait-Window $px4
Start-Sleep 2
Send-Text $px4Window 'pixi run -m Tools\setup\windows powershell'
Start-Sleep 10
Send-Text $px4Window 'make px4_sitl_sih sihsim_quadx'
[Native.Window]::MoveWindow($px4Window, 0, 0, 900, 1040, $true) | Out-Null
[Native.Window]::MoveWindow($qgcWindow, 900, 0, 1020, 1040, $true) | Out-Null
Wait-Px4 'commander check' 'Preflight check: OK|Prearm check: OK'
Start-Sleep 10 # QGroundControl loads the parameters and the map
Send-Text $px4Window 'commander takeoff'
Wait-Px4 'listener vehicle_land_detected' 'landed: False'
Start-Sleep 8 # until it hovers
Save-Region 'screen-2-first-flight' 0 0 1920 1080
Save-Region 'px4_and_qgroundcontrol' 0 0 1920 1040 1200

# 4. A second vehicle, 30 m north of the first one, so that the two do not cover each other on the map
$second = Open-PowerShell "cd $Folder; `$env:PX4_SIM_MODEL = 'sihsim_quadx'; `$env:PX4_HOME_LAT = '47.398012'; .\build\px4_sitl_sih\bin\px4.exe -i 1"
$secondWindow = Wait-Window $second
Wait-Px4 'commander check' 'Preflight check: OK|Prearm check: OK' 1
Start-Sleep 10
Send-Text $secondWindow 'commander takeoff'
Wait-Px4 'listener vehicle_land_detected' 'landed: False' 1
Start-Sleep 8
[Native.Window]::SetForegroundWindow($qgcWindow) | Out-Null
Start-Sleep 2
Save-Region 'screen-3-two-vehicles' 0 0 1920 1080
Save-Region 'multiple_instances' 900 0 1020 1040 900

foreach ($instance in 1, 0) { & "$Folder\build\px4_sitl_sih\bin\px4-shutdown.exe" --instance $instance | Out-Null }
Stop-Process -Id $qgc.Id, $px4.Id, $second.Id -ErrorAction SilentlyContinue # only what this script has opened
