# Fork only, not part of a pull request.
#
# The guide, typed by the newcomer. newcomer.ps1 runs this text as a standard user, whose PowerShell
# blocks scripts, and sets $Toolchain, $Repository, $Branch, $Folder, $Install and $Quick.
#
# Every step types one command into a console window and reads the screen below it, until the expected
# text is there or the prompt is back. Lines "[ok] step  detail" are the results.
$ErrorActionPreference = 'Stop'
$ProgressPreference = 'SilentlyContinue'
$here = 'C:\Users\Public\windows-of-newcomer'
Add-Type -TypeDefinition (Get-Content -Raw -Encoding UTF8 -LiteralPath "$here\Keyboard.cs")

$powershell = 'powershell.exe -NoLogo -ExecutionPolicy Restricted'
$environment = @{ gcc = ''; msvc = '-e msvc '; clang = '-e clang ' }[$Toolchain]
$itsName = if ($Toolchain -eq 'gcc') { 'default' } else { $Toolchain }
$itsMake = "Tools\setup\windows\.pixi\envs\$itsName\Library\bin\make.exe"
$pixi = "pixi run ${environment}-m Tools\setup\windows"
$build = ".\build\px4_sitl_sih$(if ($Toolchain -ne 'gcc') { "_$Toolchain" })"
$fly = 'make px4_sitl_sih sihsim_quadx'
$system = $env:Path
if ($Folder -like '* *') { $Quick = $true }
$space = $Folder -like '* *' # make refuses such a folder, so there is nothing to build
$typedFolder = if ($space) { "`"$Folder`"" } else { $Folder }

# The last line of the screen is an empty prompt of PowerShell, the command prompt or either of them
# in an environment of Pixi, or of bash
$prompt = '(^|\n)((\([^)\n]*\) ?)?(PS )?[A-Z]:\\[^>\n]*>|\$)\s*\z'

function Write-Line([string] $Text) { [Console]::Out.WriteLine($Text); [Console]::Out.Flush() }

function Wait-Screen([int] $Row, [scriptblock] $Test, [int] $Seconds) {
	$clock = [Diagnostics.Stopwatch]::StartNew()
	do {
		$text = [Keyboard]::Read($Row)
		if (& $Test $text) { return $text }
		Start-Sleep -Milliseconds 200
	} while ($clock.Elapsed.TotalSeconds -lt $Seconds)
}

function Open-Window([string] $Program = $powershell) {
	# as Windows does it for every new window: the PATH of the computer, then that of the user
	$env:Path = "$system;$([Environment]::GetEnvironmentVariable('Path', 'User'))"
	$process = [Keyboard]::Open($Program, 'C:\Users\Public')
	$script:opened += $process
	[Keyboard]::Use($process)
	if (-not (Wait-Screen 0 { $args[0] -cmatch $prompt } 60)) { throw "no prompt in the window of $Program" }
	return $process
}

function Close-Window([int] $Process) {
	[Keyboard]::Leave()
	if (Get-Process -Id $Process -ErrorAction SilentlyContinue) {
		$null = taskkill.exe /T /F /PID $Process # this window and what was started in it, nothing else
	}
}

# Types $Text and presses Enter. It worked if $Expect appears below it, or without $Expect if the
# prompt comes back. -Info: a result to know about, not a failure. Returns the screen below the command
function Step([string] $What, [string] $Text, [string] $Expect, [int] $Seconds = 60, [switch] $Info, [switch] $Quiet) {
	$script:screen = ''
	$row = [Keyboard]::Row
	[Keyboard]::Type($Text)
	# The echo may be wrapped, or have a message of PX4 in it
	$typed = $Text -replace '\s'
	$null = Wait-Screen $row { ($args[0] -replace '\s').Contains($typed) } 5
	$below = [Keyboard]::Row + 1
	$clock = [Diagnostics.Stopwatch]::StartNew()
	[Keyboard]::Type("`r")
	$seen = Wait-Screen $below { ($Expect -and $args[0] -cmatch $Expect) -or $args[0] -cmatch $prompt } $Seconds
	$time = '{0:0.0} s' -f $clock.Elapsed.TotalSeconds
	$script:screen = if ($seen) { $seen } else { [Keyboard]::Read($below) }
	Complete-Step $What ($seen -and (-not $Expect -or $seen -cmatch $Expect)) $time $Info $Quiet
}

