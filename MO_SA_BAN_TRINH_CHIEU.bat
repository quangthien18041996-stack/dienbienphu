@echo off
title Mo Sa Ban 3D Dien Bien Phu (Tu dong phat nhac ngay khi mo)
set "LOCAL_HTML=%~dp0index.html"
set "PROFILE_DIR=%TEMP%\SaBanDienBienPhu_Kiosk"

set "BROWSER="
if exist "C:\Program Files\Google\Chrome\Application\chrome.exe" set "BROWSER=C:\Program Files\Google\Chrome\Application\chrome.exe"
if not defined BROWSER if exist "C:\Program Files (x86)\Google\Chrome\Application\chrome.exe" set "BROWSER=C:\Program Files (x86)\Google\Chrome\Application\chrome.exe"
if not defined BROWSER if exist "C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe" set "BROWSER=C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe"
if not defined BROWSER if exist "C:\Program Files\Microsoft\Edge\Application\msedge.exe" set "BROWSER=C:\Program Files\Microsoft\Edge\Application\msedge.exe"

if defined BROWSER (
  start "" "%BROWSER%" --user-data-dir="%PROFILE_DIR%" --autoplay-policy=no-user-gesture-required --start-maximized --app="file:///%LOCAL_HTML:\=/%"
) else (
  start "" "%LOCAL_HTML%"
)
