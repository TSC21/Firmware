# Fork only, never part of a pull request. See guide-facts.yml. Prints one line "RESULT PASS|FAIL <claim>" for each claim,
# and fails if one of them is missing: the first version was green although every call of Report had stopped with an error.
param([Parameter(Mandatory)] [ValidateSet('gcc', 'msvc', 'clang')] [string] $Toolchain)
$ErrorActionPreference = 'Continue' # what programs write to stderr is not an error of this script
$root = (Get-Location).Path
$logs = (New-Item -ItemType Directory -Force "$root\guide-facts").FullName
$gcc = $Toolchain -eq 'gcc'
$folder = "build\px4_sitl_sih$(if (-not $gcc) { "_$Toolchain" })"
$build = "$root\$folder"
$px4 = "$build\bin\px4.exe"
$failed = 0
$reported = 0

function Report([string] $Claim, [bool] $Holds, [string] $Detail = '') {
	Write-Host "RESULT $(if ($Holds) { 'PASS' } else { 'FAIL' }) $Claim  $Detail"
	$script:reported++
	if (-not $Holds) { $script:failed++ }
}

function Show([string] $Title, [string] $Text, [int] $Lines = 60) {
	Write-Host "::group::$Title"
	Write-Host (($Text -split "`r?`n" | Select-Object -Last $Lines) -join "`n")
	Write-Host '::endgroup::'
}

# Asks a running px4 until the answer has the text
function Wait-Answer([int] $Instance, [string] $Command, [string] $Text, [int] $Seconds = 90) {
	$name, [string[]] $arguments = $Command -split ' '
	for ($i = 0; $i -lt $Seconds; $i++) {
		$answer = & "$build\bin\px4-$name.exe" --instance $Instance @arguments 2>&1 | Out-String
		if ($answer -match $Text) { return $true }
		Start-Sleep 1
	}
	Write-Host "px4-$Command (instance $Instance): $answer"
	return $false
}

# 1. dev_env_windows_native.md, "Enter the PX4 Environment" and "Use Another Compiler"
powershell -ExecutionPolicy Bypass -c 'irm -useb https://pixi.sh/install.ps1 | iex' | Out-Null
$env:Path = "$env:USERPROFILE\.pixi\bin;$env:Path"
$select = if ($gcc) { @() } else { '-e', $Toolchain }
$clock = [Diagnostics.Stopwatch]::StartNew()
pixi run @select -m Tools\setup\windows powershell -NoLogo -Command 'make px4_sitl_sih' *> "$logs\build.log"
$code = $LASTEXITCODE
Report "pixi run $select -m Tools\setup\windows powershell, make px4_sitl_sih" ($code -eq 0 -and (Test-Path $px4)) "exit $code, $([int] $clock.Elapsed.TotalSeconds) s, $folder"
if (-not (Test-Path $px4)) { Show 'build' (Get-Content -Raw "$logs\build.log"); exit 1 }

# 2. simulation_debugging.md, "Windows". cdb.exe is the console program of WinDbg: same engine, same commands
$env:PX4_SIM_MODEL = 'sihsim_quadx'
if (-not $gcc) {
	$cdb = "${env:ProgramFiles(x86)}\Windows Kits\10\Debuggers\x64\cdb.exe"
	$output = & $cdb -lines -c 'bp px4!commander_main; g; .echo THE-STOP; kL 6; lsa .; dv; q' $px4 -d 2>&1 | Out-String
	$output | Set-Content "$logs\cdb.log"
	Show 'cdb' $output 70
	Report 'WinDbg stops at px4!commander_main' ($output -match 'Breakpoint 0 hit' -and $output -match 'px4!commander_main') ''
	Report 'WinDbg shows the source line' ($output -match '(?m)^>\s+\d+: \{') ''
	Report 'WinDbg shows the variables' ($output -match '(?m)^\s+argc = ') ''
} else {
	$clock.Restart()
	$version = pixi exec -s lldb lldb --version 2>&1 | Out-String
	$cache = "$env:LOCALAPPDATA\rattler\cache\cached-envs-v0"
	$size = [int] ((Get-ChildItem -Recurse -Force -File $cache -ErrorAction SilentlyContinue | Measure-Object Length -Sum).Sum / 1MB)
	Report 'LLDB from conda-forge starts' ($version -match 'lldb version') "$($version.Trim() -replace '\s+', ' '), $([int] $clock.Elapsed.TotalSeconds) s to install, $size MB on disk"
	$output = pixi exec -s lldb lldb -b -o 'breakpoint set --name commander_main' -o run -o 'bt 6' -o 'source list' -o 'frame variable' -o kill -- $px4 -d 2>&1 | Out-String
	$output | Set-Content "$logs\lldb.log"
	Show 'lldb' $output 90
	Report 'LLDB stops at commander_main in the GCC build' ($output -match 'stop reason = breakpoint') ''
	Report 'LLDB shows the source line' ($output -match 'Commander\.cpp:\d+') ''
	Report 'LLDB shows the variables' ($output -match '\(int\) argc = ') ''
}

