# Fork only. Scene 2: PX4 with Gazebo from a Command Prompt on Windows 11, with essa0044's work from #30204 on top of
# #27297. The Command Prompt is on the left, the window of Gazebo on the right
param([string] $Command = 'make px4_sitl gz_x500_lawn')
. "$PSScriptRoot\stage.ps1"
$folder = 'C:\px4'
Set-Stage 1920 1080 'C:\Windows\Web\Wallpaper\Windows\img19.jpg'
Set-SoftwareOpenGL "$folder\build\px4_sitl_default_gazebo\gz_ruby\ruby.exe" "$PSScriptRoot\gui.config"
$station = Start-Process python "`"$PSScriptRoot\ground_station.py`"" -WindowStyle Hidden -PassThru
$terminal = Open-Terminal 56 41 15 '250,6' $folder '1.12' @{ QT_OPENGL = 'desktop'; QT_OPENGL_DLL = 'opengl32'; GALLIUM_OVERRIDE_CPU_CAPS = 'sse4.1' }
Set-Front $terminal.MainWindowHandle
[Screen]::Windows() | ForEach-Object { Write-Host "window: $_" }; Save-Screen 'before'
[Screen]::PlaceWhenItOpens('Gazebo Sim', 966, 6, 704, 1018)
Start-Camera 'scene2' 240 0 1440 1080
Start-Sleep 1
Write-Event 'type 1'; Send-Line 'pixi run -e gazebo -m Tools\setup\windows cmd'; Write-Event 'entered 1'
$ok = Wait-Text '(?s)windows cmd.*Microsoft Windows.*C:\\px4>\s*$' 90
Start-Sleep -Milliseconds 700
Write-Event 'type 2'; Send-Line $Command; Write-Event 'entered 2'
$ok = (Wait-Text 'px4 starting' 400) -and $ok
for ($i = 0; $i -lt 1200; $i++) { if ([Screen]::Windows() | Where-Object { $_ -match "Gazebo Sim$" }) { Write-Event 'window'; break }; Start-Sleep -Milliseconds 100 }
$ok = (Wait-Text 'Ready for takeoff' 240) -and $ok
Save-Screen 'ready'
Start-Sleep 6 # until the picture in the window stands still
Write-Event 'type 3'; Send-Line 'commander takeoff'; Write-Event 'entered 3'
$ok = (Wait-Text 'Takeoff detected' 90) -and $ok
foreach ($i in 1..4) { Start-Sleep 4; Save-Screen "flying-$i" }
Write-Event 'end'
Stop-Camera
Set-Content -Encoding UTF8 "$Out\text.txt" ([Keyboard]::Screen()); [Screen]::Windows() | ForEach-Object { Write-Host "window: $_" }
Get-Process px4, ruby, WindowsTerminal, ffmpeg -ErrorAction SilentlyContinue | Format-Table Name, Id, CPU
Send-Line 'shutdown'; Start-Sleep 8; $station.Kill(); [Keyboard]::Leave(); if (-not $terminal.HasExited) { $terminal.Kill() }
"RESULT $(if ($ok) { 'PASS' } else { 'FAIL' }) scene 2"; if (-not $ok) { exit 1 }; exit 0
