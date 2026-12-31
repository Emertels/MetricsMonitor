**[Português (Brasil)](./Help.md) | English**

# Frequently Asked Questions — MetricsMonitor V1.1.0

If you encounter an issue not covered here, please open an issue at [github.com/Emertels/MetricsMonitor/issues](https://github.com/Emertels/MetricsMonitor/issues).

---

### 1. Why is the standard build no longer flagged by Windows Defender?
The upstream `V1.86` release shipped `LibreHardwareMonitorLib.dll` `0.9.4.0`, which embedded legacy `WinRing0` and `InpOut` kernel drivers (`CVE-2020-14979`). **MetricsMonitor V1.1.0** upgrades to **`0.9.6.0`**, removing those embedded drivers completely and eliminating the Windows Defender false positive. Network, CPU, RAM, GPU, and disk metrics work without extra drivers; for kernel-level sensors (CPU/motherboard via MSR/SuperIO), you may optionally install the signed **PawnIO** driver.

### 2. How do I display or hide CPU, memory, GPU, disk, and temperatures?
- **Factory defaults (`V1.1.0`):** the taskbar shows **5 core metrics** (`Upload`, `Download`, `CPU`, `GPU`, and `Memory`, temperatures off by default), while the **Desktop Widget** shows **all `9/9` metrics** (including all 4 temperature rows and icons), with default font size **`10`** and Widget docked bottom-right with a **`1.5 cm`** margin.
- **Desktop Widget and Taskbar:** right-click and open **`Metric Options`** (**1 direct click**, no intermediate submenu). Toggle metrics via checkbox, double-click anywhere on the row, or press **`Enter`** on the selected row; reorder using **`Alt + Arrow`** (or the buttons); edit labels via double-click/`F2`; and set independent label and value colors.
- **Hardware sensors:** go to **Options → General Settings → Hardware Monitoring** and verify CPU, GPU, Disk, and Motherboard are checked (all 4 are enabled by default so temperatures can be turned on anytime).

### 3. How do dark mode, transparency, and opacity work?
- MetricsMonitor **V1.1.0** uses an **exclusively dark theme** across all windows, menus, dialogs, and tooltips (no light mode and no automatic light/dark tray icon adaptation).
- **Background opacity (Taskbar):** under **Options → Taskbar Metrics**, **`Background opacity`** (`0%–100%`) and **`Transparent background`** work cleanly with **any selected color** via **Direct2D** (metric text preserves the exact color you pick).
- **Overlay opacity (independent):** separate sliders control **Widget** and **Taskbar** hover overlays (`10%–100%`, default **`90%`**), available in both **Options** tabs and context menus. Hover overlays wait **`1 s`** before appearing (with `3.5 s` auto-dismiss) and are suppressed if you open the right-click context menu within that second to prevent visual overlap.

### 4. Do I need to restart when changing language or settings?
No. All settings are **saved automatically** (green `Settings saved automatically` indicator at the bottom-left of **Options**) and language switching updates **in real time** across all tabs, dialogs, context menus, tray tooltip, and floating Widget labels.

### 5. How does automatic language detection work?
When `language = ` is empty (**Follow system**), the app queries `GetUserDefaultUILanguage()` and loads the matching `.ini` from `language\` (**21 bundled languages** displaying native names — including **Portuguese (Brazil)**, **Portuguese (Portugal)**, **Dutch**, and **Ukrainian** — all at **`435/435`** exact key parity, capitalized main labels, and `en-US` base fallback).

### 6. How do the Minimize and Close (`×`) buttons behave on Options?
- **Minimize (`-`):** minimizes **Options** normally to the Windows taskbar.
- **Close (`×`):** configurable under **Options → General Settings → Close button (`×`)**. Defaults to **Minimize to system tray** (closes **Options** while monitoring keeps running in the tray), or can be changed to **Exit application**.
- **Menu shortcut:** clicking **General Options** from the taskbar right-click menu opens the **General Settings** tab directly.

### 7. Windows 11 taskbar overlaps Widgets or "left of taskbar" is grayed out
- Open **Options → Taskbar Metrics → Windows 11 Settings** and check **Avoid overlapping with right Widgets**.
- **Display on the left side of the taskbar** is only available when Windows 11 taskbar icons are **centered**.

### 8. Why is `Registry` disabled under `Auto Run`?
In the complete build with temperature monitoring (`LibreHardwareMonitor` hardware sensors), Windows prevents silent elevated startup through the **`Registry`** Run key whenever **UAC (User Account Control)** is enabled. MetricsMonitor therefore intentionally disables **`Registry`** and forces **`Task Scheduler (requires administrator privilege)`** so Windows auto-start works reliably.
- Hover over any of the **4 controls** under **Auto Run** (**Auto run when Windows starts**, **Reset auto run**, **Registry**, and **Task Scheduler**) to view its detailed explanation — tooltips appear **even when a control is disabled**.

### 9. How do I use Historical Traffic Statistics (List & Calendar views)?
Open it from the right-click menu (**Historical Traffic Statistics**) or **Options → General Settings → Other Options**.
- **List View:**
  - **Clear sorting:** the **`Sort by:`** dropdown and column headers (`Date`, `Upload`, `Download`, `Total Traffic`) control the same sort state; the **`↓ Newest` / `↑ Oldest`** button on the right reverses direction (`Figure` is not sortable).
  - **Oldest first:** the bottom-left checkbox sets only the initial date order when opening the window (unchecked = newest at top).
  - **Show/hide columns:** click **`Columns ▸`** (opens to the right and expands upward) or right-click the header to toggle any column (at least 1 remains visible).
  - **Row actions:** right-click any row (or press **`Enter`**, **`Ctrl+C`**, or **`Delete`**) to view details, copy, or delete entries.
  - **Responsive toolbar:** narrower windows automatically wrap toolbar controls into 2 rows without clipping the logarithmic scale dropdown.
- **Calendar View:**
  - Shows a **`Month Summary`** card (proportional **Upload/Download** bar, **Active days**, **Daily avg**, **Peak day**, **Lowest day**, and **Prev month** delta), a **`Legend:`** card with **live day counts per tier**, and a bottom blue tip bar. Hover any day for details, and use **`←`/`→`** or the mouse wheel to switch months.
- **Unit math (`TB` / `TiB`):** displayed sizes use binary base **`1024`** (`1 GB = 1024 MB`, `1 TB = 1024 GB`), so values labeled `TB` technically represent `TiB` (matching Windows Explorer convention).

### 10. How are `config.ini` and traffic history protected from resets, and how do I use `.zip` backup or factory reset?
**MetricsMonitor** places **Save to program directory** first as the primary default (above **Save to AppData**), writes `config.ini` and `history_traffic.dat` atomically (`.tmp` + `flush` + write-through replace), guards `.bak` backups, and automatically restores `config.ini` from `config.ini.bak` if corruption occurs.
- **Full `.zip` backup:** under **Options → General Settings → Other Options → Backup...**, create scheduled or manual single-file `.zip` backups (`config.ini`, `global_cfg.ini`, `history_traffic.dat`, `plugins\`, and `skins\`).
- **Factory reset:** in the same section, restores the **`V1.1.0` defaults** (Taskbar `5/13`: `UP`, `DOWN`, `CPU`, `GPU`, `MEM`; **Widget with all `9/9` metrics and icons visible**; font **`10`**, Widget bottom-right at **`1.5 cm`**) after saving a timestamped backup in `config-backup\`.

### 11. How do I use skins, plugins, and change the tray icon?
- **Skins:** place skin folders inside `skins\` next to `MetricsMonitor.exe` and select them directly via **`Change Skin`** in the Widget context menu or under **Options → Desktop Widget**. See [TutorialDeSkins.md](./TutorialDeSkins.md).
- **Plugins:** place plugin DLLs in `plugins\` and manage them directly via **`Plugin Management`** in the context menu or under **Options → General Settings → Other Options**.
- **Change Icon:** access via the taskbar context menu or **Options → General Settings → Other Options**. The compact dialog shows updated **Windows 11** dark and light tray previews (**7 icons**, including microphone) for manual icon selection.

### 12. Troubleshooting crashes
1. Restart and temporarily disable items in **Options → General Settings → Hardware Monitoring**.
2. If the crash persists, disable plugins in **Plugin Management** (or remove DLLs from `plugins\`).
3. Report remaining issues at [github.com/Emertels/MetricsMonitor/issues](https://github.com/Emertels/MetricsMonitor/issues) with details and `error.log` if present.

### 13. How does update checking work?
MetricsMonitor queries the GitHub Releases API for [Emertels/MetricsMonitor](https://github.com/Emertels/MetricsMonitor/releases) using numeric SemVer comparison, sending `no-cache` headers and a unique timestamp query on manual checks to bypass GitHub CDN caching. Click **Check now** in **Options → General Settings** or **Help → Check for Update**. The dark updater features a slim blue scrollbar, a square **`Download and Update`** button, and a **Force update** option.

### 14. Why does GPU temperature show up while CPU/motherboard/disk may show `-- °C`?
GPU telemetry works in user mode (NVAPI/D3DKMT). Low-level CPU and motherboard sensors (MSR/SuperIO) require the optional signed **PawnIO** driver (installed separately), because `LibreHardwareMonitorLib.dll 0.9.6.0` removed the legacy `WinRing0`/`InpOut` drivers that triggered Windows Defender false positives. Also verify **Disk** is checked under **Options → General Settings → Hardware Monitoring**.

### 15. Where can I read the full changelog?
See [CHANGELOG_en-us.md](./CHANGELOG_en-us.md) (English) or [CHANGELOG.md](./CHANGELOG.md) (Brazilian Portuguese) at the repository root.
