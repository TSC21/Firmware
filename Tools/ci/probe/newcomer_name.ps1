# Fork only, not part of a pull request. A copy of rev-build.experiments/toolchain-run/newcomer.ps1 with -User.
#
# Can somebody who has nothing but Windows and Git, and who is not an administrator, install the
# toolchain, build PX4 and fly? A runner cannot answer that by itself: its user is an administrator
# with every tool on PATH. So this creates a standard user, who types the commands of the guide into
# new windows (guide.ps1):
#   - no variable of the runner, and a PATH with Windows and Git only
#   - scripts are blocked (Restricted), which is the default on Windows 10 and 11
#
# Prints a table and adds it to the summary of the run. Ends with an error if a step fails; steps
# marked "info" never do. -Quick leaves out the build and the flight.
param(
	[Parameter(Mandatory)] [ValidateSet('gcc', 'msvc', 'clang')] [string] $Toolchain,
	[Parameter(Mandatory)] [string] $Repository,
	[Parameter(Mandatory)] [string] $Branch,
	[ValidateSet('script', 'msi', 'winget')] [string] $Install = 'script',
	[string] $Folder = 'C:\px4',
	[string] $Python = (Get-Command python).Source,
	[string] $User = 'newcomer', # may have letters outside ASCII, as many names do
	[switch] $Quick
)
$ErrorActionPreference = 'Stop'
$logs = Join-Path $PWD 'newcomer-logs'
New-Item -ItemType Directory -Force $logs | Out-Null
$results = [Collections.Generic.List[object]]::new()
$build = "$Folder\build\px4_sitl_sih$(if ($Toolchain -ne 'gcc') { "_$Toolchain" })"

# The variables that Windows gives every user. Start-Process passes on those of the runner.
# PSExecutionPolicyPreference is where PowerShell keeps its option -ExecutionPolicy
$variables = @'
$ProgressPreference = 'SilentlyContinue'
$keep = 'ALLUSERSPROFILE', 'CommonProgramFiles', 'CommonProgramFiles(x86)', 'CommonProgramW6432', 'COMPUTERNAME', 'ComSpec', 'NUMBER_OF_PROCESSORS', 'OS', 'PATHEXT', 'PROCESSOR_ARCHITECTURE', 'PROCESSOR_IDENTIFIER', 'ProgramData', 'ProgramFiles', 'ProgramFiles(x86)', 'ProgramW6432', 'PSExecutionPolicyPreference', 'PSModulePath', 'PUBLIC', 'SystemDrive', 'SystemRoot', 'windir'
foreach ($variable in @(Get-ChildItem Env:)) { if ($keep -notcontains $variable.Name) { Remove-Item -LiteralPath "Env:$($variable.Name)" } }
$env:USERNAME = [Environment]::UserName
$id = [Security.Principal.WindowsIdentity]::GetCurrent().User.Value
$env:USERPROFILE = (Get-ItemProperty "HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion\ProfileList\$id").ProfileImagePath
$env:APPDATA = "$env:USERPROFILE\AppData\Roaming"
$env:LOCALAPPDATA = "$env:USERPROFILE\AppData\Local"
$env:TEMP = $env:TMP = "$env:LOCALAPPDATA\Temp"
$env:PSModulePath = "$env:USERPROFILE\Documents\WindowsPowerShell\Modules;$env:ProgramFiles\WindowsPowerShell\Modules;$env:SystemRoot\System32\WindowsPowerShell\v1.0\Modules"
$env:Path = "$env:SystemRoot\System32;$env:SystemRoot;$env:SystemRoot\System32\Wbem;$env:SystemRoot\System32\WindowsPowerShell\v1.0;$env:ProgramFiles\Git\cmd;$env:LOCALAPPDATA\Microsoft\WindowsApps"
'@

$password = ConvertTo-SecureString -AsPlainText -Force ('aA1!' + [guid]::NewGuid())
New-LocalUser $User -Password $password | Out-Null
Add-LocalGroupMember Users $User
$credential = [pscredential]::new($User, $password)

# Runs commands as the newcomer and shows their output while they run. They go through a file, because
# a program that starts as another user can have 1024 characters of arguments (CreateProcessWithLogonW).
# It is read as text: the policy of the user blocks scripts
$shared = (New-Item -ItemType Directory -Force C:\Users\Public\windows-of-newcomer).FullName
function Invoke-Newcomer([string] $Name, [string] $Commands, [int] $Minutes) {
	Set-Content -Encoding UTF8 -LiteralPath "$shared\$Name.txt" "$variables`n$Commands"
	$process = Start-Process powershell.exe -Credential $credential -LoadUserProfile -WorkingDirectory C:\Users\Public `
		-PassThru -RedirectStandardOutput "$logs\$Name.log" -RedirectStandardError "$logs\$Name.err.log" `
		-ArgumentList '-NoLogo', '-NoProfile', '-NonInteractive', '-ExecutionPolicy', 'Restricted', '-Command',
			"Invoke-Expression (Get-Content -Raw -Encoding UTF8 -LiteralPath '$shared\$Name.txt')"
	$clock = [Diagnostics.Stopwatch]::StartNew()
	$reader = [IO.StreamReader]::new([IO.File]::Open("$logs\$Name.log", 'Open', 'Read', 'ReadWrite'))
	$output = ''
	do {
		$ended = $process.WaitForExit(2000)
		$text = $reader.ReadToEnd()
		if ($text) { Write-Host -NoNewline $text; $output += $text }
	} until ($ended -or $clock.Elapsed.TotalMinutes -gt $Minutes)
	$reader.Dispose()
	if (-not $ended) {
		Write-Host "takes longer than $Minutes minutes"
		$null = taskkill.exe /T /F /PID $process.Id # what this has started, nothing else
	}
	Write-Host (Get-Content -Raw "$logs\$Name.err.log")
	return $output
}