# 3. "Multiple Instances", in windows of their own, as printed
$window = { param($Commands) Start-Process powershell.exe -PassThru -ArgumentList '-NoLogo', '-NoProfile', '-NoExit', '-Command', $Commands }
$one = & $window "cd $root; `$env:PX4_SIM_MODEL = 'sihsim_quadx'; .\$folder\bin\px4.exe"
$ready = Wait-Answer 0 'commander check' 'check: OK'
$two = & $window "cd $root; `$env:PX4_SIM_MODEL = `"sihsim_quadx`"; .\$folder\bin\px4.exe -i 1"
$ready = (Wait-Answer 1 'commander check' 'check: OK') -and $ready
$ids = (0, 1 | ForEach-Object { (& "$build\bin\px4-param.exe" --instance $_ show -q MAV_SYS_ID 2>&1 | Out-String).Trim() }) -join ' and '
Report '.\...\px4.exe -i 1 without a path is ready to fly next to the first one' ($ready -and $ids -eq '1 and 2') "system IDs $ids, own folder rootfs\1: $(Test-Path "$build\rootfs\1\fs")"
& "$build\bin\px4-commander.exe" --instance 1 takeoff | Out-Null
$flies = Wait-Answer 1 'listener vehicle_land_detected' '\slanded: False' 30
$stays = Wait-Answer 0 'listener vehicle_land_detected' '\slanded: True' 5
Report 'Only the vehicle with the command takes off' ($flies -and $stays) ''
foreach ($instance in 1, 0) { & "$build\bin\px4-shutdown.exe" --instance $instance | Out-Null }
Start-Sleep 5
Report 'Both have ended' (-not (Get-Process px4 -ErrorAction SilentlyContinue)) ''
Stop-Process -Id $one.Id, $two.Id -ErrorAction SilentlyContinue # the two windows that this script has opened

# 4. simulation/index.md, "Connecting Your Own Simulator"
python -m pip install --quiet pymavlink psutil
python -c "import socket; s = socket.create_server(('127.0.0.1', 4561)); c = socket.socket(); print('connect to 0.0.0.0 gives', c.connect_ex(('0.0.0.0', 4561)))"
foreach ($address in '', '127.0.0.1') {
	$env:PX4_SIM_HOSTNAME = $address
	if (-not $address) { Remove-Item Env:PX4_SIM_HOSTNAME -ErrorAction SilentlyContinue }
	$folder4 = "$env:RUNNER_TEMP\mini$($address.Length)"
	$output = python Tools\ci\probe\mini_sim.py "$build\etc" $px4 $folder4 none_iris 40 2>&1 | Out-String
	$code = $LASTEXITCODE
	Show "mini_sim.py, PX4_SIM_HOSTNAME='$address'" ($output + (Get-Content -Raw "$folder4\px4.log")) 45
	Report "A simulator on TCP port 4560 flies px4.exe -d, PX4_SIM_HOSTNAME='$address'" ($code -eq 0) ((($output -split "`r?`n") -match '^steps') -join '')
}
Remove-Item Env:PX4_SIM_HOSTNAME -ErrorAction SilentlyContinue

# 5. "you can select Cancel": Windows then blocks what comes in for px4.exe
if ($gcc) {
	Set-NetFirewallProfile -All -Enabled True -LogBlocked True -LogMaxSizeKilobytes 4096
	New-NetFirewallRule -DisplayName px4-block -Direction Inbound -Action Block -Program $px4 | Out-Null
	Write-Host (Get-NetFirewallProfile | Format-Table Name, Enabled | Out-String)
	Write-Host (Get-NetFirewallRule -DisplayName px4-block | Format-Table DisplayName, Enabled, Direction, Action | Out-String)
	$output = python Tools\ci\probe\flight_probe.py --lane firewall --speed 1 --px4 $px4 --etc "$build\etc" --rundir "$env:RUNNER_TEMP\wall" --out "$logs\wall.json" 2>&1 | Out-String
	Show 'flight with a block rule' $output 40
	$flew = $output -match 'PASS landed and disarmed'
	$dropped = @(Select-String -Path "$env:SystemRoot\System32\LogFiles\Firewall\pfirewall.log" -Pattern 'DROP.*127\.0\.0\.1' -ErrorAction SilentlyContinue)
	Report 'px4.exe flies on this computer while Windows blocks it' $flew "$($dropped.Count) packets from 127.0.0.1 dropped"
	Remove-NetFirewallRule -DisplayName px4-block
}
$expected = if ($gcc) { 11 } else { 9 }
Write-Host "RESULT COUNT $reported of $expected reported, $failed failed"
exit $(if ($reported -ne $expected) { 1 } else { $failed })
