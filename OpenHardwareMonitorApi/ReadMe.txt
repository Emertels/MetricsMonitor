OpenHardwareMonitorApi — Bridge C++/CLI (MetricsMonitor V1.0.0)
===============================================================

Este modulo atua como camada de integracao C++/CLI entre o executavel nativo
MetricsMonitor.exe (x64) e a biblioteca gerenciada LibreHardwareMonitorLib.dll 0.9.6.0
(.NET Framework 4.7.2).

Sem drivers legados embutidos (WinRing0/InpOut removidos).
Sensores de baixo nivel (MSR/SuperIO) suportam o driver assinado opcional PawnIO.