function Complete-Step([string] $What, [bool] $Worked, [string] $Detail, [bool] $Info, [bool] $Quiet) {
	if (-not ($Worked -and $Quiet)) {
		Write-Line "[$(if ($Worked) { if ($Info) { 'info: yes' } else { 'ok' } } elseif ($Info) { 'info: no' } else { 'FAILED' })] $What  $Detail"
	}
	if (-not $Worked -and -not $Info) { throw "stopped at: $What" }
}

function Enter-Folder {
	Step "cd $Folder" "cd $typedFolder" "(?m)^(\(.*\) ?)?(PS )?$([regex]::Escape($Folder))>" -Quiet
}

# The program that Pixi starts is a shell in the environment
function Enter-Environment([string] $What, [string] $Shell, [int] $Seconds = 120, [switch] $Info) {
	Step $What "$pixi $Shell" -Seconds $Seconds -Info:$Info
	if ($screen -cmatch 'failed to fetch') {
		Write-Line "[info] A download broke off, the command is typed again  $(($screen -split "`n") -cmatch 'failed to fetch')"
		Step "$What, second try" "$pixi $Shell" -Seconds $Seconds -Info:$Info
	}
	$ask = if ($Shell -eq 'cmd') { 'echo environment: %PIXI_ENVIRONMENT_NAME%' } else { '"environment: $env:PIXI_ENVIRONMENT_NAME"' }
	Step "${What}: it is the environment" $ask "(?m)^environment: $itsName`$" -Quiet -Info:$Info
}

# Runs steps, and shows the screens of the windows they have opened. An error ends this session only
function Session([string] $Name, [scriptblock] $Steps, [switch] $Required) {
	$script:opened = @()
	$worked = $true
	try { & $Steps } catch { $worked = $false; if ("$_" -notlike 'stopped at: *') { Write-Line "[FAILED] $Name  $_" } }
	foreach ($process in $opened) {
		Write-Line "::group::the window at the end: $Name"
		try { [Keyboard]::Use($process); Write-Line ([Keyboard]::Read(0)) } catch { Write-Line "closed: $_" }
		Write-Line '::endgroup::'
		Close-Window $process
	}
	if (-not $worked -and $Required) { throw "the guide ends at: $Name" }
}

function Get-FreeMegabytes { [int] ((Get-PSDrive C).Free / 1MB) }
function Get-UserVariables { (reg.exe query HKCU\Environment | Where-Object { $_ -cmatch '^\s+\S' } | Sort-Object) -join "`n" }

$before = Get-UserVariables

Session 'Install Pixi' -Required {
	$null = Open-Window
	Step 'PowerShell blocks scripts' 'Get-ExecutionPolicy' '(?m)^Restricted$'
	Step 'He is no administrator' '(whoami /groups) -cmatch "S-1-5-32-544"'
	if ($screen -cmatch 'S-1-5-32-544') { throw 'is an administrator' }
	Step 'Neither make nor a compiler' 'Get-Command make, sh, gcc, cl, clang, cmake, ninja, pixi -ErrorAction SilentlyContinue | % Source' -Quiet
	if ($screen -cmatch '(?m)^[A-Z]:\\.*\.(exe|cmd|bat)$') { throw "has: $screen" }
	if ($Install -eq 'winget') {
		# Windows does this when a user signs in for the first time
		Step 'App Installer for this user' 'Add-AppxPackage -RegisterByFamilyName -MainPackage Microsoft.DesktopAppInstaller_8wekyb3d8bbwe' -Seconds 180 -Info
		Step 'its list of packages for this user' 'Add-AppxPackage https://cdn.winget.microsoft.com/cache/source2.msix' -Seconds 180 -Info
	}
	Step 'winget' 'winget --version' '(?m)^v\d' -Info
	$winget = $screen -cmatch '(?m)^v\d'
	$commands = @{
		script = 'powershell -ExecutionPolicy Bypass -c "irm -useb https://pixi.sh/install.ps1 | iex"'
		# what winget runs, see manifests/p/prefix-dev/pixi of microsoft/winget-pkgs
		msi = '"exit $((Start-Process -Wait -PassThru msiexec "/i https://github.com/prefix-dev/pixi/releases/download/v0.87.0/pixi-x86_64-pc-windows-msvc.msi /qn /norestart").ExitCode)"'
		winget = 'winget install --id prefix-dev.pixi -e --source winget'
	}
	$way = $Install
	if ($Install -eq 'winget' -and -not $winget) { $way = 'msi' }
	if ($way -eq 'msi') {
		Step 'Install Pixi (the MSI of winget)' $commands.msi '(?m)^exit 0$' -Seconds 300 -Info
		if ($screen -cnotmatch '(?m)^exit 0$') { Write-Line "[info] the MSI of winget  $(($screen -split "`n") -cmatch '^exit ')"; $way = 'script' }
	}
	if ($way -eq 'winget') {
		Step 'Git is not installed' '"git: [$((Get-Command git -ErrorAction SilentlyContinue).Source)]"' '(?m)^git: \[\]$'
		foreach ($command in 'winget install --id Git.Git -e --source winget', $commands.winget) {
			# It may ask for an agreement first
			Step "$command (1)" $command "\[Y\]" -Seconds 600 -Info -Quiet
			if ($screen -cmatch '\[Y\]') { Step "$command asks for an agreement" 'y' -Seconds 600 -Info }
			Step $command '"exit $LASTEXITCODE"' '(?m)^exit 0$' -Info
			if ($command -like '*pixi*' -and $screen -cnotmatch '(?m)^exit 0$') { $way = 'script' }
			if ($command -like '*Git*' -and $screen -cnotmatch '(?m)^exit 0$') {
				Step 'The log of the installer' 'Get-ChildItem "$env:LOCALAPPDATA\Packages\Microsoft.DesktopAppInstaller_8wekyb3d8bbwe\LocalState\DiagOutputDir\Git*.log" | Select-Object -Last 1 | Get-Content | Select-String "error|denied|dir|exit|privileg|writ" | Select-Object -Last 30' -Info -Quiet
			}
		}
	}
	if ($way -eq 'script') { Step 'Install Pixi (script)' $commands.script -Seconds 300 }
}

$after = Get-UserVariables
$changed = @(Compare-Object $before.Split("`n") $after.Split("`n") | ForEach-Object { "$($_.SideIndicator) $($_.InputObject.Trim() -replace '\s+', ' ')" })
Write-Line "[info] Variables of the user that Pixi's installation changes  $($changed -join '; ')"

Session 'Get the source code' -Required {
	$null = Open-Window
	Step 'A new window knows pixi' 'pixi --version' '(?m)^pixi \d'
	if ($Install -eq 'winget') {
		Step 'and git' 'git --version' '(?m)^git version \d' -Info
		if ($screen -cnotmatch '(?m)^git version') {
			# without --expose, all other programs of Git go to PATH too, such as sh and find
			Step 'pixi global install --expose git git' 'pixi global install --expose git git; "exit $LASTEXITCODE"' '(?m)^exit 0$' -Seconds 300
			Step 'and nothing else is on PATH' '(Get-ChildItem "$env:USERPROFILE\.pixi\bin").Name -join " "' '(?m)^(trampoline_configuration )?git\.exe$' -Info
			$null = Open-Window
		}
	}
	Step 'git --version' 'git --version' '(?m)^git version \d'
	Step 'git clone' "git clone $Repository --branch $Branch --recursive $typedFolder; `"exit `$LASTEXITCODE`"" '(?m)^exit 0$' -Seconds 1500
	Enter-Folder
	Step 'The clone is complete' 'git status --short --branch' '(?m)^## ' -Quiet
}

$free = Get-FreeMegabytes
$itsTools = '(?s)\.pixi\S*bin.make\.exe.*\.pixi\S*usr.bin.sh\.exe.*\.pixi\S*usr.bin.find\.exe'

Session 'Build and fly' {
	$flight = Open-Window
	Enter-Folder
	Enter-Environment "$pixi powershell, first time" 'powershell' -Seconds 1200
	Write-Line "[info] Disk space of the toolchain  $($free - (Get-FreeMegabytes)) MB"
	Step 'make, sh and find are those of the toolchain' '(Get-Command make, sh, find).Source' $itsTools
	Step 'Every compiler has its folder' '"suffix [$env:BUILD_DIR_SUFFIX]"' "(?m)^suffix \[$(if ($Toolchain -ne 'gcc') { "_$Toolchain" })\]"
	if ($space) { Step 'A folder with a space: make says so' $fly 'does not work in a folder with spaces' }
	if ($Quick) { return }

	$free = Get-FreeMegabytes
	Step "$fly, first time" $fly 'Ready for takeoff' -Seconds 3000
	Write-Line "[info] Disk space of the build  $($free - (Get-FreeMegabytes)) MB"
	Step 'pxh> commander takeoff' 'commander takeoff' 'Takeoff detected'
	Step 'pxh> a typing error, corrected with Backspace' "ver hww`b" 'HW arch' 10 -Info
	$row = [Keyboard]::Row + 1
	[Keyboard]::Press(0x26)
	Start-Sleep 1
	[Keyboard]::Type("`r")
	Complete-Step 'pxh> arrow up repeats the last command' ([bool] (Wait-Screen $row { $args[0] -cmatch 'HW arch' } 10)) '' $true $false

	# The guide's second window has no toolchain
	$second = Open-Window
	Enter-Folder
	Step 'Second window: px4-listener.exe' "$build\bin\px4-listener.exe vehicle_status" 'TOPIC: vehicle_status'
	# "Multiple Instances" of the guide
	$other = Open-Window
	Enter-Folder
	Step 'Second vehicle: its model' '$env:PX4_SIM_MODEL = "sihsim_quadx"' -Quiet
	Step 'Second vehicle: px4.exe -i 1' "$build\bin\px4.exe -i 1" 'Ready for takeoff' 90
	[Keyboard]::Use($second)
	Step 'Second vehicle answers' "$build\bin\px4-listener.exe --instance 1 vehicle_status" 'system_id: 2'
	Step 'Second vehicle has its folder' "Test-Path $build\rootfs\1" '(?m)^True$'
	[Keyboard]::Use($other)
	Step 'Second vehicle takes off' 'commander takeoff' 'Takeoff detected' 60
	Step 'Second vehicle: shutdown' 'shutdown' $prompt
	[Keyboard]::Use($second)
	Step 'The first vehicle still answers' "$build\bin\px4-listener.exe vehicle_status" 'system_id: 1'
	Step 'Second window: px4-commander.exe land' "$build\bin\px4-commander.exe land"
	[Keyboard]::Use($flight)
	$landed = Wait-Screen 0 { $args[0] -cmatch 'disarmed by landing' } 90
	Complete-Step 'Lands and disarms' ([bool] $landed) '' $false $false
	Step 'pxh> shutdown' 'shutdown' $prompt
	Step 'make returns 0' '"exit $LASTEXITCODE"' '(?m)^exit 0$'

	Step "$fly, nothing changed" $fly 'Startup script returned successfully' -Seconds 120
	Start-Sleep 3
	$row = [Keyboard]::Row
	$how = [Keyboard]::CtrlC()
	$back = Wait-Screen $row { $args[0] -cmatch $prompt } 30
	Complete-Step 'pxh> Ctrl+C ends PX4, the prompt is back' ([bool] $back) $how $false $false
	Step 'No px4.exe is left' '"left: $(@(Get-Process px4 -ErrorAction SilentlyContinue).Count)"' '(?m)^left: 0$'
	Step 'The toolchain is still there' 'make --version' '(?m)^GNU Make'

	[Keyboard]::Type("make px4_sitl_sih boardconfig`r")
	$clock = [Diagnostics.Stopwatch]::StartNew()
	do { Start-Sleep 1; $menu = [Keyboard]::Screen() } until ($menu -cmatch 'PX4 Firmware Configuration' -or $clock.Elapsed.TotalSeconds -gt 90)
	Complete-Step 'make px4_sitl_sih boardconfig shows the menu' ($menu -cmatch 'PX4 Firmware Configuration') '' $true $false
	Write-Line "::group::the menu`n$menu`n::endgroup::"
	[Keyboard]::Type('q')
	$clock.Restart()
	do { Start-Sleep 1; $menu = [Keyboard]::Screen().TrimEnd() + "`n" } until ($menu -cmatch $prompt -or $clock.Elapsed.TotalSeconds -gt 30)
	Complete-Step 'q leaves the menu' ($menu -cmatch $prompt) '' $true $false

	# Saving without a change adds two lines "is not set" to the board, on Linux too
	Step 'boardconfig: the board file' 'git --no-pager diff -U0 boards; git checkout -q boards; "exit $LASTEXITCODE"' '(?m)^exit 0$' -Quiet
	Write-Line "::group::what boardconfig has changed`n$screen`n::endgroup::"
	Step 'pip has the packages of the flight tests' 'python -m pip install -q -r Tools\setup\test-requirements.txt; "exit $LASTEXITCODE"' '(?m)^exit 0$' 180 -Info
	Step 'exit leaves it' 'exit' -Quiet
	Step 'and nothing stays behind' '"make: [$((Get-Command make -ErrorAction SilentlyContinue).Source)]"' '(?m)^make: \[\]$'
}

Session 'pixi shell, PowerShell' {
	$null = Open-Window
	Enter-Folder
	Step 'pixi shell' "pixi shell ${environment}-m Tools\setup\windows" -Seconds 120 -Quiet
	Step 'PowerShell: pixi shell, then make' 'make --version' '(?m)^GNU Make' -Info
}

Session 'pixi shell, command prompt' {
	$null = Open-Window cmd.exe
	Enter-Folder
	Step 'pixi shell' "pixi shell ${environment}-m Tools\setup\windows" -Seconds 120 -Quiet
	Step 'Command prompt: pixi shell, then make' 'make --version' '(?m)^GNU Make' -Info
	Step 'Command prompt: find' 'where find' '(?m)^.*Library\\usr\\bin\\find\.exe' -Info
}

Session 'pixi run, command prompt' {
	$null = Open-Window cmd.exe
	Enter-Folder
	Enter-Environment "Command prompt: $pixi cmd" 'cmd'
	Step 'Command prompt: then make' 'make --version' '(?m)^GNU Make'
	if (-not $Quick) {
		Step 'Command prompt: make px4_sitl_sih' 'make px4_sitl_sih' -Seconds 600
		Step 'Command prompt: it returns 0' 'echo exit %ERRORLEVEL%' '(?m)^exit 0$'
	}
}

Session 'pixi run make' {
	$null = Open-Window
	Enter-Folder
	Step "$pixi make --version" "$pixi make --version" '(?m)^GNU Make' -Seconds 120
	if (-not $Quick) { Step "$pixi make px4_sitl_sih" "$pixi make px4_sitl_sih; `"exit `$LASTEXITCODE`"" '(?m)^exit 0$' -Seconds 600 }
	Step 'make without the toolchain names the way' ".\$itsMake px4_sitl_sih" 'No toolchain in this window'
}

# The toolchain has bash. Do the commands for Linux work in it as they are printed in the guide?
$bash = '(^|\n)\$\s*\z' # its prompt has two lines, the second one is "$"
Session 'bash' {
	$first = Open-Window
	Enter-Folder
	Step "$pixi bash" "$pixi bash" $bash 60 -Info
	if ($screen -cnotmatch $bash) { return }
	Step 'bash: it is the environment' 'echo "environment: $PIXI_ENVIRONMENT_NAME"' "(?m)^environment: $itsName`$" -Info
	Step 'bash: its programs' 'type -p make sh find python cmake' '(?s)make.*sh.*find.*python.*cmake' -Info
	Step 'bash: time make -n' 'time make -n px4_sitl_sih > /dev/null' '(?m)^real\s' 60 -Info -Quiet
	Write-Line "[info] bash: make -n px4_sitl_sih  $(($screen -split "`n") -cmatch '^real')"
	if ($Quick) { return }

	$linux = "PX4_SIM_SPEED_FACTOR=5 $fly"
	Step "bash: $linux" $linux 'Ready for takeoff' 300 -Info
	if ($screen -cnotmatch 'Ready for takeoff') { return }
	Step 'bash, pxh> commander takeoff' 'commander takeoff' 'Takeoff detected' -Info
	$null = Open-Window
	Enter-Folder
	Step 'bash, second window' "$pixi bash" $bash 60 -Info -Quiet
	Step 'bash: ./build/px4_sitl_sih/bin/px4-listener vehicle_status' "$($build.Replace('\', '/'))/bin/px4-listener vehicle_status" 'TOPIC: vehicle_status' -Info
	[Keyboard]::Use($first)
	Step 'bash, pxh> shutdown' 'shutdown' $bash -Info
	Step 'bash: make returns 0' 'echo "exit $?"' '(?m)^exit 0$' -Info
	Step 'bash: started again' $linux 'Startup script returned successfully' 120 -Info -Quiet
	Start-Sleep 3
	$row = [Keyboard]::Row
	$how = [Keyboard]::CtrlC()
	Complete-Step 'bash, pxh> Ctrl+C ends PX4, the prompt is back' ([bool] (Wait-Screen $row { $args[0] -cmatch $bash } 30)) $how $true $false
	Step 'bash: no px4 is left' 'tasklist //FI "IMAGENAME eq px4.exe"' 'No tasks' -Info
}

# make with nothing to do takes 6 s in a window, and 1 s if everything is redirected. Where does it go?
# Every program prints "ran", so that one which did not run is no fast one
Session 'Speed of the shell' {
	$null = Open-Window
	Enter-Folder
	Enter-Environment 'Speed of the shell' 'powershell'
	# One start of sh: 144 ms in a window, 48 ms if only its input is a pipe, 19 ms without a console. The sh
	# of Git needs the same (run 51801069913)
	foreach ($command in 'make -n px4_sitl_sih', '$null | make -n px4_sitl_sih', '$null | make -n px4_sitl_sih 2> $null | Out-Host') {
		Step $command "`$t = Get-Date; $command; `"exit `$LASTEXITCODE, time: `$([int] ((Get-Date) - `$t).TotalMilliseconds) ms`"" '(?m)^exit -?\d+, time: \d+ ms$' 120 -Info -Quiet
		if ($screen -cmatch '(?m)^(exit -?\d+, time: \d+ ms)$') { Write-Line "[info] $command  $($Matches[1]), $(($screen -split "`n").Count) lines" }
	}
	# The toolchain has a file "cmd" without an extension, which PowerShell finds before cmd.exe
	foreach ($command in 'cmd /c "echo ran"', 'cmd.exe /c "echo ran"', 'cmd.exe /c "make -n px4_sitl_sih < NUL"') {
		Step $command "$command; `"exit `$LASTEXITCODE`"" '(?m)^exit -?\d*$' 120 -Info -Quiet
		$lines = @(($screen -split "`n") | Where-Object { $_ })
		Write-Line "[info] $command  $($lines[0]) ... $($lines.Count) lines, $($lines -cmatch '^exit')"
	}
}

