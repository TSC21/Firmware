# Fork only, not part of a pull request.
#
# Takes the screenshots of docs/en/dev_setup/dev_env_windows_native.md on a real Windows desktop. It types what a reader
# types, so the pictures show nothing that the guide does not say. The reader is a standard user, who has cloned and built
# PX4 himself: an administrator's window has "Administrator:" in its title, and only a clone with the tags of PX4 has a
# version, without which QGroundControl covers the map with a warning.
#
# Needs pixi in C:\pixi, and Keyboard.cs of agent rev-build next to this file. Writes to -Out:
#   screen-1-qgroundcontrol.png, screen-2-first-flight.png, screen-3-two-vehicles.png   the whole screen, 1920 x 1080
# The pictures of the guide are cut from them: the first 1040 rows, without the task bar.
param(
	[Parameter(Mandatory)] [string] $Repository,
	[Parameter(Mandatory)] [string] $Branch,
	[string] $Folder = 'C:\px4',
	[string] $Out = 'pictures',
	[string] $QgcVersion = 'v5.1.5'
)
$ErrorActionPreference = 'Stop'
$Out = (New-Item -ItemType Directory -Force $Out).FullName
$bin = "$Folder\build\px4_sitl_sih\bin"
Add-Type -AssemblyName System.Windows.Forms, System.Drawing
Add-Type -Namespace Native -Name Window -MemberDefinition @'
[DllImport("user32.dll")] public static extern bool MoveWindow(IntPtr window, int x, int y, int width, int height, bool repaint);
[DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr window);
[DllImport("user32.dll")] public static extern bool SetProcessDPIAware();
'@
[Native.Window]::SetProcessDPIAware() | Out-Null

