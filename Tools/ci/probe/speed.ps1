# Fork only, not part of a pull request.
#
# How long does the first build take, and what does ccache cost or save? Builds px4_sitl_sih with the
# GCC of Tools\setup\windows several times, each time from nothing. Every way has its own cache.
$ErrorActionPreference = 'Stop'
$results = [Collections.Generic.List[string]]::new()
$build = 'build\px4_sitl_sih'

function Measure-Build([string] $What, [hashtable] $Variables, [string] $Cache) {
	Write-Host "::group::$What"
	if (Test-Path $build) { Remove-Item -Recurse -Force $build }
	foreach ($name in 'CCACHE_DISABLE', 'CCACHE_DEPEND') { [Environment]::SetEnvironmentVariable($name, $Variables[$name]) }
	$env:CCACHE_DIR = "$env:RUNNER_TEMP\ccache-$Cache"
	$clock = [Diagnostics.Stopwatch]::StartNew()
	cmd /c 'pixi run -m Tools\setup\windows make px4_sitl_sih > build.log 2>&1'
	$code = $LASTEXITCODE
	$seconds = [int] $clock.Elapsed.TotalSeconds
	Get-Content build.log -Tail 3
	Write-Host '::endgroup::'
	$results.Add("| $What | $seconds s | $(if ($code -eq 0) { 'ok' } else { "exit $code" }) |")
	Write-Host $results[$results.Count - 1]
}

powershell -ExecutionPolicy Bypass -c "irm -useb https://pixi.sh/install.ps1 | iex"
$env:Path = "$env:USERPROFILE\.pixi\bin;$env:Path"
pixi install --locked -m Tools\setup\windows
if ($LASTEXITCODE) { exit $LASTEXITCODE }
$first = @{}

Measure-Build 'ccache as PX4 uses it, empty cache' $first 'first'
Measure-Build 'without ccache' @{ CCACHE_DISABLE = '1' } 'none'
Measure-Build 'ccache as PX4 uses it, another empty cache' $first 'second'
Measure-Build 'the same again, with this cache' $first 'second'
Measure-Build 'ccache without a preprocessor run (CCACHE_DEPEND=1), empty cache' @{ CCACHE_DEPEND = '1' } 'depend'
Measure-Build 'the same again, with this cache' @{ CCACHE_DEPEND = '1' } 'depend'

# Runners switch the scanner of Windows off, computers of users have it on
try {
	Set-MpPreference -DisableRealtimeMonitoring $false
	Start-Sleep 5
	$on = (Get-MpComputerStatus).RealTimeProtectionEnabled
} catch { $on = $false }
if ($on) { Measure-Build 'without ccache, Microsoft Defender on' @{ CCACHE_DISABLE = '1' } 'none' } else { $results.Add('| Microsoft Defender | cannot be switched on here | |') }

$processor = Get-CimInstance Win32_Processor | Select-Object -First 1
$table = "### First build of px4_sitl_sih, $($processor.Name), $env:NUMBER_OF_PROCESSORS threads`n`n| How | Time | |`n| --- | --- | --- |`n$($results -join "`n")`n"
Write-Host $table
if ($env:GITHUB_STEP_SUMMARY) { Add-Content -Encoding UTF8 $env:GITHUB_STEP_SUMMARY $table }
