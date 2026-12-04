sc stop AmneziaWGTunnel$Qanat
sc delete AmneziaWGTunnel$Qanat
taskkill /IM "Qanat-service.exe" /F
taskkill /IM "Qanat.exe" /F
exit /b 0