function Add-Result([string] $Step, [string] $Result, [string] $Detail) {
	$results.Add([pscustomobject]@{ Step = $Step; Result = $Result; Detail = $Detail })
}

function Get-Megabytes([string] $Path) {
	[int] ((Get-ChildItem -Recurse -Force -File $Path -ErrorAction SilentlyContinue | Measure-Object Length -Sum).Sum / 1MB)
}

# With winget the newcomer installs Git too, so the Git of the runner has to go
if ($Install -eq 'winget') {
	Start-Process -Wait "$env:ProgramFiles\Git\unins000.exe" '/VERYSILENT /SUPPRESSMSGBOXES /NORESTART'
	$clock = [Diagnostics.Stopwatch]::StartNew() # the uninstaller goes on after its first program has ended
	while ((Test-Path "$env:ProgramFiles\Git\cmd\git.exe") -and $clock.Elapsed.TotalSeconds -lt 120) { Start-Sleep 1 }
	"The runner has Git: $(Test-Path "$env:ProgramFiles\Git\cmd\git.exe")"
}

# 1. The guide
# Compiled here: the compiler of PowerShell stops if the temporary directory has letters outside the code page
Add-Type -TypeDefinition (Get-Content -Raw -Encoding UTF8 "$PSScriptRoot\Keyboard.cs") -OutputAssembly "$shared\Keyboard.dll"
$text = Get-Content -Raw -Encoding UTF8 "$PSScriptRoot\guide.ps1"
$compile = 'Add-Type -TypeDefinition (Get-Content -Raw -Encoding UTF8 -LiteralPath "$here\Keyboard.cs")'
if (-not $text.Contains($compile)) { throw 'guide.ps1 has changed' }
$text = $text.Replace($compile, 'Add-Type -Path "$here\Keyboard.dll"')
$text = $text.Replace("Step 'Every compiler has its folder'", "Step 'The directory for temporary files' '`"temporary files in [`$env:TMP] [`$env:TEMP]`"' 'temporary files in' -Info`n`tWrite-Line `"[info] Where they are  `$screen`"`n`tStep 'Every compiler has its folder'")
$guide = Invoke-Newcomer 'guide' -Minutes 100 -Commands (@"
`$Toolchain = '$Toolchain'; `$Repository = '$Repository'; `$Branch = '$Branch'; `$Folder = '$Folder'; `$Install = '$Install'; `$Quick = `$$([bool] $Quick)

"@ + $text)
foreach ($line in $guide -split '\r?\n') {
	if ($line -match '^\[(ok|FAILED|info[^\]]*)\] (.*?)  (.*)$') { Add-Result $Matches[2] $Matches[1] $Matches[3] }
}
if ($guide -notmatch '(?m)^END OF THE GUIDE') { Add-Result 'The guide' 'FAILED' 'ended early, see its log' }

# 2. The probe that also flew the other lanes, for numbers to compare
if (Test-Path "$build\bin\px4.exe") {
	& $Python -m pip install --quiet pymavlink
	Copy-Item "$PSScriptRoot\flight_probe.py" $shared
	foreach ($speed in 1, 5) {
		$output = Invoke-Newcomer "probe-$speed" -Minutes 5 -Commands (
			"& '$Python' $shared\flight_probe.py --lane $Toolchain --speed $speed --px4 '$build\bin\px4.exe' " +
			"--etc '$build\etc' --rundir `$env:TEMP\probe-$speed --out `$env:TEMP\probe-$speed.json")
		$null = $output -match 'RESULT (\w+).*?(\{.*\})'
		Add-Result "Flight probe at ${speed}x" $(if ($Matches[1] -eq 'PASS') { 'info: yes' } else { 'info: no' }) $Matches[2]
	}
	Add-Result 'px4.exe' 'info' "$([Math]::Round((Get-Item "$build\bin\px4.exe").Length / 1MB, 1)) MB"
}

# 3. Space
$installed = Get-Megabytes "$Folder\Tools\setup\windows\.pixi"
$compiled = Get-Megabytes "$Folder\build" # counts px4.exe once for each of its names
Add-Result 'Files of the toolchain' 'info' "$installed MB"
Add-Result 'Source code with its history' 'info' "$((Get-Megabytes $Folder) - $installed - $compiled) MB"

$system = Get-CimInstance Win32_OperatingSystem
$table = "### $User, ${Folder}: $Toolchain on $($system.Caption) $($system.Version)`n`n| Step | Result | |`n| --- | --- | --- |`n" +
	(($results | ForEach-Object { "| ``$($_.Step)`` | $($_.Result) | $($_.Detail) |" }) -join "`n") + "`n"
Write-Host $table
if ($env:GITHUB_STEP_SUMMARY) { Add-Content -Encoding UTF8 $env:GITHUB_STEP_SUMMARY $table }
$failed = @($results | Where-Object Result -eq 'FAILED')
if ($failed) { throw "$($failed.Count) step(s) failed: $($failed.Step -join ', ')" }
