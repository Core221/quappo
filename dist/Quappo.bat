@echo off
setlocal
set "APP=%~dp0"
set "PATH=%APP%;C:\Windows\System32;C:\Windows"
set "GST_PLUGIN_PATH=%APP%lib\gstreamer-1.0"
set "GST_PLUGIN_SYSTEM_PATH=%APP%lib\gstreamer-1.0"
set "GST_PLUGIN_SYSTEM_PATH_1_0=%APP%lib\gstreamer-1.0"
set "GST_REGISTRY=%LOCALAPPDATA%\Quappo\gst-registry.bin"
if not exist "%LOCALAPPDATA%\Quappo" mkdir "%LOCALAPPDATA%\Quappo"
"%APP%Quappo.exe" %*
