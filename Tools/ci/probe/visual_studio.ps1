# Fork only, never part of a pull request.
#
# Does with Visual Studio 2022 what docs/en/debug/simulation_debugging.md says: PX4 is running, Attach to Process with
# px4.exe, and a breakpoint in a source file. It uses the automation interface of Visual Studio (EnvDTE), whose
# Process.Attach() is the button of the dialog. Needs a built px4_sitl_sih_msvc in the current folder.
$ErrorActionPreference = 'Stop'
$root = (Get-Location).Path
$bin = "$root\build\px4_sitl_sih_msvc\bin"
$reported = 0
$failed = 0

function Report([string] $Claim, [bool] $Holds, [string] $Detail = '') {
	Write-Host "RESULT $(if ($Holds) { 'PASS' } else { 'FAIL' }) $Claim  $Detail"
	$script:reported++
	if (-not $Holds) { $script:failed++ }
}

# Visual Studio refuses calls while it is busy (RPC_E_CALL_REJECTED), so ask again
function Ask([scriptblock] $Call, [int] $Seconds = 120) {
	$clock = [Diagnostics.Stopwatch]::StartNew()
	while ($true) {
		try { return & $Call } catch {
			if ($clock.Elapsed.TotalSeconds -gt $Seconds) { throw }
			Start-Sleep -Milliseconds 500
		}
	}
}

function Wait-For([scriptblock] $Condition, [int] $Seconds) {
	$clock = [Diagnostics.Stopwatch]::StartNew()
	while (-not (& $Condition)) {
		if ($clock.Elapsed.TotalSeconds -gt $Seconds) { return $false }
		Start-Sleep -Milliseconds 500
	}
	return $true
}

$source = "$root\src\modules\commander\Commander.cpp"
$line = (Select-String -Path $source -Pattern '^Commander::handle_command\(').LineNumber + 3 # the first "if", which every command passes
$env:PX4_SIM_MODEL = 'sihsim_quadx'
$px4 = Start-Process "$bin\px4.exe" -PassThru
$dte = $null
try {
	Report 'PX4 is ready' (Wait-For { (& "$bin\px4-commander.exe" check 2>&1 | Out-String) -match 'check: OK' } 90) "process $($px4.Id)"
	$dte = New-Object -ComObject VisualStudio.DTE.17.0
	Report 'Visual Studio runs' ([bool] (Ask { $dte.Version })) (Ask { "$($dte.Name) $($dte.Version) $($dte.Edition)" })
	$null = Ask { $dte.ItemOperations.OpenFile($source) }
	$null = Ask { $dte.Debugger.Breakpoints.Add('', $source, $line) }
	Ask { $dte.Debugger.LocalProcesses | Where-Object { $_.ProcessID -eq $px4.Id } | ForEach-Object { $_.Attach() } }
	Report 'It is attached to px4.exe' (Wait-For { (Ask { $dte.Debugger.CurrentMode }) -eq 3 } 60) (Ask { ($dte.Debugger.DebuggedProcesses | ForEach-Object { $_.Name }) -join ' ' })
	$command = Start-Process "$bin\px4-commander.exe" 'takeoff' -PassThru -WindowStyle Hidden # it waits while PX4 stands still
	Report 'PX4 stops at the breakpoint' (Wait-For { (Ask { $dte.Debugger.CurrentMode }) -eq 2 } 90) "Commander.cpp:$line"
	$frame = Ask { $dte.Debugger.CurrentStackFrame }
	Report 'Visual Studio knows the function' ("$($frame.FunctionName)" -match 'handle_command') "$($frame.FunctionName) $($frame.Module)"
	Report 'and its variables' ((Ask { $frame.Arguments.Count + $frame.Locals.Count }) -gt 0) ((Ask { $frame.Arguments | ForEach-Object { "$($_.Name) = $($_.Value)" } }) -join ', ')
	Ask { $dte.Debugger.DetachAll() }
	Report 'After detaching PX4 goes on' (Wait-For { (& "$bin\px4-listener.exe" vehicle_land_detected 2>&1 | Out-String) -match '\slanded: False' } 60)
} finally {
	if ($dte) { try { Ask { $dte.Quit() } 20 } catch { Write-Host "Quit: $_" } }
	if (-not $px4.HasExited) { & "$bin\px4-shutdown.exe" | Out-Null }
}
Write-Host "RESULT COUNT $reported of 7 reported, $failed failed"
exit $(if ($reported -ne 7) { 1 } else { $failed })
