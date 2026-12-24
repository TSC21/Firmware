# Runs every check of this folder on a Windows machine (windows-2022 runner or a desktop) and writes results.txt.
#   .\run_on_windows.ps1 [-Px4 <folder with bin\px4.exe and etc\>] [-Compiler cl|clang-cl|g++]
# Needs a developer prompt for cl and clang-cl. Without -Px4 only the API probe runs.
param([string]$Px4 = '', [string]$Compiler = 'cl')
$ErrorActionPreference = 'Continue'
Set-Location $PSScriptRoot
$results = Join-Path $PSScriptRoot 'results.txt'
function Say([string]$text) { $text | Tee-Object -FilePath $results -Append }
Remove-Item $results -ErrorAction SilentlyContinue
Say ("Windows {0}, compiler {1}, {2}" -f [Environment]::OSVersion.Version, $Compiler, (Get-Date -Format s))

switch ($Compiler) {
    'g++' { & g++ -std=c++17 -O1 -static -o winprobe.exe winprobe.cpp -lws2_32 -ladvapi32 -luser32 }
    default { & $Compiler /nologo /EHsc /std:c++17 /O1 winprobe.cpp ws2_32.lib advapi32.lib user32.lib }
}
if ($LASTEXITCODE -ne 0) { Say 'BUILD FAILED'; exit 1 }

Say '--- API probe'
& .\winprobe.exe all | ForEach-Object { Say $_ }
Say '--- tmpfile() with the rights of a standard user'
& .\winprobe.exe as_standard_user tmpfile | ForEach-Object { Say $_ }
Say '--- a real console'
Remove-Item console.txt -ErrorAction SilentlyContinue
$p = Start-Process -FilePath .\winprobe.exe -ArgumentList 'console', 'console.txt' -PassThru   # a new console window
$p.WaitForExit(20000) | Out-Null
Get-Content console.txt | ForEach-Object { Say $_ }
Say '--- closing the console window'
& .\winprobe.exe close_test | ForEach-Object { Say $_ }

if ($Px4) {
    $bin = Join-Path $Px4 'bin'; $env:PX4_SIM_MODEL = 'sihsim_quadx'
    foreach ($n in 'param', 'uorb', 'shutdown') {
        $exe = Join-Path $bin "px4-$n.exe"
        if (-not (Test-Path $exe)) { New-Item -ItemType HardLink -Path $exe -Target (Join-Path $bin 'px4.exe') | Out-Null }
    }
    $run = Join-Path $env:TEMP 'px4-probe-run'; New-Item -ItemType Directory -Force $run | Out-Null
    $log = Join-Path $run 'px4.log'
    $server = Start-Process -FilePath (Join-Path $bin 'px4.exe') -ArgumentList '-d', "`"$(Join-Path $Px4 'etc')`"" -WorkingDirectory $run -RedirectStandardOutput $log -PassThru -WindowStyle Hidden
    for ($i = 0; $i -lt 90 -and -not (Select-String -Quiet 'Startup script returned' $log); $i++) { Start-Sleep 1 }
    Say "--- px4.exe: started in $i s"

    # A client with redirected output, with a console, and next to a running or killed 'uorb top'.
    function Piped([string]$what) {
        $out = Join-Path $run 'client.txt'; $t = Get-Date
        $c = Start-Process (Join-Path $bin 'px4-param.exe') -ArgumentList 'show', '-q', 'SYS_AUTOSTART' -RedirectStandardOutput $out -PassThru -WindowStyle Hidden
        if ($c.WaitForExit(15000)) { Say ("{0}: exit {1} after {2:n2} s, output: {3}" -f $what, $c.ExitCode, ((Get-Date) - $t).TotalSeconds, ((Get-Content $out) -join ' | ')) }
        else { Say "$what`: NO ANSWER within 15 s"; $c.Kill() }
    }
    Piped 'client, output redirected'
    $c = Start-Process (Join-Path $bin 'px4-param.exe') -ArgumentList 'show', '-q', 'SYS_AUTOSTART' -PassThru   # new console window: stdout is a console
    if ($c.WaitForExit(15000)) { Say "client in a console: exit $($c.ExitCode)" } else { Say 'client in a console: NO ANSWER within 15 s'; $c.Kill() }
    $top = Start-Process (Join-Path $bin 'px4-uorb.exe') -ArgumentList 'top' -RedirectStandardOutput (Join-Path $run 'top.txt') -PassThru -WindowStyle Hidden
    Start-Sleep 4; Piped 'client while uorb top runs'
    $top.Kill(); Start-Sleep 2; Piped 'client after uorb top was killed'
    if (-not $server.HasExited) { $server.Kill() }
    Say '--- MAVLink console'
    $server = Start-Process -FilePath (Join-Path $bin 'px4.exe') -ArgumentList '-d', "`"$(Join-Path $Px4 'etc')`"" -WorkingDirectory $run -RedirectStandardOutput $log -PassThru -WindowStyle Hidden
    & python mavlink_console.py | ForEach-Object { Say $_ }
    if (-not $server.HasExited) { $server.Kill() }
}
