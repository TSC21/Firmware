# Fork only, never part of a pull request.
#
# Types the section "Windows" of docs/en/debug/simulation_debugging.md into a real PowerShell window, and reads its
# screen. Keyboard.cs is the one of agent rev-build. Needs a built px4_sitl_sih in -Folder, and pixi on PATH.
# Prints "RESULT PASS|FAIL <claim>" for what the page says, "RESULT INFO" for what is only good to know, and fails if
# one of them is missing.
param([string] $Folder = 'C:\px4', [string] $Keyboard = "$PSScriptRoot\Keyboard.cs", [int] $Slow = 1)
$ErrorActionPreference = 'Stop'
if ($Keyboard) { Add-Type -TypeDefinition (Get-Content -Raw -Encoding UTF8 -LiteralPath $Keyboard) }
$reported = 0
$failed = 0

# Not Write-Host: this process has no console of its own while it reads the other window
function Write-Line([string] $Text) { [Console]::Out.WriteLine($Text); [Console]::Out.Flush() }

# Types a line and presses Enter. It worked if the expected text appears below the line
function Enter-Line([string] $Claim, [string] $Text, [string] $Expect, [int] $Seconds = 30, [switch] $Info) {
	$below = [Keyboard]::Row + 1
	[Keyboard]::Type($Text)
	Start-Sleep -Milliseconds (500 * $Slow)
	[Keyboard]::Type("`r")
	$clock = [Diagnostics.Stopwatch]::StartNew()
	do {
		$screen = [Keyboard]::Read($below)
		$seen = $screen -cmatch $Expect
		if (-not $seen) { Start-Sleep -Milliseconds (200 * $Slow) }
	} while (-not $seen -and $clock.Elapsed.TotalSeconds -lt $Seconds * $Slow)
	$word = if ($Info) { "INFO $seen" } elseif ($seen) { 'PASS' } else { 'FAIL' }
	Write-Line ("RESULT {0} {1}  [{2}] {3:0.0} s" -f $word, $Claim, $Text, $clock.Elapsed.TotalSeconds)
	$script:reported++
	if (-not $seen -and -not $Info) { $script:failed++ }
}

$window = [Keyboard]::Open('powershell.exe -NoLogo', 'C:\')
[Keyboard]::Use($window)
Start-Sleep -Seconds (3 * $Slow)
try {
	Enter-Line 'The folder of the guide' "cd $Folder" ([regex]::Escape($Folder) + '>')
	Enter-Line 'The vehicle' '$env:PX4_SIM_MODEL = "sihsim_quadx"' '>\s*\z'
	Enter-Line 'Pixi installs LLDB and starts it' 'pixi exec -s lldb lldb .\build\px4_sitl_sih\bin\px4.exe' 'Current executable set to' 300
	Enter-Line 'LLDB finds commander_main' 'breakpoint set --name commander_main' 'Breakpoint 1: where = px4\.exe.*commander_main'
	Enter-Line 'PX4 stops there, with its source line' 'run' 'stop reason = breakpoint 1\.1[\s\S]*Commander\.cpp:\d+' 60
	Enter-Line 'The variables are there' 'frame variable' 'argc = 2'
	Enter-Line 'PX4 goes on and gets ready to fly' 'breakpoint delete 1' '\(lldb\)'
	Enter-Line 'It is ready in the same window' 'continue' 'Ready for takeoff!' 60 -Info
	Enter-Line 'What is typed now goes to PX4' 'commander takeoff' 'Takeoff detected' 20 -Info
	Write-Line "RESULT INFO Ctrl+C: $([Keyboard]::CtrlC())"
	Enter-Line 'After Ctrl+C the prompt of LLDB is back' 'process status' 'Process \d+ stopped' 15 -Info
	Enter-Line 'LLDB ends' 'quit' 'really want to proceed|>\s*\z' 15 -Info
	Enter-Line 'The prompt of PowerShell is back' 'y' ([regex]::Escape($Folder) + '>') 20 -Info
} finally {
	Write-Line '::group::the window at the end'
	Write-Line ([Keyboard]::Read(0))
	Write-Line '::endgroup::'
	[Keyboard]::Leave()
	if (Get-Process -Id $window -ErrorAction SilentlyContinue) { $null = taskkill.exe /T /F /PID $window } # this window only
}
Write-Line "RESULT COUNT $reported of 12 reported, $failed failed"
exit $(if ($reported -ne 12) { 1 } else { $failed })