function Save-Screen([string] $Name) {
	$shot = [Drawing.Bitmap]::new(1920, 1080)
	[Drawing.Graphics]::FromImage($shot).CopyFromScreen(0, 0, 0, 0, $shot.Size)
	$shot.Save("$Out\$Name.png", [Drawing.Imaging.ImageFormat]::Png)
	Write-Host "$Name.png"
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

# Windows has 7 invisible pixels left, right and below the frame that one sees
function Set-Place([IntPtr] $Window, [int] $X, [int] $Width) {
	[Native.Window]::MoveWindow($Window, $X - 7, 0, $Width + 14, 1047, $true) | Out-Null
}

function Send-Keys([IntPtr] $Window, [string] $Keys) {
	[Native.Window]::SetForegroundWindow($Window) | Out-Null
	Start-Sleep -Milliseconds 700
	[Windows.Forms.SendKeys]::SendWait($Keys)
}

# Types a command and waits for its effect. Keys that arrive while a program starts can get lost, then it types again
function Send-Command([IntPtr] $Window, [string] $Text, [scriptblock] $Worked, [int] $Seconds = 60) {
	foreach ($try in 1, 2, 3) {
		Send-Keys $Window "$Text{ENTER}"
		for ($i = 0; $i -lt $Seconds; $i++) {
			if (& $Worked) { return }
			Start-Sleep 1
		}
		Write-Host "typed $try time(s) without effect: $Text"
	}
	throw "without effect: $Text"
}

# --- The reader: a standard user with the variables that Windows gives him, and pixi on PATH (from newcomer.ps1)
$password = ConvertTo-SecureString -AsPlainText -Force ('aA1!' + [guid]::NewGuid())
New-LocalUser reader -Password $password | Out-Null
Add-LocalGroupMember Users reader
$credential = [pscredential]::new('reader', $password)
$shared = (New-Item -ItemType Directory -Force C:\Users\Public\reader).FullName
Copy-Item "$PSScriptRoot\Keyboard.cs" $shared
$variables = @'
$ProgressPreference = 'SilentlyContinue'
$keep = 'ALLUSERSPROFILE', 'CommonProgramFiles', 'CommonProgramFiles(x86)', 'CommonProgramW6432', 'COMPUTERNAME', 'ComSpec', 'NUMBER_OF_PROCESSORS', 'OS', 'PATHEXT', 'PROCESSOR_ARCHITECTURE', 'PROCESSOR_IDENTIFIER', 'ProgramData', 'ProgramFiles', 'ProgramFiles(x86)', 'ProgramW6432', 'PSModulePath', 'PUBLIC', 'SystemDrive', 'SystemRoot', 'windir'
foreach ($variable in @(Get-ChildItem Env:)) { if ($keep -notcontains $variable.Name) { Remove-Item -LiteralPath "Env:$($variable.Name)" } }
$env:USERNAME = [Environment]::UserName
$id = [Security.Principal.WindowsIdentity]::GetCurrent().User.Value
$env:USERPROFILE = (Get-ItemProperty "HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion\ProfileList\$id").ProfileImagePath
$env:APPDATA = "$env:USERPROFILE\AppData\Roaming"
$env:LOCALAPPDATA = "$env:USERPROFILE\AppData\Local"
$env:TEMP = $env:TMP = "$env:LOCALAPPDATA\Temp"
$env:Path = "$env:SystemRoot\System32;$env:SystemRoot;$env:SystemRoot\System32\Wbem;$env:SystemRoot\System32\WindowsPowerShell\v1.0;$env:ProgramFiles\Git\cmd;C:\pixi"
$env:PX4_SBOM_DISABLE = 1
Remove-Variable keep, variable, id
'@

# Starts a PowerShell of the reader without a window of its own. The commands go through a file, because only 1024
# characters may follow the name of the program. They are read as text, because the reader's PowerShell blocks scripts
$number = 0
function Start-Reader([string] $Commands, [string] $Log) {
	$file = "$shared\$((++$script:number)).txt"
	Set-Content -Encoding UTF8 -LiteralPath $file "$variables`n$Commands"
	Start-Process powershell.exe -Credential $credential -LoadUserProfile -WorkingDirectory C:\Users\Public -PassThru `
		-RedirectStandardOutput $Log -RedirectStandardError "$Log.err" `
		-ArgumentList '-NoLogo', '-NoProfile', '-Command', "Invoke-Expression (Get-Content -Raw -Encoding UTF8 -LiteralPath '$file')"
}

# Runs commands of the reader and waits for them
function Invoke-Reader([string] $Commands, [int] $Minutes = 5) {
	$log = "$Out\reader-$($script:number + 1).log"
	$process = Start-Reader $Commands $log
	$null = $process.Handle # or ExitCode stays empty
	if (-not $process.WaitForExit($Minutes * 60000)) { throw "takes longer than $Minutes minutes: $Commands" }
	if ($process.ExitCode) { Get-Content "$log", "$log.err" -Tail 25 | Write-Host; throw "exit code $($process.ExitCode): $Commands" }
	return (Get-Content -Raw $log)
}

# Opens a PowerShell window of the reader, as from the start menu. The first commands are not visible in it. A window that
# this script starts itself would read its input from this script and end at once
function Open-Reader([string] $Commands) {
	$file = "$shared\window-$((++$script:number)).txt"
	Set-Content -Encoding UTF8 -LiteralPath $file "$Commands"
	$program = "powershell.exe -NoLogo -NoProfile -NoExit -ExecutionPolicy Restricted -Command `"Invoke-Expression (Get-Content -Raw -Encoding UTF8 -LiteralPath '$file')`""
	$id = Invoke-Reader "Add-Type -TypeDefinition (Get-Content -Raw -Encoding UTF8 -LiteralPath '$shared\Keyboard.cs'); [Keyboard]::Open('$($program.Replace("'", "''"))', 'C:\')"
	Get-Process -Id ([int] $id)
}

# Only the reader can talk to his px4. Asks it until the answer has the text
function Wait-Px4([string] $Command, [string] $Text, [int] $Instance = 0, [int] $Seconds = 150) {
	$name, [string[]] $arguments = $Command -split ' ' # a plain string would be passed letter by letter
	$null = Invoke-Reader "for (`$i = 0; `$i -lt $Seconds; `$i++) { `$answer = & '$bin\px4-$name.exe' --instance $Instance $arguments 2>&1 | Out-String; if (`$answer -match '$Text') { exit 0 }; Start-Sleep 1 }; `$answer; exit 1"
}

# --- 1. PX4, as the guide says. The clone has the tags of PX4, the fork does not
Write-Host (Invoke-Reader -Minutes 40 @"
git clone --quiet --recursive https://github.com/$Repository.git --branch $Branch $Folder; if (`$LASTEXITCODE) { exit 1 }
cd $Folder
git fetch --quiet --tags https://github.com/PX4/PX4-Autopilot.git
"version: `$(git describe --tags)"
pixi run -m Tools\setup\windows powershell -NoLogo -Command 'make px4_sitl_sih' | Select-Object -Last 3
if (-not (Test-Path $bin\px4.exe)) { exit 1 }
"@)

