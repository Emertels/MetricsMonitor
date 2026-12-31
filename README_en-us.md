**[Português (Brasil)](./README.md) | English**

[![Release](https://img.shields.io/github/v/release/Emertels/MetricsMonitor?style=flat-square&label=Release)](https://github.com/Emertels/MetricsMonitor/releases/latest)
[![Release CI](https://img.shields.io/github/actions/workflow/status/Emertels/MetricsMonitor/main.yml?branch=master&label=Release%20CI&logo=github&style=flat-square)](https://github.com/Emertels/MetricsMonitor/actions)
[![Platform](https://img.shields.io/badge/platform-Windows%20x64-0078D4?style=flat-square)](https://github.com/Emertels/MetricsMonitor/releases/latest)
[![Languages](https://img.shields.io/badge/languages-21-60CDFF?style=flat-square)](#-21-supported-languages)
[![License](https://img.shields.io/badge/license-Anti%20996-blue?style=flat-square)](./LICENSE)

# MetricsMonitor V1.1.0

Portable Windows network and hardware monitor (**complete standard x64 edition**, no installer) featuring a customizable floating window, embedded taskbar display, skins, traffic history, plugin support, and **complete dark mode**.

> **Current release: `V1.1.0`** — independent edition based on the original `V1.86` codebase with hundreds of improvements across security, dark UI, cross-dialog parity, single-file `.zip` backups, integrated GitHub updates, and 21 complete languages.
>
> **Why standard complete `x64` only (no Lite)?** Unlike the original project (which shipped **6 separate packages** — `x64`, `x64_Lite`, `x86`, `x86_Lite`, `arm64ec`, and `arm64ec_Lite`), this edition prioritizes a **single complete `x64` build**. The program itself is already ultra-lightweight and tiny, making a **Lite** edition completely unnecessary; focusing strictly on standard `x64` also makes maintenance sustainable and delivers better stability and faster updates.

---

## Screenshots

*Click any screenshot to view it at full resolution.*

<table>
  <tr>
    <td align="center" width="50%">
      <a href="./docs/screenshots/options-general.png">
        <img src="./docs/screenshots/options-general.png" alt="MetricsMonitor — General Settings tab" width="100%" />
      </a>
      <br /><strong>General Settings</strong>
      <br /><sub>Languages, GitHub updates, Task Scheduler auto-start, alerts, and hardware monitoring.</sub>
    </td>
    <td align="center" width="50%">
      <a href="./docs/screenshots/options-taskbar.png">
        <img src="./docs/screenshots/options-taskbar.png" alt="MetricsMonitor — Taskbar Metrics tab" width="100%" />
      </a>
      <br /><strong>Taskbar Metrics</strong>
      <br /><sub>Font, colors, Metric Options, light/dark auto-adapt, spacing, and resource usage graph.</sub>
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <a href="./docs/screenshots/options-main-window.png">
        <img src="./docs/screenshots/options-main-window.png" alt="MetricsMonitor — Desktop Widget tab" width="100%" />
      </a>
      <br /><strong>Desktop Widget</strong>
      <br /><sub>Font, per-skin colors, Metric Options, skins, opacity, default corner, and margin.</sub>
    </td>
    <td align="center" width="50%">
      <a href="./docs/screenshots/options-about.png">
        <img src="./docs/screenshots/options-about.png" alt="MetricsMonitor — About tab" width="100%" />
      </a>
      <br /><strong>About</strong>
      <br /><sub>Unified dark banner, curator credit, bundled libraries, 30 quick tips, and official links.</sub>
    </td>
  </tr>
</table>

<table>
  <tr>
    <td align="center" width="50%">
      <a href="./docs/screenshots/widget-tooltip-showcase.jpg">
        <img src="./docs/screenshots/widget-tooltip-showcase.jpg" alt="MetricsMonitor — Skin 00 widget and real-time taskbar metrics" width="100%" />
      </a>
      <br /><strong>Floating widget and taskbar metrics</strong>
      <br /><sub>Skin 00 (Default) in the bottom-right corner with real-time taskbar metrics.</sub>
    </td>
    <td align="center" width="50%">
      <a href="./docs/screenshots/tooltip-hover-showcase.jpg">
        <img src="./docs/screenshots/tooltip-hover-showcase.jpg" alt="MetricsMonitor — Dark hover tooltip over the widget or taskbar metrics" width="100%" />
      </a>
      <br /><strong>Dark hover tooltip (widget &amp; taskbar)</strong>
      <br /><sub>Full live summary on mouse hover with <code>#60CDFF</code> blue dot indicators.</sub>
    </td>
  </tr>
</table>

---

## 🛡️ Clean Windows Defender scan (no false positive)

In the **original complete `V1.86` build**, Windows Defender frequently flagged the executable as a virus/threat because it bundled `LibreHardwareMonitorLib.dll` `0.9.4.0` with legacy `WinRing0` and `InpOut` drivers (`CVE-2020-14979`).

In **`V1.1.0`**, the library remains on **`LibreHardwareMonitorLib.dll` `0.9.6.0`** (9 runtime DLLs), **completely removing embedded `.sys`, `WinRing0`, and `InpOut` drivers**. The release passes Microsoft Defender cleanly:

- **Network, CPU, RAM, GPU, and storage** monitoring work without legacy drivers.
- For kernel-level sensors (CPU/motherboard temperature via MSR/SuperIO), you can optionally install the signed **PawnIO** driver separately.

---

## ✨ Key improvements over base `V1.86`

| Area | Original base (`V1.86`) | This edition (`V1.1.0`) |
| --- | --- | --- |
| **Security / Antivirus** | `LibreHardwareMonitorLib.dll` `0.9.4.0` embedding `WinRing0`/`InpOut` (`CVE-2020-14979`), flagged by Windows Defender | **`LibreHardwareMonitorLib.dll` `0.9.6.0`** + optional signed PawnIO support; zero embedded legacy drivers and clean Defender scan |
| **Target edition** | 6 separate packages (`x64`, `x64_Lite`, `x86`, `x86_Lite`, `arm64ec`, `arm64ec_Lite`) | **Single package: portable complete `x64` edition** (focused on maintaining one standard architecture with higher stability and quality instead of splitting effort across `x86`, `arm64ec`, and Lite variants) |
| **Complete dark mode** | Light-mode menus, settings dialogs, popups, tooltips, and icon | **Unified dark UI**: dark title bars (`DWMWA_USE_IMMERSIVE_DARK_MODE`), native dark menus (`ForceDark`), **unlocked owner-centered** dark `MessageBox`/`AfxMessageBox`/`SHMessageBoxCheck` popups (every window stays movable), dark in-app and tray tooltips (`#464646`, **`3.5 s` auto-dismiss** on widget and taskbar), dark **Displayed Metrics** and **Select Connections** checklists (`CDarkCheckListBox` with **double-click anywhere on row**), native dark font picker (`CDarkFontDlg`), dark numeric spinners, thin blue scrollbars, modeless dark **License** window, and `v1.1.0` **About** tab with **30 tips and suggestions** |
| **Visuals, dividers & blue titles** | Misaligned white groupbox borders and blurry disabled text | **Subtle horizontal/vertical separation lines (`#464646`)** between sections, **accent blue section titles (`#60CDFF`)** for clear hierarchy, and **GDI+ Fluent vector checkboxes/radios** with crisp single-pass `ClearType` text |
| **Overlap fixes** | Overlapping controls when resizing or switching languages | **Fully responsive layout** (`AFX_DIALOG_LAYOUT` `59/59` + `PostResizeLayout()` after resize with column barriers and `PushRowBelow()` vertical clearance), snug per-language comboboxes/buttons (including full **`Português (Portugal)`**), zero tab/control overlap, and flicker-free live switches |
| **Metrics, colors & parity** | Fixed order, double-click colors, blocking modal dialogs, no cross-highlight | **Unified `Metric Options` panel** (**1 direct click** from both Taskbar and Widget right-click menus, zero scrollbars): combines **Fluent checkboxes + `#60CDFF` active dots**, **reordering** (Taskbar), **inline double-click text editing** (`F2`), **`Abbreviate`** (enabled by default), independent **`Bold`**, **separate label and value colors** across both Taskbar and all **16 Widget skins**, **modeless dark color studio (`DarkColorDlg`)** (live hover preview, instant click-to-apply without `OK`, eyedropper, and 3-blink neighbor pulse), **automatic horizontal auto-widening** per language, a dark card with **4 blue tips**, and **live 21-language metric label re-translation** (preserving custom names) |
| **Auto-save & `.zip` backup** | `OK`, `Cancel`, and `Apply` buttons; no full scheduled backup | **Automatic real-time save & apply** (200 ms in **Options**; instant on secondary dialogs and live-synced with context menus) and full **Backup...** manager using **single-file `.zip` archives** (`backup_DD-MM-YYYY_HH.MM.SS.zip`, legacy `.env` compatible) bundling settings, `global_cfg.ini`, `history_traffic.dat`, `plugins\`, and `skins\`: **Select Manual Backup...**, multi-select (`Ctrl+Click`, `Shift+Click`, `Ctrl+A`, `Delete`), **right-click context menu**, **auto folder watcher + `F5`**, modular **Scope** column width, unlocked owner-centered restore confirmation on both button and double-click, and faithful language restoration |
| **21 independent languages** | 18 files with missing keys, abbreviations, third-party credits, and Chinese defaults | **21 complete languages** (`437/437` exact key parity, including **Portuguese (Portugal)**, **Dutch**, and **Ukrainian**), native names, Title Case labels, independent **Widget** vs **Taskbar** abbreviation, **30 tips and suggestions** in `LocalizedExtras.h`, hardened OS auto-detection, live switching without restart, and `en-US` fallback |
| **Atomic config & backup** | Risk of truncated or reset `config.ini` and traffic history | Binary reads with UTF-8 BOM stripping and `\r\n` normalization; **atomic writes** (`.tmp` + `flush()` + `MoveFileExW` `MOVEFILE_WRITE_THROUGH`) for `config.ini` and `history_traffic.dat`, guarded `.bak` backups, and **automatic startup recovery** |
| **Independent updater** | Gitee, legacy links, and string-based version comparison | **GitHub Releases API only (`Emertels/MetricsMonitor`)**, **native dark in-app updater (`UpdateDlg.h`)** with real-time blue progress bar, race-free startup auto-check, **Close automatically** and **Open automatically after updating** checkboxes, `#464646` notes frame, automatic extraction/replacement in place, and **Force update** option |
| **Stability & logging** | Null-value reads, divide-by-zero, repeated error dialogs, limited diagnostics | Safe `Nullable<float>` checks (`HasValue`/`IsNaN`/`IsInfinity`), cleared clock/temperature buffers, divide-by-zero guard in `GetCPUFreq`, `GetCpuUsage`/`GetGpuUsage` fixes, deduplicated hardware error popups, classical-taskbar gap guard preventing brief mid-taskbar jumps on startup, **real-time flushed UTF-8 `error.log`**, and **3,408 English-standardized comments** across 166 C/C++ files |
| **Cleanup & independence** | External emails, Gitee links, external downloads, and Chinese docs | Independent UI, PE metadata, update channel, and documentation; **reorganized tabs** (**General Settings** → **Taskbar Metrics** → **Desktop Widget** → **About** with zero scrollbar), **native dark font picker (`CDarkFontDlg`)** (default `10`, limits `5–50` Widget / `5–15` Taskbar), **6 paired metric dialogs** (with 3-pulse `#60CDFF` sibling flash), symmetrical context menus (**`Metric Options`** → **`Other Functions`** → **`General Options...`**), **modular metric and icon reflow** across all 16 skins (`Skin 00`/`01` at **`236 px`** full / **`206 px`** compact), **default `1.5 cm` corner margin** (**`0.5–2.5 cm`** gradual scale, EDID physical cm math), widget open + **6 default taskbar metrics**, and external links kept only for `LibreHardwareMonitor` and `TinyXML2` |

---

## 🌍 21 supported languages

All **21 languages** maintain **437/437 exact key parity**, display their **native names in the selector**, were independently reviewed and refined (zero third-party ties or translator credits inside the UI), switch **live without restarting**, and **auto-detect your Windows UI language** on first launch (`en-US` base fallback):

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
- Customizable floating window with skins (`.ini` / `.xml`, transparent PNG support).
- Embedded taskbar display with usage/speed graphs, Windows 11 alignment options, and secondary monitor support.
- **Single-click** (`IDC_HAND`) per-item color customization with all-white defaults and dedicated **Restore default** buttons on both **Main Window Color Settings** (enabled via **Options → Desktop Widget → Specify color for each item**) and **Taskbar Window Color Settings** (with a 3-pulse `#60CDFF` row flash synced from **Displayed Metrics** and **Metric Texts**).
- Full **Backup...** manager under **Options → General Settings → Other Options** (single-file `backup_DD-MM-YYYY_HH.MM.SS.zip` archives in `config-backup\`, legacy `.env` compatible, **Select Manual Backup...**, `Ctrl+Click`/`Ctrl+A`/`Delete` multi-select, right-click menu, automatic folder watcher + `F5`, scheduler, granular scopes per window, `global_cfg.ini`, `history_traffic.dat`, plugin configs, and skins).
- Customizable skins (`.ini`/`.xml` and transparent PNG) with **Show Compact / Full Text** toggling (automatic label vs. icon-only detection and optional `compact_width`, `compact_x`, `supports_compact_text`, and `baked_memory_rect_l` attributes).
- Historical traffic statistics (list, chart, and calendar views).
- Plugin support (`plugins\*.dll`).
- Portable mode enabled by default (`global_cfg.ini` with `portable_mode = true`), with safe factory reset under **Options → General Settings → Other Options** (automatic backup inside `config-backup\` without overwriting `config.ini`).

---

## 🚀 Quick start

1. Download `MetricsMonitor-V1.1.0-x64-Portable.zip` from [Releases](https://github.com/Emertels/MetricsMonitor/releases/latest).
2. Extract to any writable folder and run `MetricsMonitor.exe`.
3. Your Windows display language is detected automatically on first launch and can be changed live under **Options → General Settings → Language** without restarting.
4. Right-click the floating window or tray icon to open **Options**, **Show Taskbar Window**, **Change Skin**, or **Historical Traffic Statistics**.

> **Hardware monitoring notice:** temperature monitoring (**CPU, GPU, Disk, and Motherboard**) is **enabled by default** using the bundled `LibreHardwareMonitor 0.9.6.0` library (Defender-clean, no legacy drivers; toggle it anytime under **Options → General Settings → Hardware Monitoring**).

---

## 📦 Portable package layout (`MetricsMonitor-V1.1.0-x64-Portable.zip`)

```text
MetricsMonitor/
├── MetricsMonitor.exe
├── OpenHardwareMonitorApi.dll
├── LibreHardwareMonitorLib.dll (+ 8 runtime DLLs)
├── global_cfg.ini              # portable_mode = true
├── language/                   # 21 languages (.ini, 437 keys each)
└── skins/                      # 16 English-named bundled skins (Skin 00 (Default)..Skin 15)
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

In compliance with the original license, this repository provides an **independent continuation** built upon the original `TrafficMonitor` **`V1.86`** release — now renamed to **MetricsMonitor** (reflecting monitoring beyond network traffic, including CPU, GPU, memory, disk, percentages, clocks, and temperatures) and launched as **`V1.0.0`** with hundreds of improvements (complete dark mode, separation lines and blue titles, overlap fixes, live auto-save without restart, Windows Defender false-positive removal, 21 audited languages, and GitHub Releases-only updates).

*(Warning: third-party domains are unrelated to this repository. Download exclusively from the official [Emertels/MetricsMonitor Releases](https://github.com/Emertels/MetricsMonitor/releases/latest).)*