if (Test-Path "$env:ProgramFiles\PowerShell\7\pwsh.exe") {
	# It has a policy of its own, RemoteSigned
	$policy = $env:PSExecutionPolicyPreference
	$env:PSExecutionPolicyPreference = ''
	foreach ($shell in 'powershell', 'pwsh') {
		Session "PowerShell 7, $shell" {
			$null = Open-Window "`"$env:ProgramFiles\PowerShell\7\pwsh.exe`" -NoLogo"
			Step 'PATH of PowerShell 7' '$env:Path += ";$PSHOME"' -Quiet
			Enter-Folder
			Enter-Environment "PowerShell 7: $pixi $shell" $shell -Info
			Step 'PowerShell 7: then make' 'make --version' '(?m)^GNU Make' -Info
			Step 'PowerShell 7: its modules load' 'Get-FileHash Makefile | % Algorithm' '(?m)^SHA256$' -Info
		}
	}
	$env:PSExecutionPolicyPreference = $policy
}

if (-not $Quick) {
	Session 'Build again from the cache' {
		$null = Open-Window
		Enter-Folder
		Enter-Environment 'Build again from the cache' 'powershell'
		Step 'ccache in the first build' 'ccache -s' -Quiet -Info
		Write-Line "[info] ccache in the first build  $((($screen -split "`n") -cmatch 'Cacheable|Hits:|Misses:|Uncacheable|Cache size') -replace '\s+', ' ' -join ';')"
		Step 'From nothing, with a filled cache' 'ccache -z > $null; Remove-Item -Recurse -Force build; make px4_sitl_sih; "exit $LASTEXITCODE"' '(?m)^exit 0$' -Seconds 1800 -Info
		Step 'ccache in this build' 'ccache -s' -Quiet -Info
		Write-Line "[info] ccache in this build  $((($screen -split "`n") -cmatch 'Cacheable|Hits:|Misses:|Uncacheable|Cache size') -replace '\s+', ' ' -join ';')"
	}
}

Session 'Afterwards' {
	$null = Open-Window
	Enter-Folder
	Step 'git status is clean' 'git status --short; "end of list"' '\A\s*end of list'
}

$last = Get-UserVariables
$message = if ($last -eq $after) { 'ok' } else { 'FAILED' }
Write-Line "[$message] PX4 changes no variable of the user  HKCU\Environment"
Write-Line 'END OF THE GUIDE'
