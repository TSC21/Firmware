# Fork only. Scene 2: PX4 with Gazebo from a Command Prompt on Windows 11, with essa0044's work from #30204 on top of
# #27297. The Command Prompt is on the left, the window of Gazebo on the right
param([string] $Command = 'make px4_sitl gz_x500_lawn', [double] $Slow = 0.2)
. "$PSScriptRoot\stage.ps1"
$folder = 'C:\px4'
Set-Stage 1920 1080 'C:\Windows\Web\Wallpaper\Windows\img19.jpg'
Set-SoftwareOpenGL "$folder\build\px4_sitl_default_gazebo\gz_ruby\ruby.exe" "$PSScriptRoot\gui.config"
$station = Start-Process python "`"$PSScriptRoot\ground_station.py`"" -WindowStyle Hidden -PassThru
# The environment is large, and starts much faster the second time
Start-Process cmd.exe "/c C:\pixi\pixi.exe run -e gazebo -m $folder\Tools\setup\windows cmd /c exit" -WindowStyle Hidden -Wait
$terminal = Open-Terminal 56 30 15 '250,6' $folder '1.12' @{ QT_OPENGL = 'desktop'; QT_OPENGL_DLL = 'opengl32'; GALLIUM_OVERRIDE_CPU_CAPS = 'sse4.1'; PX4_GZ_NO_FOLLOW = '1'; GZ_VERBOSE = '0' }
Set-Front $terminal.MainWindowHandle # PX4_GZ_NO_FOLLOW: the camera stands still, so that one sees the vehicle climb. GZ_VERBOSE: no lines about two plugins that need OpenCV and GStreamer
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
# Until the 3D view has its first picture, with a blue sky in the upper half
$pixel = [Drawing.Bitmap]::new(1, 1); $view = [Drawing.Graphics]::FromImage($pixel)
for ($i = 0; $i -lt 900; $i++) { $view.CopyFromScreen(1318, 200, 0, 0, $pixel.Size); $c = $pixel.GetPixel(0, 0); if ($c.B -gt $c.R + 15 -and $c.B -gt 90) { Write-Event 'sky'; break }; Start-Sleep -Milliseconds 100 }
Start-Sleep 2; Set-Front $terminal.MainWindowHandle
# The software renderer draws about two pictures per second here. So the simulation runs slower during the takeoff, with the
# request that PX4's px4-rc.gzsim sends for PX4_SIM_SPEED_FACTOR, and the GIF plays this part faster
[IO.File]::WriteAllText('C:\slow.cmd', "@set GZ_IP=127.0.0.1`r`n@gz service -s /world/lawn/set_physics --reqtype gz.msgs.Physics --reptype gz.msgs.Boolean --timeout 5000 --req `"real_time_factor: $Slow, max_step_size: 0.004, gravity: {x: 0, y: 0, z: -9.8}`"`r`n")
# In a process with a console of its own: this script is attached to that of the terminal, and can start nothing directly
Start-Process cmd.exe "/c C:\pixi\pixi.exe run --locked -e gazebo -m $folder\Tools\setup\windows cmd /c C:\slow.cmd > C:\slow.log 2>&1" -WindowStyle Hidden -Wait
$slowed = (Get-Content -Raw C:\slow.log) -match 'data: true'; Write-Event "simulation at ${Slow}x: $slowed"; if (-not $slowed) { Get-Content C:\slow.log | Write-Host }; $ok = $slowed -and $ok
Write-Event 'type 3'; Send-Line 'commander takeoff'; Write-Event 'entered 3'
$ok = (Wait-Text 'Takeoff detected' 90) -and $ok
foreach ($i in 1..7) { Start-Sleep 4; Save-Screen "flying-$i" }
Write-Event 'end'
Stop-Camera
Set-Content -Encoding UTF8 "$Out\text.txt" ([Keyboard]::Screen()); [Screen]::Windows() | ForEach-Object { Write-Host "window: $_" }
Get-Process px4, ruby, WindowsTerminal, ffmpeg -ErrorAction SilentlyContinue | Format-Table Name, Id, CPU
Send-Line 'shutdown'; Start-Sleep 8; $station.Kill(); [Keyboard]::Leave(); if (-not $terminal.HasExited) { $terminal.Kill() }
"RESULT $(if ($ok) { 'PASS' } else { 'FAIL' }) scene 2"; if (-not $ok) { exit 1 }; exit 0
