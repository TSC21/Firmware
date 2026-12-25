# Can px4.exe have hard links where the runner builds? D: is ReFS since 2026-11-30 (runner-images#15315).
foreach ($root in 'C:\', 'D:\') {
  $volume = Get-Volume -DriveLetter $root[0]
  $folder = New-Item -ItemType Directory -Force (Join-Path $root 'px4-link-test')
  Set-Content (Join-Path $folder 'a.exe') 'x'
  $script = Join-Path $folder 'link.cmake'
  Set-Content $script "file(CREATE_LINK $($folder.FullName -replace '\\','/')/a.exe $($folder.FullName -replace '\\','/')/b.exe RESULT r)`nmessage(`"hard link: `${r}`")`nfile(CREATE_LINK $($folder.FullName -replace '\\','/')/a.exe $($folder.FullName -replace '\\','/')/c.exe RESULT r SYMBOLIC)`nmessage(`"symbolic link: `${r}`")"
  Write-Host "$root $($volume.FileSystemType)"
  cmake -P $script
  cmd /c mklink /J (Join-Path $folder 'junction') $folder.FullName
  Remove-Item -Recurse -Force $folder
}
