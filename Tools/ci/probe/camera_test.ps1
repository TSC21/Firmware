# Fork only. Three seconds of recording before the long build, so that a mistake shows early
. "$PSScriptRoot\stage.ps1"
Set-Stage 1920 1080 'C:\Windows\Web\Wallpaper\Windows\img19.jpg'
$terminal = Open-Terminal 100 36 16 '300,24' 'C:\'; Set-Front $terminal.MainWindowHandle
Start-Camera 'camera-test' 240 0 1440 1080; Write-Event 'start'; Send-Line 'ver'; $ok = Wait-Text 'Version 10' 10; Start-Sleep 2; Stop-Camera; Save-Screen 'camera-test'
[Keyboard]::Leave(); $terminal.Kill(); "camera-test.mkv: $((Get-Item "$Out\camera-test.mkv").Length) bytes"; if (-not $ok) { exit 1 }; exit 0