# --- 2. The screen: 1920 x 1080, nothing else on it, and QGroundControl without its question about units (prompt 3)
Set-DisplayResolution -Width 1920 -Height 1080 -Force
$installer = "$env:TEMP\qgc.exe"
curl.exe --fail --location --silent --show-error --output $installer "https://github.com/mavlink/qgroundcontrol/releases/download/$QgcVersion/QGroundControl-installer-AMD64.exe"
Start-Process $installer '/S' -Wait
New-Item -ItemType Directory -Force "$env:APPDATA\QGroundControl" | Out-Null
Set-Content -Encoding ASCII "$env:APPDATA\QGroundControl\QGroundControl.ini" "[General]`r`nfirstRunPromptIdsShown=3`r`n[Units]`r`nhorizontalDistanceUnits=1`r`nverticalDistanceUnits=1`r`nspeedUnits=1"
(New-Object -ComObject Shell.Application).MinimizeAll()
Start-Sleep 3
$qgc = Start-Process "$env:ProgramFiles\QGroundControl\bin\QGroundControl.exe" -PassThru
$qgcWindow = Wait-Window $qgc
Set-Place $qgcWindow 960 960
Start-Sleep 15
Save-Screen 'screen-1-qgroundcontrol'

# --- 3. The first flight
try {
$first = Open-Reader "`$Host.UI.RawUI.WindowTitle = 'Windows PowerShell'; Set-Location C:\; Clear-Host"
$firstWindow = Wait-Window $first
Set-Place $firstWindow 0 960
Start-Sleep 4
Send-Keys $firstWindow "cd $Folder{ENTER}"
Send-Command $firstWindow 'pixi run -m Tools\setup\windows powershell' {
	$pixi = @(Get-Process pixi -ErrorAction SilentlyContinue).Id
	Get-CimInstance Win32_Process -Filter "Name = 'powershell.exe'" | Where-Object { $pixi -contains $_.ParentProcessId }
}
Start-Sleep 10 # until its prompt is there
Send-Command $firstWindow 'make px4_sitl_sih sihsim_quadx' { Get-Process px4 -ErrorAction SilentlyContinue }
Wait-Px4 'commander check' 'Preflight check: OK|Prearm check: OK'
Start-Sleep 12 # QGroundControl loads the parameters and the map
Send-Keys $qgcWindow '{ESC}' # a message of the vehicle, if there is one
Send-Keys $firstWindow 'commander takeoff{ENTER}'
Wait-Px4 'listener vehicle_land_detected' 'landed: False'
Start-Sleep 10 # until it hovers
Save-Screen 'screen-2-first-flight'

# --- 4. A second vehicle, 30 m north of the first one, so that the two do not cover each other on the map
$second = Open-Reader "Set-Location $Folder; `$env:PX4_SIM_MODEL = 'sihsim_quadx'; `$env:PX4_HOME_LAT = '47.398012'; .\build\px4_sitl_sih\bin\px4.exe -i 1"
$secondWindow = Wait-Window $second
Set-Place $secondWindow 0 960
Wait-Px4 'commander check' 'Preflight check: OK|Prearm check: OK' 1
Start-Sleep 12
Send-Keys $secondWindow 'commander takeoff{ENTER}'
Wait-Px4 'listener vehicle_land_detected' 'landed: False' 1
Start-Sleep 10
Send-Keys $qgcWindow '{ESC}'
Start-Sleep 3
Save-Screen 'screen-3-two-vehicles'

foreach ($instance in 1, 0) { $null = Invoke-Reader "& '$bin\px4-shutdown.exe' --instance $instance; exit 0" }
Write-Host 'RESULT PASS pictures taken'
} finally {
	Save-Screen 'screen-4-end' # shows what went wrong
	foreach ($process in $qgc, $first, $second) { if ($process -and -not $process.HasExited) { $process.Kill() } } # only what this script has opened
}
