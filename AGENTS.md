# AGENTS.md — Referência Técnica / Technical Reference (MetricsMonitor V1.1.0)

**Português (Brasil)** abaixo • **[English section below](#-english-technical-reference)**

---

# Referência Técnica (Português — Brasil)

Guia técnico completo para agentes de IA e mantenedores trabalharem com segurança neste repositório (**versão completa x64 portátil**, idioma principal **pt-BR**, inglês complementar, `en-US` como fallback em tempo de execução, **baseado na `V1.86` original** e atualizado em **`V1.1.0`**).

## 1. Arquitetura e escopo

- **Solução ativa:** `MetricsMonitor.sln` (projetos `MetricsMonitor`, `OpenHardwareMonitorApi` e `PluginDemo`). A variante Lite (`MetricsMonitor_Lite.sln`) foi removida.
- **Stack:** C++17 / Win32 / MFC / Direct2D (`D2D1`) / GDI+ (`v143`, Unicode) + wrapper/bridge gerenciado C++/CLI (`OpenHardwareMonitorApi.dll`) sobre `LibreHardwareMonitorLib.dll` `0.9.6.0` (`.NET Framework 4.7.2`).
- **Versão:** definida em `MetricsMonitor/stdafx.h` (`#define VERSION L"1.1.0"`), exibida como **`v1.1.0 • x64 Portable`** no banner (`DarkModeHelper.h`) e nos `TXT_ABOUT_VERSION` dos `language/*.ini` (`MetricsMonitor • v1.1.0 (x64)`), espelhada em `MetricsMonitor/MetricsMonitor.rc`, `README.md`, `README_en-us.md`, `CHANGELOG.md` e `CHANGELOG_en-us.md`.
- **Identidade limpa (`V1.1.0`):** código, classes (`CMetricsMonitorApp`, `CMetricsMonitorDlg`, `IMetricsMonitor`), `.sln`/`.vcxproj`/`.rc`/`.rc2`/`.ico`, chaves `.ini` (`IDS_METRICSMONITOR*`, `TXT_METRICSMONITOR_*`), pasta interna `MetricsMonitor/` e raiz `C:\Projetos\MetricsMonitor\` totalmente padronizados (**`872`** alterações: `859` substituições em `116` arquivos + `10` arquivos + `2` pastas + `1` limpeza CJK em `Test.cpp`).
- **Canal oficial e atualizador:** exclusivamente `https://github.com/Emertels/MetricsMonitor` (`UpdateDlg.h` nativo escuro com progresso azul em tempo real, fechamento assistido e opção **Forçar atualização**). Sem Gitee, sem e-mails externos e sem créditos de tradutores dentro da UI (`TRANSLATOR = ""`); créditos originais (`zhongyang219`, licença Anti 996) preservados em `LICENSE` e no rodapé dos READMEs.
- **Idioma de código:** comentários C/C++ padronizados em **inglês** (`3.408` comentários traduzidos). Mantenha novos comentários sempre em inglês.
- **Sem emojis:** mantenha `CHANGELOG.md`, `CHANGELOG_en-us.md` e notas de release limpos, sem emojis.

```text
MetricsMonitor.sln
├── MetricsMonitor/              # Aplicação Win32/MFC principal (x64 Release)
│   ├── DarkModeHelper.h         # Tema escuro nativo, divisórias #464646, títulos #60CDFF, banner Sobre v1.1.0, barras de rolagem finas azuis (ignoradas quando `LVS_NOSCROLL`), tooltips anti-pisca com auto-fechamento 3,5 s (`AutoPopTipState`), `ShowMessageBox()` desbloqueado e centralizado via `GA_ROOT` (com guarda `Enter` em checkbox/rádio), `DarkToggleButtonSubclassProc` (`Enter` universal), `DrawActiveDot()` (`#60CDFF`), `MeasureListViewTightHeight()`, `ApplyBlueTipLabel()`, `OpenLicenseWindow()`, ícones vetoriais (kind 0..12) e `ApplyPairedMetricsWindowSizeAndCenter()`
│   ├── UnifiedMetricsDlg.h      # Painel unificado não-modal sem barra de rolagem (`Opções de Métricas "Barra de Tarefas"` / `"Área de Trabalho"`): checkboxes + bolinha `#60CDFF`, ordem (Taskbar), edição inline (`F2`/duplo clique), `Abreviar` (padrão `true`), `Negrito` (`font_style`), cores separadas de rótulo/valor (`text_colors` + `text_value_colors`), autoexpansão horizontal (`MeasureRequiredClientWidth`) e cartão com **4 dicas azuis** nos 21 idiomas
│   ├── DarkColorDlg.h           # Estúdio de cores escuro nativo não-modal (`Padrão` 127 hexágonos + cinzas, `Personalizado` HSL/RGB/HEX, conta-gotas, hover ao vivo sem gravar, clique aplica direto sem `OK`, 3 piscadas na cor vizinha, autoexpansão horizontal e dica azul nos 21 idiomas)
│   ├── SkinScheduleSettingDlg.h # Janela escura não-modal de troca de skin por horário (`Skin 1`/`Skin 2` + faixas 24 h interligadas `De:` → `até:`, chaves `skin_schedule_*_skin`, 21 idiomas)
│   ├── DarkFontDlg.h            # Seletor de fonte escuro nativo (busca ao vivo, `RefreshAllIfOpen()`, autoexpansão por idioma, limites 5–50 Widget / 5–15 Barra de Tarefas, prévia)
│   ├── UpdateDlg.h              # Atualizador nativo escuro (download direto GitHub, barra azul em tempo real, extração, Forçar atualização)
│   ├── WidgetDisplayItemsDlg.h  # Janela não-modal Métricas Exibidas "Área de Trabalho" (paridade com Taskbar, duplo clique em qualquer parte da linha alterna checkbox, clique simples no texto pisca irmãs)
│   ├── BackupManager.h          # Backups em arquivo único `.zip` (`backup_DD-MM-YYYY_HH.MM.SS.zip` via `tar.exe` + fallback PowerShell, compatível com `.env` legado), `SectionScope()` completo (`plugin_display_str_*`), `global_cfg.ini`, `history_traffic.dat`, `plugins\`, `skins\`, preservação fiel do idioma e bounds `V1.1.0`
│   ├── BackupDlg.h/.cpp         # Diálogo não-modal em memória (`DLGTEMPLATE`): multisseleção (`Ctrl+Click`, `Shift+Click`, `Ctrl+A`, `Delete`), menu de contexto (clique direito), **Selecionar Backup Manual...**, confirmação escura centralizada no botão e duplo clique (`NM_DBLCLK`), largura modular de Escopo, watcher automático (`FindFirstChangeNotificationW` + `F5`, hold de status por 5 s)
│   ├── TaskbarItemOrderHelper.* # Ordem canônica `{ 0,1,12,10,2,4,3,9,5,6,8,7,11 }` e 6 itens padrão (`bitmask 119`)
│   ├── ColorSettingListCtrl.*   # Clique único (`NM_CLICK`), cursor `IDC_HAND` em células de cor e flash `SetFlashRow()` (`#60CDFF`, 3 pulsos)
│   ├── MainWndColorDlg.*        # Configurações de Cor "Área de Trabalho" (compacta, 9 linhas, ordem canônica, Restaurar padrão branco, flash bidirecional)
│   ├── TaskbarColorDlg.*        # Configurações de Cor "Barra de Tarefas" (13 linhas, Restaurar padrão branco, flash bidirecional)
│   ├── SetItemOrderDlg.*        # `CDarkCheckListBox` (usado por Métricas Exibidas "Barra de Tarefas" e Selecionar Conexões): duplo clique em qualquer parte da linha alterna checkbox; clique simples no texto só seleciona/pisca
│   ├── DisplayTextSettingDlg.*  # Textos das Métricas (ambos escopos, edição inline, caixa Abreviar independente entre Widget e Barra de Tarefas)
│   ├── IconSelectDlg.h/.cpp     # Autoajuste modular da janela para os 21 idiomas (`EnsureMinimumSizeForLanguage`)
│   ├── ClassicalTaskbarDlg.*    # Ancoragem à direita sem salto inicial na barra clássica
│   ├── SkinFile.h/.cpp          # `swap_up_down` completo (rótulo+valor+cor), reflow modular de métricas e ícones ao ocultar itens (`plan.tempChanged` protege ícones de temperatura)
│   ├── OptionsDlg.h/.cpp        # 4 abas: Configurações Gerais, Métricas Barra de Tarefas, Widget Área de Trabalho, Sobre (sem rolagem, 30 dicas e sugestões, links assíncronos sem travamento)
│   ├── LocalizedExtras.h        # UTF-8 BOM: 30 dicas e sugestões, Backup..., Opções Gerais..., margens 0,5–2,5 cm (padrão 1,5 cm), todos os 21 idiomas
│   ├── language/*.ini           # 21 idiomas (`437/437` chaves em paridade exata, nomes nativos, zero créditos)
│   └── skins/                   # 16 skins inglesas (`Skin 00 (Default)` e `Skin 01 (Blue)` em `236 px` completo / `206 px` abreviado)
├── OpenHardwareMonitorApi/      # Bridge C++/CLI + LHM `0.9.6.0` + target `CopyLhmDependencies` (9 DLLs)
├── include/                     # `PluginInterface.h` (API pública de plugins)
├── PluginDemo/                  # Exemplo de plugin (`PluginDemo.rc` em CP936/GBK)
├── CHANGELOG.md                 # Changelog `V1.1.0` em Português (Brasil), sem emojis
├── CHANGELOG_en-us.md           # Changelog `V1.1.0` em Inglês, sem emojis
└── .github/workflows/main.yml   # CI Release x64 (`windows-2022`) + pacote portátil + varredura Microsoft Defender
```

## 2. Compilação e segurança (`LibreHardwareMonitor` + Defender)

Pré-requisitos: Visual Studio 2022 / Build Tools (`v143` + ATL/MFC + C++/CLI), Windows 11 SDK (`10.0.22621.0`) e `.NET Framework 4.7.2 Developer Pack`.

```powershell
& "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\MSBuild\Current\Bin\MSBuild.exe" `
  "MetricsMonitor.sln" -t:MetricsMonitor -p:Configuration=Release -p:Platform=x64 `
  -p:PlatformToolset=v143 -p:WindowsTargetPlatformVersion=10.0.22621.0 -m -v:minimal

& "C:\Program Files\Windows Defender\MpCmdRun.exe" -Scan -ScanType 3 -File "Bin\x64\Release\MetricsMonitor.exe"
```

- **Sem falso positivo no Windows Defender:** `LibreHardwareMonitorLib.dll` `0.9.6.0` (zero drivers `.sys`, `WinRing0` ou `InpOut` embutidos). Sensores kernel (MSR/SuperIO) dependem do driver assinado opcional PawnIO.

## 3. Paleta, padrões canônicos e invariantes de codificação

- **Paleta (`DarkModeHelper.h`):** fundo `#202020`, controles `#2D2D2D`, cabeçalhos/rodapé `#282828`, bordas/divisórias/tooltips `#464646`, destaque/títulos/flash/scrollbars `#60CDFF`, texto primário `#F0F0F0`, desabilitado `#919191`.
- **Padrões na primeira abertura e após reset de fábrica:**
  - Widget aberto (`m_hide_main_window = false`), Barra de Tarefas visível (`m_show_task_bar_wnd = true`), `m_show_more_info = true`, `m_widget_hidden_items = 0`, `m_widget_default_corner = 0` (inferior direito), **`m_widget_corner_margin_mm = 15` (`1,5 cm`, escala gradual `0,5–2,5 cm` via EDID físico)**.
  - Fontes padrão tamanho **`10`**; abreviação ativada por padrão (`true`) tanto no Widget quanto na Barra de Tarefas (chaves independentes: `[general] abbreviate_metric_names` e `[task_bar] abbreviate_taskbar_texts`); negrito salvo em `font_style`; `skin_schedule_*` validado e mutuamente exclusivo com `skin_auto_adapt` na carga e restauração de backup.
  - Ordem da Barra de Tarefas: `kDefaultBuiltinOrder[] = { 0,1,12,10,2,4,3,9,5,6,8,7,11 }`, **6 itens padrão** (`TDI_UP | TDI_DOWN | TDI_CPU | TDI_GPU_USAGE | TDI_CPU_TEMP | TDI_GPU_TEMP`, bitmask `119`), `hardware_monitor_item = 15`, cores brancas `RGB(255,255,255)`, `backup_auto_enable = true` (`7d / 12:00 / 10 backups`).
- **Menus de contexto simétricos:** ambos exibem submenu **`Opções de Métricas`** → **`Outras Funções`** → **`Opções Gerais...`** (Widget sem *Trocar Ícone*; Barra de Tarefas com *Histórico*, *Plugins* e *Trocar Ícone*). Ícones monocromáticos: `kind == 4` (Opacidade), `kind == 7` (Textos), `kind == 8` (Backup), `kind == 12` (Outras Funções).
- **Codificação invariante:**

| Arquivo(s) | Codificação / Quebra de linha | Regra invariante |
| --- | --- | --- |
| `MetricsMonitor/MetricsMonitor.rc` | **UTF-16LE BOM + CRLF** | Nunca salvar como UTF-8. Validar `AFX_DIALOG_LAYOUT` após editar. |
| `MetricsMonitor/HistoryTrafficFile.cpp`, `PluginDemo/PluginDemo.rc` | **GBK (`CP936`)** | Nunca salvar `PluginDemo.rc` como UTF-8 (`#pragma code_page(936)`). |
| `MetricsMonitor/language/*.ini` | Preservar BOM exato + CRLF | Manter **437/437 chaves**, zero duplicatas, `""` (nunca `\"`), `TRANSLATOR = ""`, `•` em `TXT_ABOUT_VERSION`. |
| `MetricsMonitor/LocalizedExtras.h` | UTF-8 BOM | Traduzir sempre todos os **21 idiomas**. |
| `*.md` | UTF-8 | Sem Gitee, sem emojis em `CHANGELOG*.md`/release notes, preservando `LICENSE` Anti 996 e atribuição a `zhongyang219`. |

## 4. Invariantes Win32 / MFC (não reintroduzir)

1. **`ShowMessageBox()` nunca deve travar a janela dona:** não usar `EnableWindow(hParent, FALSE)`; usar `GetAncestor(hParent, GA_ROOT)` para centralização, restringir `Esc`/`Enter`/`Ctrl+C` ao foco da caixa de aviso, tratar `WM_DESTROY`/`WM_QUIT` e deduplicar por janela dona.
2. **`AutoPopTipState` (`3500 ms`):** `tooltips_class32` reaparece via `SetWindowPos(SWP_SHOWWINDOW)`; manter captura de `WM_WINDOWPOSCHANGING` + timer `0x77D1` + leave watcher `0x77D2`.
3. **Reflow de ícones (`SkinFile.cpp`):** sempre proteger extração/apagamento dos 4 ícones de temperatura com `plan.tempChanged` (ocultar `Upload`/`Download`/CPU/GPU/RAM não pode apagar ícones de temperatura).
4. **Duplo clique em checklists:** em `CDarkCheckListBox` e `WidgetDisplayItemsDlg`, clique simples no texto apenas seleciona/pisca janelas irmãs; duplo clique em qualquer parte da linha (texto ou caixinha) alterna a seleção.
5. **Sincronização ao vivo:** qualquer mudança via menu de contexto ou bandeja chama `SyncOpenOptionsDialogLive()` e `SyncWidgetExtrasLive()`.
6. **Watcher de backups:** `FindFirstChangeNotificationW` + timer `500 ms` em `BackupDlg` (encerrado em `OnDestroy()`), `F5` força refresh imediato, e `m_status_hold_until` (`5 s`) impede sobrescrever mensagens recentes.
7. **Sem `WM_SETREDRAW(FALSE/TRUE)` nem `UpdateWindow()` em subclasses filhas**, sem `WS_CLIPCHILDREN | WS_CLIPSIBLINGS` em `CTabCtrlEx`/`CTabDlg` durante troca de idioma, e `AFX_DIALOG_LAYOUT` `59 == 59` preservado em `IDD_GENERAL_SETTINGS_DIALOG`.
8. **Arquivos fora do Git:** nunca rastrear `Logo\`, `config.ini`, `config-backup\`, `history_traffic.dat`, `global_cfg.ini`, `error.log`, `.bak`, `.orig`, `.pdb`, `.vcxproj.user` ou `.dmp`.

## 5. Checklist de release

1. Sincronizar `VERSION` em `stdafx.h`, `MetricsMonitor.rc`, `README*.md`, `CHANGELOG*.md`, `AGENTS.md` e `TXT_ABOUT_VERSION` nos 21 `.ini`.
2. Auditar os **21** `MetricsMonitor/language/*.ini` (`437/437` chaves, `0` faltando, `0` erros de sintaxe, `0` marcas residuais, BOMs preservados).
3. Compilar `Release|x64` (`MSBUILD_EXIT=0`), validar `Skin 00`..`Skin 15`, zero `.sys` embutidos e escanear `MetricsMonitor.exe` (build + destino) e o `.zip` com `MpCmdRun.exe -Scan -ScanType 3`.
4. Empacotar no ZIP público (`MetricsMonitor-V<versão>-x64-Portable.zip`): `MetricsMonitor.exe`, 10 DLLs runtime, `language\` (21 `.ini`), `skins\` (16 skins), `Logo\` e `LICENSE` (sem `config.ini`, `history_traffic.dat`, `global_cfg.ini` ou `config-backup\`).
5. Confirmar zero emojis em `CHANGELOG*.md`/release notes, publicar commit/tag `V<versão>` e release via `gh release create`, com notas bilíngues completas.

---

# English Technical Reference

Concise technical reference for AI agents and maintainers working safely in this repository (**portable complete x64 edition**, **pt-BR** primary docs, **English** complementary docs, `en-US` runtime fallback, **based on original `V1.86`**, current release **`V1.1.0`**).

## 1. Architecture & Scope

- **Active solution:** `MetricsMonitor.sln` (`MetricsMonitor`, `OpenHardwareMonitorApi`, and `PluginDemo`). Lite edition (`MetricsMonitor_Lite.sln`) has been removed.
- **Stack:** C++17 / Win32 / MFC / Direct2D (`D2D1`) / GDI+ (`v143`, Unicode) + managed C++/CLI bridge (`OpenHardwareMonitorApi.dll`) wrapping `LibreHardwareMonitorLib.dll` `0.9.6.0` (`.NET Framework 4.7.2`).
- **Version source of truth:** `MetricsMonitor/stdafx.h` (`#define VERSION L"1.1.0"`), rendered as **`v1.1.0 • x64 Portable`** in the About banner (`DarkModeHelper.h`) and `TXT_ABOUT_VERSION` lines (`MetricsMonitor • v1.1.0 (x64)`), mirrored across `MetricsMonitor.rc`, `README*.md`, `CHANGELOG*.md`, and `AGENTS.md`.
- **Official channel & updater:** exclusively `https://github.com/Emertels/MetricsMonitor` (`UpdateDlg.h` native dark updater with real-time blue progress bar, assisted close, and **Force update** option). Zero Gitee, external emails, or UI translator credits (`TRANSLATOR = ""`); original `zhongyang219` Anti 996 credit kept in `LICENSE` and README footers.
- **Clean codebase identity (`V1.1.0`):** classes (`CMetricsMonitorApp`, `CMetricsMonitorDlg`, `IMetricsMonitor`), `.sln`/`.vcxproj`/`.rc`/`.rc2`/`.ico`, `.ini` keys (`IDS_METRICSMONITOR*`, `TXT_METRICSMONITOR_*`), inner folder `MetricsMonitor/`, and root folder `C:\Projetos\MetricsMonitor\` fully standardized (**`872`** total changes: `859` replacements across `116` files + `10` renamed files + `2` renamed folders + `1` CJK cleanup in `Test.cpp`).
- **Source comment language:** C/C++ comments standardized in **English** (`3,408` translated comments). Write all new comments in English.
- **No emojis:** keep `CHANGELOG.md`, `CHANGELOG_en-us.md`, and release notes emoji-free.

## 2. Key Modules & Build

- **Key modules:** `DarkModeHelper.h` (native dark theme, thin blue scrollbars, `AutoPopTipState` `3.5 s` tooltip auto-dismiss, unlocked `GA_ROOT`-centered `ShowMessageBox()` with `Enter` checkbox/radio guard, `DarkToggleButtonSubclassProc` universal `Enter` toggling, `DrawActiveDot()` `#60CDFF` indicator, `OpenLicenseWindow()`, icons `kind 0..12`), `UnifiedMetricsDlg.h` (unified non-scrolling modeless `Metric Options` with checkboxes + `#60CDFF` dot, Taskbar ordering, inline editing, default-on `Abbreviate`, `Bold` (`font_style`), independent label/value colors, auto-widening via `MeasureRequiredClientWidth()`, and **4 blue tips** across 21 languages), `DarkColorDlg.h` (resizable modeless dark color studio: 127-hex honeycomb, HSL/RGB/HEX, live hover preview, instant click-to-apply, 3-blink neighbor pulse, auto-widening, and bottom blue tip across 21 languages), `DarkFontDlg.h` (native dark font picker `5–50`/`5–15` with `RefreshAllIfOpen()` and auto-widening), `UpdateDlg.h` (in-app GitHub updater), `WidgetDisplayItemsDlg.h` (Desktop Displayed Metrics, double-click row toggle), `BackupManager.h` (single-file `.zip` backups via `tar.exe` + PowerShell fallback, legacy `.env` compatibility, complete `SectionScope()` incl. `plugin_display_str_*`, `global_cfg.ini`, `history_traffic.dat`, `plugins\`, `skins\`, `skin_schedule_*` bounds & exclusivity, faithful language restore), `BackupDlg.h/.cpp` (multi-select, right-click menu, **Select Manual Backup...**, `NM_DBLCLK` + button confirmation, auto-watcher + `F5`, `5 s` status hold), `SetItemOrderDlg.*` (`CDarkCheckListBox` shared with `SelectConnectionsDlg`, double-click row toggle), `DisplayTextSettingDlg.*` (independent Widget/Taskbar **Abbreviate**), `MainWndColorDlg.*` / `TaskbarColorDlg.*` (paired sizing, 3-pulse `#60CDFF` sibling flash, auto-enable per-item colors), `IconSelectDlg.*` (modular 21-language auto-sizing), `ClassicalTaskbarDlg.*` (right-edge anchor), `SkinFile.*` (`swap_up_down`, modular reflow with `plan.tempChanged`), and `LocalizedExtras.h` (UTF-8 BOM, 30 tips & suggestions, native 21-language full/short metric labels + live `IsKnownDefaultOrShortLabel()` reconciliation, 21 languages).
- **Build & Defender scan:**
  ```powershell
  & "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\MSBuild\Current\Bin\MSBuild.exe" `
    "MetricsMonitor.sln" -t:MetricsMonitor -p:Configuration=Release -p:Platform=x64 `
    -p:PlatformToolset=v143 -p:WindowsTargetPlatformVersion=10.0.22621.0 -m -v:minimal

  & "C:\Program Files\Windows Defender\MpCmdRun.exe" -Scan -ScanType 3 -File "Bin\x64\Release\MetricsMonitor.exe"
  ```

## 3. Defaults, Encoding & Core Invariants

- **First-launch & factory-reset defaults:** Widget open (`m_hide_main_window = false`), Taskbar visible (`m_show_task_bar_wnd = true`), `m_show_more_info = true`, `m_widget_hidden_items = 0`, `m_widget_default_corner = 0` (bottom-right), **`m_widget_corner_margin_mm = 15` (`1.5 cm`, gradual `0.5–2.5 cm` EDID scale)**, font size **`10`**, abbreviations enabled (`true`, `[general] abbreviate_metric_names` and `[task_bar] abbreviate_taskbar_texts`), bold persisted in `font_style`, `skin_schedule_*` validated and mutually exclusive with `skin_auto_adapt`, Taskbar canonical order `{ 0,1,12,10,2,4,3,9,5,6,8,7,11 }`, **6 default checked items** (`bitmask 119`), `hardware_monitor_item = 15`, all-white colors `RGB(255,255,255)`, `backup_auto_enable = true` (`7d / 12:00 / 10 backups`).
- **Symmetrical context menus:** **`Metric Options`** → **`Other Functions`** → **`General Options...`** (Widget omits *Change Icon*; Taskbar includes *Traffic History*, *Plugins*, and *Change Icon*). Icons: `kind == 4` (Opacity), `kind == 7` (Texts), `kind == 8` (Backup), `kind == 12` (Other Functions).
- **Encoding rules:** `MetricsMonitor.rc` = **UTF-16LE BOM + CRLF**; `HistoryTrafficFile.cpp` and `PluginDemo/PluginDemo.rc` = **GBK (`CP936`)** (never UTF-8); `language/*.ini` = exact per-file BOM + CRLF, **437/437 keys**, zero duplicates, `""` escaping, `TRANSLATOR = ""`, `•` in `TXT_ABOUT_VERSION`; `LocalizedExtras.h` = UTF-8 BOM (21 languages).
- **Win32/MFC invariants:** keep `ShowMessageBox()` unlocked (never call `EnableWindow(hParent, FALSE)`) with `GA_ROOT` centering, scoped `Esc`/`Enter`/`Ctrl+C`, `WM_DESTROY`/`WM_QUIT` safety, and per-owner dedupe; keep `AutoPopTipState` (`WM_WINDOWPOSCHANGING` + `0x77D1`/`0x77D2`); guard temp icon reflow with `plan.tempChanged`; single-click text selects/flashes while double-click anywhere on row toggles checkboxes; call `SyncOpenOptionsDialogLive()` / `SyncWidgetExtrasLive()` on menu changes; keep `BackupDlg` watcher (`FindFirstChangeNotificationW`, `500 ms`, `OnDestroy()`) + `F5` + `5 s` status hold; preserve `AFX_DIALOG_LAYOUT` `59 == 59` in `IDD_GENERAL_SETTINGS_DIALOG`; never call `WM_SETREDRAW(FALSE/TRUE)` or `UpdateWindow()` in child subclasses.
- **Tracked-file exclusions:** never commit `Logo\`, `config.ini`, `config-backup\`, `history_traffic.dat`, `global_cfg.ini`, `error.log`, `.bak`, `.orig`, `.pdb`, `.vcxproj.user`, or `.dmp`.

## 4. Release Packaging Checklist

1. Sync `VERSION` (`stdafx.h`, `MetricsMonitor.rc`, `README*.md`, `CHANGELOG*.md`, `AGENTS.md`) and `TXT_ABOUT_VERSION` across all 21 `.ini` files.
2. Audit all **21** `MetricsMonitor/language/*.ini` files (`437/437` keys, `0` missing, `0` syntax errors, `0` legacy brand leaks, exact BOMs preserved).
3. Build `Release|x64`, validate all 16 skins, confirm zero embedded `.sys` files, and scan `MetricsMonitor.exe` (build + install) and the `.zip` with `MpCmdRun.exe -Scan -ScanType 3`.
4. Package **only** `MetricsMonitor.exe`, 10 runtime DLLs, `language\` (21 `.ini`), `skins\` (16 skins), `Logo\`, and `LICENSE` (never include user configs or backups).
5. Ensure zero emojis in `CHANGELOG*.md` / release notes, push commit + tag `V<version>`, and create the GitHub Release via `gh release create` with full bilingual release notes.
