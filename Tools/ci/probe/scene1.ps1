# Fork only. Scene 1: PX4 with SIH in a Command Prompt on Windows 11, with the commands of the guide
. "$PSScriptRoot\stage.ps1"
$folder = 'C:\px4'
Set-Stage 1920 1080 'C:\Windows\Web\Wallpaper\Windows\img19.jpg'
Save-Screen 'desktop'
$terminal = Open-Terminal 100 38 16 '300,12' $folder # 38 rows: PX4's banner stays until "Ready for takeoff!"
$window = $terminal.MainWindowHandle; Set-Front $window
[Screen]::Windows() | ForEach-Object { Write-Host "window: $_" }
Save-Screen 'before'
Start-Camera 'scene1' 240 0 1440 1080
Start-Sleep 2
Write-Event 'type 1'; Send-Line 'pixi run -m Tools\setup\windows cmd'; Write-Event 'entered 1'
$ok = Wait-Text '(?s)windows cmd.*Microsoft Windows.*C:\\px4>\s*$' 60
Start-Sleep -Milliseconds 700
Write-Event 'type 2'; Send-Line 'make px4_sitl_sih sihsim_quadx'; Write-Event 'entered 2'
$ok = (Wait-Text 'px4 starting' 180) -and $ok
$ok = (Wait-Text 'Startup script returned' 60) -and $ok
$ok = (Wait-Text 'Ready for takeoff' 90) -and $ok
Start-Sleep -Milliseconds 900
Write-Event 'type 3'; Send-Line 'commander takeoff'; Write-Event 'entered 3'
$ok = (Wait-Text 'Takeoff detected' 60) -and $ok
Start-Sleep 5
Write-Event 'end'
Stop-Camera
Save-Screen 'after'
Set-Content -Encoding UTF8 "$Out\text.txt" ([Keyboard]::Screen()); [Screen]::Windows() | ForEach-Object { Write-Host "window: $_" }
Send-Line 'shutdown'; Start-Sleep 5; [Keyboard]::Leave(); if (-not $terminal.HasExited) { $terminal.Kill() }
"RESULT $(if ($ok) { 'PASS' } else { 'FAIL' }) scene 1"; if (-not $ok) { exit 1 }; exit 0
