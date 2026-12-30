**[Português (Brasil)](./Help.md) | English**

# Frequently Asked Questions — MetricsMonitor V1.0.0

If you encounter an issue not covered here, please open an issue at [github.com/Emertels/MetricsMonitor/issues](https://github.com/Emertels/MetricsMonitor/issues).

---

### 1. Why is the standard build no longer flagged by Windows Defender?
The upstream `V1.86` release shipped `LibreHardwareMonitorLib.dll` `0.9.4.0`, which embedded legacy `WinRing0` and `InpOut` kernel drivers (`CVE-2020-14979`). **V1.0.0** upgrades to **`0.9.6.0`**, removing those embedded drivers completely and eliminating the Windows Defender false positive. GPU and disk metrics work without extra drivers; for kernel-level sensors (CPU/motherboard via MSR/SuperIO), you may optionally install the signed PawnIO driver.

### 2. How do I display CPU, memory, GPU, and temperatures?
- **Floating window:** right-click and check **Show More Info**.
- **Taskbar window:** right-click the taskbar widget → **Display Settings** and select the items you want.
- **Temperatures / GPU:** go to **Options → General Settings → Hardware Monitoring** and enable the desired items (CPU, GPU, Disk, Motherboard).

### 3. Do I need to restart when changing language or settings?
No. In **V1.0.0**, all settings are **saved automatically** (green `Settings saved automatically` indicator at the bottom-left of **Options**) and language switching updates **in real time** across all tabs, dialogs, context menus, tray tooltip, and floating window labels.

### 4. How does automatic language detection work?
When `language = ` is empty (**Follow system**), the app queries `GetUserDefaultUILanguage()` and loads the matching `.ini` from `language\` (**21 bundled languages** displaying native names — including **Portuguese (Brazil)**, **Portuguese (Portugal)**, **Dutch**, and **Ukrainian** — with primary-language fallback and `en-US` as base fallback).

### 5. How do the Minimize and Close (`×`) buttons behave on Options?
- **Minimize (`-`):** minimizes **Options** normally to the Windows taskbar.
- **Close (`×`):** configurable under **Options → General Settings → Close button (`×`)**. Defaults to **Minimize to system tray** (closes **Options** while monitoring keeps running in the tray), or can be changed to **Exit application**.

### 5. Windows 11 taskbar overlaps Widgets or "left of taskbar" is grayed out
- Open **Options → Taskbar Window → Windows 11 Settings** and check **Avoid overlapping with right Widgets**.
- **Display on the left side of the taskbar** is only available when Windows 11 taskbar icons are **centered**.

### 6. How are `config.ini` and traffic history protected from resets, and how do I factory reset?
**V1.0.0** places **Save to program directory** first as the primary default (above **Save to AppData**), writes `config.ini` and `history_traffic.dat` atomically (`.tmp` + `flush` + write-through replace), guards `.bak` backups, and automatically restores `config.ini` from `config.ini.bak` if corruption occurs. To start fresh, click **Reset to factory defaults...** in **Options → General Settings** — a timestamped backup is saved automatically in `config-backup\` first.

### 7. How do I use skins and plugins?
- **Skins:** place skin folders inside `skins\` next to `MetricsMonitor.exe` and pick them under **Other Functions → Change Skin**. See [TutorialDeSkins.md](./TutorialDeSkins.md).
- **Plugins:** place plugin DLLs in `plugins\` and manage them under **Other Functions → Plugin Management**.

### 8. Troubleshooting crashes
1. Restart and disable items in **Options → General Settings → Hardware Monitoring**.
2. If the crash persists, disable plugins in **Plugin Management** (or remove DLLs from `plugins\`).
3. Report remaining issues at [github.com/Emertels/MetricsMonitor/issues](https://github.com/Emertels/MetricsMonitor/issues) with details and `error.log` if present.

### 9. How does update checking work?
MetricsMonitor queries the GitHub Releases API for [Emertels/MetricsMonitor](https://github.com/Emertels/MetricsMonitor/releases) using numeric SemVer comparison. Click **Check now** in **Options → General Settings** or **Help → Check for Update**.

### 10. Why does GPU temperature show up while CPU/motherboard/disk may show `-- °C`?
GPU telemetry works in user mode (NVAPI/D3DKMT). Low-level CPU and motherboard sensors (MSR/SuperIO) require the optional signed **PawnIO** driver (installed separately), because `LibreHardwareMonitorLib.dll 0.9.6.0` removed the legacy `WinRing0`/`InpOut` drivers that triggered Windows Defender false positives. Also verify **Disk** is checked under **Options → General Settings → Hardware Monitoring**.

### 11. Where can I read the full changelog?
See [CHANGELOG_en-us.md](./CHANGELOG_en-us.md) (English) or [CHANGELOG.md](./CHANGELOG.md) (Brazilian Portuguese) at the repository root.
