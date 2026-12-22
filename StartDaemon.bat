start "WinSmallTools" /min cmd.exe /c Release\WinSmallTools.exe WinSmallToolsConfig.xml

@start SendMessageToApp.exe -window "WinSmallTools" -msg hide > NUL