**[Português (Brasil)](./README.md) | English**

[![Release](https://img.shields.io/github/v/release/Emertels/MetricsMonitor?style=flat-square&label=Release)](https://github.com/Emertels/MetricsMonitor/releases/latest)
[![Release CI](https://img.shields.io/github/actions/workflow/status/Emertels/MetricsMonitor/main.yml?branch=master&label=Release%20CI&logo=github&style=flat-square)](https://github.com/Emertels/MetricsMonitor/actions)
[![Platform](https://img.shields.io/badge/platform-Windows%20x64-0078D4?style=flat-square)](https://github.com/Emertels/MetricsMonitor/releases/latest)
[![Languages](https://img.shields.io/badge/languages-21-60CDFF?style=flat-square)](#-21-supported-languages)
[![License](https://img.shields.io/badge/license-Anti%20996-blue?style=flat-square)](./LICENSE)

# MetricsMonitor V1.1.0

Portable Windows network and hardware monitor (**complete standard x64 edition**, no installer) featuring a customizable floating Widget, embedded taskbar display, skins, traffic history with a monthly dashboard, plugin support, and an **exclusively dark theme**.

> **Current release: `V1.1.0`** — independent edition based on the original `V1.86` codebase with hundreds of improvements across security, dark UI, Direct2D transparency, cross-dialog parity, single-file `.zip` backups, overhauled traffic history, integrated GitHub updates, and 21 complete languages.
>
> **Why standard complete `x64` only (no Lite)?** Unlike the original project (which shipped **6 separate packages** — `x64`, `x64_Lite`, `x86`, `x86_Lite`, `arm64ec`, and `arm64ec_Lite`), this edition prioritizes a **single complete `x64` build**. The program itself is already ultra-lightweight and tiny, making a **Lite** edition completely unnecessary; focusing strictly on standard `x64` also makes maintenance sustainable and delivers better stability and faster updates.

---

## Screenshots

*Click any screenshot to view it at full resolution.*

<table>
  <tr>
    <td align="center" width="50%">
      <a href="./options-general.png">
        <img src="./options-general.png" alt="MetricsMonitor — General Settings tab" width="100%" />
      </a>
      <br /><strong>General Settings</strong>
      <br /><sub>Languages, GitHub updates, Task Scheduler auto-start (with tooltips), alerts, and hardware monitoring.</sub>
    </td>
    <td align="center" width="50%">
      <a href="./options-taskbar.png">
        <img src="./options-taskbar.png" alt="MetricsMonitor — Taskbar Metrics tab" width="100%" />
      </a>
      <br /><strong>Taskbar Metrics</strong>
      <br /><sub>Font, colors, Metric Options, Background opacity, Overlay Opacity, spacing, and resource usage graph.</sub>
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <a href="./options-main-window.png">
        <img src="./options-main-window.png" alt="MetricsMonitor — Desktop Widget tab" width="100%" />
      </a>
      <br /><strong>Desktop Widget</strong>
      <br /><sub>Font, per-skin colors, Metric Options, skins, Widget &amp; Overlay opacity, default corner, and margin.</sub>
    </td>
    <td align="center" width="50%">
      <a href="./options-about.png">
        <img src="./options-about.png" alt="MetricsMonitor — About tab" width="100%" />
      </a>
      <br /><strong>About</strong>
      <br /><sub>Unified dark banner, curator credit, bundled libraries, 30 quick tips, and official links.</sub>
    </td>
  </tr>
</table>

<table>
  <tr>
    <td align="center" width="50%">
      <a href="./widget-tooltip-showcase.jpg">
        <img src="./widget-tooltip-showcase.jpg" alt="MetricsMonitor — Skin 00 Widget and aligned taskbar metrics" width="100%" />
      </a>
      <br /><strong>Floating Widget and taskbar metrics</strong>
      <br /><sub>Skin 00 (Default) docked bottom-right (1.5 cm) with 5 default color-coded taskbar metrics.</sub>
    </td>
    <td align="center" width="50%">
      <a href="./tooltip-hover-showcase.jpg">
        <img src="./tooltip-hover-showcase.jpg" alt="MetricsMonitor — Dark hover overlay over the Widget or taskbar metrics" width="100%" />
      </a>
      <br /><strong>Dark hover overlay (Widget &amp; taskbar)</strong>
      <br /><sub>Live summary on hover (1 s delay, independent opacity, and <code>#60CDFF</code> indicators).</sub>
    </td>
  </tr>
</table>

<table>
  <tr>
    <td colspan="2" align="center">
      <a href="./metric-options-showcase.jpg">
        <img src="./metric-options-showcase.jpg" alt="MetricsMonitor — Unified Metric Options Taskbar and Desktop dialogs" width="100%" />
      </a>
      <br /><strong>Metric Options (Taskbar &amp; Desktop)</strong>
      <br /><sub>One-click unified panel: <code>5/13</code> on Taskbar and <code>9/9</code> on Widget, <code>Abbreviate</code>, <code>Bold</code>, <code>#60CDFF</code> active dots, separate label/value colors, and 4 blue tips.</sub>
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <a href="./history-traffic-list.png">
        <img src="./history-traffic-list.png" alt="MetricsMonitor — Historical Traffic Statistics List View" width="100%" />
      </a>
      <br /><strong>Historical Traffic — List View</strong>
      <br /><sub>Synced sorting, <code>↓ Newest</code> button, <code>Oldest first</code>, <code>Columns ▸</code> menu, and 3 blue tips.</sub>
    </td>
    <td align="center" width="50%">
      <a href="./history-traffic-calendar.png">
        <img src="./history-traffic-calendar.png" alt="MetricsMonitor — Historical Traffic Statistics Calendar View" width="100%" />
      </a>
      <br /><strong>Historical Traffic — Calendar View</strong>
      <br /><sub><strong>Month Summary</strong> card, proportional Upload/Download bar, <strong>Legend</strong> day counts, and blue tip bar.</sub>
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <a href="./change-skin-showcase.png">
        <img src="./change-skin-showcase.png" alt="MetricsMonitor — Change Skin dialog" width="100%" />
      </a>
      <br /><strong>Change Skin</strong>
      <br /><sub>16 bundled skins, Widget abbreviation toggle, live preview, and scheduled skin switching.</sub>
    </td>
    <td align="center" width="50%">
      <a href="./backup-settings-showcase.png">
        <img src="./backup-settings-showcase.png" alt="MetricsMonitor — Backup Settings dialog" width="100%" />
      </a>
      <br /><strong>Backup Settings</strong>
      <br /><sub>Single-file <code>.zip</code> archives, automatic schedule, granular scopes, and manual backup picker.</sub>
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <a href="./dark-color-studio-showcase.png">
        <img src="./dark-color-studio-showcase.png" alt="MetricsMonitor — Native dark Color Studio" height="290" />
      </a>
      <br /><strong>Color Studio (Dark)</strong>
      <br /><sub>127-hex honeycomb, Standard/Custom tabs, eyedropper, live hover preview, instant click-apply, and blue tip.</sub>
    </td>
    <td align="center" width="50%">
      <a href="./choose-font-showcase.png">
        <img src="./choose-font-showcase.png" alt="MetricsMonitor — Native dark Font Picker" height="290" />
      </a>
      <br /><strong>Choose Font (Dark)</strong>
      <br /><sub>Native dark font picker with live search, <code>5–15</code>/<code>5–50</code> limits, effects, and live preview.</sub>
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <a href="./select-connections-showcase.png">
        <img src="./select-connections-showcase.png" alt="MetricsMonitor — Select network connections dialog" height="198" />
      </a>
      <br /><strong>Select Connections</strong>
      <br /><sub>Dark Fluent checkboxes, multi-adapter support, and double-click or <code>Enter</code> toggling.</sub>
    </td>
    <td align="center" width="50%">
      <a href="./change-icon-showcase.png">
        <img src="./change-icon-showcase.png" alt="MetricsMonitor — Change Notify Icon dialog" height="198" />
      </a>
      <br /><strong>Change Notify Icon</strong>
      <br /><sub>Compact dialog with updated Windows 11 tray preview (7 icons, including microphone) and <strong>Show Notify Icon</strong> toggle.</sub>
    </td>
  </tr>
</table>

---

## 🛡️ Clean Windows Defender scan (no false positive)

In the **original complete `V1.86` build**, Windows Defender frequently flagged the executable as a virus/threat because it bundled `LibreHardwareMonitorLib.dll` `0.9.4.0` with legacy `WinRing0` and `InpOut` drivers (`CVE-2020-14979`).

In **`V1.1.0`**, the library remains on **`LibreHardwareMonitorLib.dll` `0.9.6.0`** (9 runtime DLLs + `OpenHardwareMonitorApi.dll`), **completely removing embedded `.sys`, `WinRing0`, and `InpOut` drivers**. The release passes Microsoft Defender cleanly:

- **Network, CPU, RAM, GPU, and storage** monitoring work without legacy drivers.
- For kernel-level sensors (CPU/motherboard temperature via MSR/SuperIO), you can optionally install the signed **PawnIO** driver separately.

---

## ✨ Key improvements over base `V1.86`

| Area | Original base (`V1.86`) | This edition (`V1.1.0`) |
| --- | --- | --- |
| **Security / Antivirus** | `LibreHardwareMonitorLib.dll` `0.9.4.0` embedding `WinRing0`/`InpOut` (`CVE-2020-14979`), flagged by Windows Defender | **`LibreHardwareMonitorLib.dll` `0.9.6.0`** + optional signed PawnIO support; zero embedded legacy drivers and clean Defender scan |
| **Target edition** | 6 separate packages (`x64`, `x64_Lite`, `x86`, `x86_Lite`, `arm64ec`, `arm64ec_Lite`) | **Single package: portable complete `x64` edition** (focused on maintaining one standard architecture with higher stability and quality instead of splitting effort across `x86`, `arm64ec`, and Lite variants) |
| **Exclusively dark UI & opacity** | Light-mode menus, settings dialogs, popups, tooltips, and icon | **Unified dark theme (no light mode)**: dark title bars (`DWMWA_USE_IMMERSIVE_DARK_MODE`), native dark menus (`ForceDark`), **unlocked owner-centered** dark popups, **hover overlays with `1 s` delay**, `3.5 s` auto-dismiss, right-click suppression, and **independent opacity** (Widget & Taskbar, `10–100%`, default **`90%`**), **`Background opacity` (`0–100%`)** + **`Transparent background`** for any color via **Direct2D**, native dark font picker (`CDarkFontDlg`), dark spinners, **immediate blue `ThinScroll` with zero `1 px` seam**, dark **License** window, and `v1.1.0` **About** tab with **30 tips and suggestions** |
| **Visuals, dividers & blue titles** | Misaligned white groupbox borders and blurry disabled text | **Subtle separation lines (`#464646`)** horizontally and vertically, **accent blue section titles (`#60CDFF`)**, **GDI+ Fluent vector checkboxes/radios**, crisp `ClearType` text, **sharper bold rendering**, and **tighter vertical spacing** in **Taskbar Metrics** |
| **Overlap fixes & ergonomics** | Overlapping controls when resizing or switching languages | **Fully responsive layout** (`AFX_DIALOG_LAYOUT` `59/59` + `PostResizeLayout()`), **universal `Enter` toggling**, working **`Alt + Arrow`** via `WM_SYSKEYDOWN`, **precise taskbar right-click**, **hover tooltips on all 4 `Auto Run` controls** (including when disabled by UAC, 21 locales), **`General Options`** on taskbar opening **General Settings** directly, and **compact `Change Icon` dialog** (~30% narrower, no light/dark auto-adapt, updated **7-icon Windows 11** dark & light previews) |
| **Metrics, colors & parity** | Fixed order, double-click colors, blocking modal dialogs, no cross-highlight | **Unified `Metric Options` panel** (**1 direct click** from context menus, zero scrollbars): **Fluent checkboxes + `#60CDFF` active dots**, **reordering** (Taskbar), **mathematically aligned columns**, **inline editing** (`F2`/double-click), **`Abbreviate`** (default `true`), independent **`Bold`**, **separate label/value colors** across all **16 Widget skins** and Taskbar, **modeless dark color studio (`DarkColorDlg`)**, **`Choose Font...`** placed beside `Restore Previous State`, **horizontal auto-widening**, **4 blue tips**, and **live 21-language label re-translation** |
| **Complete Historical Traffic** | Basic table with no size sorting, no column hiding, and sparse Calendar tab | **List View** with **2-row responsive toolbar**, synced sorting (`Date`, `Upload`, `Download`, `Total Traffic`) + **`↓ Newest` / `↑ Oldest`** button on the far right, **`Oldest first`**, **`Columns ▸`** menu (opens right & upward to toggle any column, persisted in `hidden_columns`), row actions (`Details`, `Copy`, `Delete` via right-click / `Enter` / `Ctrl+C` / `Delete`), and **3 blue tips**. **Calendar View** with **`Month Summary`** card (Upload/Download `%` bar, **Active days**, **Daily avg**, **Peak day**, **Lowest day**, **Prev month** delta), **`Legend:`** live day counts, and bottom blue tip bar |
| **Auto-save & `.zip` backup** | `OK`, `Cancel`, and `Apply` buttons; no full scheduled backup | **Automatic real-time save & apply** (200 ms in **Options**; instant on secondary dialogs) and full **Backup...** manager using **single-file `.zip` archives** (`backup_DD-MM-YYYY_HH.MM.SS.zip`, legacy `.env` compatible) bundling `global_cfg.ini`, `history_traffic.dat`, `plugins\`, and `skins\`, **Select Manual Backup...**, multi-select (`Ctrl+Click`, `Shift+Click`, `Ctrl+A`, `Delete`), **right-click menu**, **auto folder watcher + `F5`**, dark confirmation, and faithful restore |
| **21 independent languages** | 18 files with missing keys, abbreviations, third-party credits, and Chinese defaults | **21 complete languages** (**`435/435`** section-scoped keys in exact parity, including **Portuguese (Portugal)**, **Dutch**, and **Ukrainian**), native names, capitalized **`Widget`/`Widgets`** and main metric nouns, **`Overlay Opacity`**, independent **Widget** vs **Taskbar** abbreviation, **30 tips and suggestions** in `LocalizedExtras.h`, OS auto-detection, live switching, and `en-US` fallback |
| **Atomic config & `V1.1.0` defaults** | Risk of truncated or reset `config.ini` and traffic history | Binary reads stripping UTF-8 BOM; **atomic writes** (`.tmp` + `flush()` + `MoveFileExW` `MOVEFILE_WRITE_THROUGH`), guarded `.bak` backups, **automatic startup recovery**, and **new factory defaults**: **`5/13` taskbar metrics** (`UP`, `DOWN`, `CPU`, `GPU`, `MEM`, temps off), **Desktop Widget with all `9/9` metrics and 4 temperature icons visible**, **default font size `10`**, Widget docked **bottom-right (`1.5 cm`)**, `backup_auto_enable = true` |
| **Independent updater** | Gitee, legacy links, and string-based version comparison | **GitHub Releases API only (`Emertels/MetricsMonitor`)**, **`Cache-Control: no-cache`** + `?_=<ticks>` bypassing CDN cache on manual checks, **native dark updater (`UpdateDlg.h`)** with slim blue **`ThinScroll`**, square **`Download and Update`** button, live blue progress bar, relayout on reopen, auto-close/relaunch toggles, and **Force update** |
| **Stability, menus & logs** | Null-value reads, divide-by-zero, repeated error dialogs, asymmetric menus | Safe `Nullable<float>` checks, divide-by-zero guard, classical-taskbar gap guard, **real-time flushed UTF-8 `error.log`**, **3,408 English-standardized comments**, **clean top-level context menus without `Other Functions` submenu** (**`Metric Options`** → **`Change Skin`** / **`Plugin Management`** → **`General Options`**; non-bold items including **`Connection Details`**), **modular metric and icon reflow** across all 16 skins (`Skin 00`/`01` at **`236 px`** / **`206 px`**) |

---

## 🌍 21 supported languages

All **21 languages** maintain **435/435 exact key parity**, display their **native names in the selector**, keep **`Widget`/`Widgets`** and main metric nouns capitalized, were independently reviewed (zero translator credits inside the UI), switch **live without restarting**, and **auto-detect your Windows UI language** on first launch (`en-US` base fallback):

| Language | Code (`BCP 47`) | File |
| --- | :---: | --- |
| 🇨🇳 Chinese (Simplified) | `zh-CN` | `Simplified_Chinese.ini` |
| 🇹🇼 Chinese (Traditional) | `zh-TW` | `Traditional_Chinese.ini` |
| 🇳🇱 **Dutch (*Nederlands*)** *(new)* | `nl-NL` | `Dutch.ini` |
| 🇺🇸 English | `en-US` | `English.ini` |
| 🇫🇷 French (*Français*) | `fr-FR` | `French.ini` |
| 🇩🇪 German (*Deutsch*) | `de-DE` | `German.ini` |
| 🇮🇱 Hebrew | `he-IL` | `Hebrew.ini` |
| 🇭🇺 Hungarian (*Magyar*) | `hu-HU` | `Hungarian.ini` |
| 🇮🇹 Italian (*Italiano*) | `it-IT` | `Italian.ini` |
| 🇯🇵 Japanese | `ja-JP` | `Japanese.ini` |
| 🇰🇷 Korean | `ko-KR` | `Korean.ini` |
| 🇵🇱 Polish (*Polski*) | `pl-PL` | `Polish.ini` |
| 🇧🇷 Portuguese (Brazil) | `pt-BR` | `Portuguese_Brazilian.ini` |
| 🇵🇹 **Portuguese (Portugal)** *(new)* | `pt-PT` | `Portuguese_Portugal.ini` |
| 🇷🇺 Russian | `ru-RU` | `Russian.ini` |
| 🇸🇮 Slovenian (*Slovenščina*) | `sl-SI` | `Slovenian.ini` |
| 🇪🇸 Spanish (*Español*) | `es-ES` | `Spanish.ini` |
| 🇪🇸 Spanish — Spain (*Español — España*) | `es-ES` | `Spanish_Spain.ini` |
| 🇹🇷 Turkish (*Türkçe*) | `tr-TR` | `Turkish.ini` |
| 🇺🇦 **Ukrainian (*Українська*)** *(new)* | `uk-UA` | `Ukrainian.ini` |
| 🇻🇳 Vietnamese (*Tiếng Việt*) | `vi-VN` | `Vietnamese.ini` |

---

## ⚙️ Complete edition features

- Real-time monitoring of **download/upload speed**, **CPU**, **memory**, **GPU**, **disk**, and **temperatures**.
- Automatic or manual network adapter selection across multiple interfaces.
- Customizable floating **Widget** with **16 skins** (`.ini` / `.xml`, transparent PNG support) and configurable corner margin (`0.5–2.5 cm`, default **`1.5 cm`** bottom-right).
- Embedded taskbar display with **`5/13` default metrics** (`Upload`, `Download`, `CPU`, `GPU`, `Memory`), mathematically aligned columns, usage/speed graphs, Windows 11 alignment options, **`Background opacity` (`0–100%`)**, and **`Transparent background`** via Direct2D.
- **Dark hover overlays** with **`1 s` delay**, **`3.5 s` auto-dismiss**, right-click suppression, and **independent opacity** for Widget and Taskbar.
- **Single-click** (`IDC_HAND`) per-item label and value color customization with all-white defaults, **Restore Default**, **`Choose Font...`** beside **Restore Previous State**, and 3-pulse `#60CDFF` row flash.
- Complete **Historical Traffic Statistics** with **List View** (synced sorting, **`↓ Newest`**, **`Oldest first`**, **`Columns ▸`** menu, details/copy/delete, and responsive 2-row toolbar) and **Calendar View** (**`Month Summary`**, Upload/Download bar, **`Legend:`** live day counts, and blue tip bar).
- Full **Backup...** manager under **Options → General Settings → Other Options** (single-file `backup_DD-MM-YYYY_HH.MM.SS.zip` archives in `config-backup\`, legacy `.env` compatible, **Select Manual Backup...**, multi-select, right-click menu, automatic folder watcher + `F5`, scheduler, granular scopes per window, `global_cfg.ini`, `history_traffic.dat`, plugin configs, and skins).
- Compact **`Change Icon`** dialog with updated **Windows 11** dark and light tray previews (**7 icons**, including microphone).
- Plugin support (`plugins\*.dll`) and 2-row **Other Options** (`Backup`, `Reset to Factory Defaults` / `Connection Details`, `Historical Traffic Statistics`, `Change Icon`, `Plugin Management`).
- Portable mode enabled by default (`global_cfg.ini` created automatically with `portable_mode = true`), with safe factory reset (automatic backup inside `config-backup\`).

---

## 🚀 Quick start

1. Download `MetricsMonitor-V1.1.0-x64-Portable.zip` from [Releases](https://github.com/Emertels/MetricsMonitor/releases/latest).
2. Extract to any writable folder and run `MetricsMonitor.exe`.
3. Your Windows display language is detected automatically on first launch and can be changed live under **Options → General Settings → Language** without restarting.
4. Right-click the floating **Widget**, **taskbar**, or tray icon to open **`Metric Options`**, **`Change Skin`**, **`Historical Traffic Statistics`**, **`Connection Details`**, or **`General Options`**.

> **Hardware monitoring notice:** sensors (**CPU, GPU, Disk, and Motherboard**) are enabled under **Hardware Monitoring** using the bundled `LibreHardwareMonitor 0.9.6.0` library (Defender-clean, no legacy drivers). By default, the **Desktop Widget** shows all **`9/9` metrics and temperature icons**, while the **taskbar** starts with **`5/13` core metrics** (`UP`, `DOWN`, `CPU`, `GPU`, `MEM`) — toggle any item anytime inside **`Metric Options`**.

---

## 📦 Portable package layout (`MetricsMonitor-V1.1.0-x64-Portable.zip`)

Clean **85-file** package (no `config.ini`, traffic history, or user backups):

```text
MetricsMonitor/
├── MetricsMonitor.exe
├── OpenHardwareMonitorApi.dll
├── LibreHardwareMonitorLib.dll (+ 8 runtime DLLs)
├── LICENSE                     # Anti 996 License
├── language/                   # 21 languages (.ini, 435/435 exact key parity)
└── skins/                      # 16 English-named bundled skins (52 files, Skin 00..Skin 15)
```

---

## 🛠️ Building locally

Requirements:
- **Visual Studio 2022** or **Build Tools 2022** with `v143` (C++), **ATL/MFC**, and **C++/CLI**
- **Windows 11 SDK** (`10.0.22621.0`)
- **.NET Framework 4.7.2 Developer Pack**

```powershell
& "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\MSBuild\Current\Bin\MSBuild.exe" `
  "MetricsMonitor.sln" -t:MetricsMonitor -p:Configuration=Release -p:Platform=x64 `
  -p:PlatformToolset=v143 -p:WindowsTargetPlatformVersion=10.0.22621.0 -m -v:minimal
```

Microsoft Defender scan:

```powershell
& "C:\Program Files\Windows Defender\MpCmdRun.exe" -Scan -ScanType 3 -File "Bin\x64\Release"
```

---

## 📚 Documentation

- [Changelog (`CHANGELOG_en-us.md`)](./CHANGELOG_en-us.md) • [Registro de alterações (`CHANGELOG.md`)](./CHANGELOG.md)
- [FAQ (`Help_en-us.md`)](./Help_en-us.md) • [Perguntas frequentes (`Help.md`)](./Help.md)
- [Skin creation guide (`TutorialDeSkins.md`)](./TutorialDeSkins.md)
- [Bilingual technical reference for agents & maintainers (`AGENTS.md`)](./AGENTS.md)
- [Portuguese README (`README.md`)](./README.md)

---

## 👨‍💻 About the Author

Maintained and overhauled by **Emerson Teles** (**Emertels**).

Technology enthusiast focused on systems maintenance, practical Windows utilities, intelligent automation, and technical software localization into Brazilian Portuguese (PT-BR).

### 🛠️ Other Projects & Contributions

- [AI-Chat-Vault](https://github.com/Emertels/AI-Chat-Vault) — Portable backup and recovery of local conversations from 20 AI coding tools.
- [AmbientTime](https://github.com/Emertels/AmbientTime) — Lightweight unified Live Wallpaper for Android 14+ and Android TV in 10 languages.
- [Antigravity — Tradução PT-BR](https://github.com/Emertels/Antigravity-Traducao-PTBR) — Full PT-BR localization for Google Antigravity Desktop.
- [A4Tech G10-810FL Remapper](https://github.com/Emertels/A4Tech-G10-810FL-Remapper) — Portable native remapper utility for Windows 10/11.
- [FileFlow](https://github.com/Emertels/FileFlow) — High-speed direct LAN file transfers across Android phones, tablets, Android TV, and Google TV.
- [ICYoosee Viewer](https://github.com/Emertels/ICYoosee-Viewer) — Lightweight portable desktop viewer for ICSee / Xiongmai and ONVIF cameras on Windows.
- [Nocturne Dock](https://github.com/Emertels/NocturneDock) — Portable minimalist dock for Windows with multiple independent docks.
- [Office-2024-Installer](https://github.com/Emertels/Office-2024-Installer) — Portable PowerShell manager for Microsoft Office LTSC Professional Plus 2024 via official ODT.
- [PSBBN-Translator](https://github.com/Emertels/PSBBN-Translator) — Automated translation and localization suite for PSBBN Definitive Project (PlayStation 2) in 40 languages.
- [ROCCAT-Torch-Fix](https://github.com/Emertels/ROCCAT-Torch-Fix) — PowerShell and C# fix for the ROCCAT Torch microphone on Windows.
- [Silent Hill 5 Camera Fix](https://github.com/Emertels/Silent-Hill-5-Camera-Fix) — Camera fix and independent sensitivity for Silent Hill: Homecoming (PC).
- [Studio-Vox](https://github.com/Emertels/Studio-Vox) — Multilingual (10 languages) Text-to-Speech studio, multi-voice directing, and transcription tool.
- [Suite-Emuladores](https://github.com/Emertels/Suite-Emuladores) — Smart PowerShell suite for downloading and updating 57 emulators and frontends on Windows.
- [Total-Apps](https://github.com/Emertels/Total-Apps) — Lightweight multilingual (11 languages) app manager for Android TV, Google TV, and TV Boxes.
- [Xbox 360 Controller Calibration Tool](https://github.com/Emertels/Xbox-360-Controller-Calibration-Tool) — Advanced calibration tool for Xbox 360 controllers on Windows.
- [ZCode — Tradução PT-BR](https://github.com/Emertels/ZCode-Traducao-PTBR) — Full PT-BR localization for ZCode Desktop.

### 🌐 Connect & Official Channels

<div align="left">

[![GitHub](https://img.shields.io/badge/GitHub-Emertels-181717?style=for-the-badge&logo=github&logoColor=white)](https://github.com/emertels)
[![Website](https://img.shields.io/badge/Website-Emerson_Teles-0070F3?style=for-the-badge&logo=googlechrome&logoColor=white)](https://emertels.github.io)
[![Discord](https://img.shields.io/badge/Discord-Emertels%20Server-5865F2?style=for-the-badge&logo=discord&logoColor=white)](https://emertels.github.io/discord)
[![X / Twitter](https://img.shields.io/badge/X_Twitter-@emertels-000000?style=for-the-badge&logo=x&logoColor=white)](https://x.com/emertels)
[![YouTube](https://img.shields.io/badge/YouTube-Emerson_Teles-FF0000?style=for-the-badge&logo=youtube&logoColor=white)](https://www.youtube.com/@emersonteles2379)
[![Telegram](https://img.shields.io/badge/Telegram-Aplicativos%20Mods-2CA5E0?style=for-the-badge&logo=telegram&logoColor=white)](https://t.me/apksmodsandroid)
[![Ko-fi](https://img.shields.io/badge/Ko--fi-Support%20Project-FF5E5B?style=for-the-badge&logo=kofi&logoColor=white)](https://ko-fi.com/emertels)

</div>

---

## 📜 Original credits and license

**MetricsMonitor** was originally created under the name **`TrafficMonitor`** by **`zhongyang219`** ([zhongyang219/TrafficMonitor](https://github.com/zhongyang219/TrafficMonitor)) and distributed under the **[Anti 996 License](./LICENSE)**.

In compliance with the original license, this repository provides an **independent continuation** built upon the original `TrafficMonitor` **`V1.86`** release — now renamed to **MetricsMonitor** (reflecting monitoring beyond network traffic, including CPU, GPU, memory, disk, percentages, clocks, and temperatures) and launched with hundreds of improvements (exclusively dark mode, Direct2D transparency, separation lines and blue titles, overlap fixes, live auto-save without restart, complete Historical Traffic Statistics, Windows Defender false-positive removal, 21 audited languages, and GitHub Releases-only updates).

*(Warning: third-party domains are unrelated to this repository. Download exclusively from the official [Emertels/MetricsMonitor Releases](https://github.com/Emertels/MetricsMonitor/releases/latest).)*
