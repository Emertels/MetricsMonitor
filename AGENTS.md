# AGENTS.md — Referência Técnica / Technical Reference (MetricsMonitor V1.1.0)

**Português (Brasil)** abaixo • **[English section below](#-english-technical-reference)**

---

# Referência Técnica (Português — Brasil)

Guia técnico completo para agentes de IA e mantenedores trabalharem com segurança neste repositório (**versão completa x64 portátil**, idioma principal **pt-BR**, inglês complementar, `en-US` como fallback em tempo de execução, **baseado na `V1.86` original** e atualizado em **`V1.1.0`**).

## 1. Arquitetura e escopo

- **Solução ativa:** `MetricsMonitor.sln` (projetos `MetricsMonitor`, `OpenHardwareMonitorApi` e `PluginDemo`). A variante Lite (`MetricsMonitor_Lite.sln`) foi removida.
- **Stack:** C++17 / Win32 / MFC / Direct2D (`D2D1`) / GDI+ (`v143`, Unicode) + wrapper/bridge gerenciado C++/CLI (`OpenHardwareMonitorApi.dll`) sobre `LibreHardwareMonitorLib.dll` `0.9.6.0` (`.NET Framework 4.7.2`).
- **Versão:** definida em `MetricsMonitor/stdafx.h` (`#define VERSION L"1.1.0"`), exibida como **`v1.1.0 • x64 Portable`** no banner (`DarkModeHelper.h`) e nos `TXT_ABOUT_VERSION` dos `language/*.ini` (`MetricsMonitor • v1.1.0 (x64)`), espelhada em `MetricsMonitor/MetricsMonitor.rc`, `README.md`, `README_en-us.md`, `Help.md`, `Help_en-us.md`, `TutorialDeSkins.md`, `CHANGELOG.md` e `CHANGELOG_en-us.md`. **Manter `1.1.0` até solicitação explícita de nova versão (próxima prevista: `1.2.0`).**
- **Tema exclusivamente escuro:** sem modo claro na barra de tarefas e sem adaptação automática claro/escuro do ícone da bandeja.
- **Identidade limpa (`V1.1.0`):** código, classes (`CMetricsMonitorApp`, `CMetricsMonitorDlg`, `IMetricsMonitor`), `.sln`/`.vcxproj`/`.rc`/`.rc2`/`.ico`, chaves `.ini` (`IDS_METRICSMONITOR*`, `TXT_METRICSMONITOR_*`), pasta interna `MetricsMonitor/` e raiz `C:\Projetos\MetricsMonitor\` totalmente padronizados.
- **Canal oficial e atualizador:** exclusivamente `https://github.com/Emertels/MetricsMonitor` (`UpdateDlg.h` + `UpdateHelper.cpp`). Sem Gitee, sem e-mails externos e sem créditos de tradutores dentro da UI (`TRANSLATOR = ""`); créditos originais (`zhongyang219`, licença Anti 996) preservados em `LICENSE` e no rodapé dos READMEs.
- **Idioma de código:** comentários C/C++ padronizados em **inglês** (`3.408` comentários traduzidos). Mantenha novos comentários sempre em inglês.
- **Sem emojis:** mantenha `CHANGELOG.md`, `CHANGELOG_en-us.md` e notas de release limpos, sem emojis.

```text
MetricsMonitor.sln
├── MetricsMonitor/                # Aplicação Win32/MFC principal (x64 Release)
│   ├── DarkModeHelper.h           # Tema exclusivamente escuro, divisórias #464646, títulos #60CDFF, banner Sobre v1.1.0, `ThinScroll` azul (com `SetCustomBgColor()` e `rcV.left = rcList.right - border - vW - 1` cobrindo costura de 1 px), `AutoPopTipState` (3,5 s), `ShowMessageBox()` desbloqueado via `GA_ROOT`, `DarkToggleButtonSubclassProc` (`Enter` universal), `DrawActiveDot()`, `OpenLicenseWindow()`, ícones vetoriais (kind 0..12)
│   ├── UnifiedMetricsDlg.h        # Painel unificado não-modal sem rolagem (`Opções de Métricas`): checkboxes + bolinha `#60CDFF`, ordem (Taskbar, `Alt + Seta` via `WM_SYSKEYDOWN`), edição inline (`F2`/duplo clique), `Abreviar` (`true`), `Negrito` (`font_style`), cores separadas rótulo/valor, `Escolher Fonte...` ao lado de `Restaurar Estado Anterior`, autoexpansão horizontal e 4 dicas azuis (21 idiomas)
│   ├── DarkColorDlg.h             # Estúdio de cores escuro não-modal (127 hexágonos, HSL/RGB/HEX, conta-gotas, hover ao vivo, clique aplica direto sem `OK`, 3 piscadas na cor vizinha, dica azul)
│   ├── DarkFontDlg.h              # Seletor de fonte escuro nativo (busca ao vivo, `RefreshAllIfOpen()`, limites 5–50 Widget / 5–15 Barra de Tarefas, prévia)
│   ├── SkinScheduleSettingDlg.h   # Troca de skin por horário (`Skin 1`/`Skin 2` + faixas 24 h interligadas, chaves `skin_schedule_*_skin`, 21 idiomas)
│   ├── UpdateDlg.h                # Atualizador escuro: `ThinScroll` azul com `SetCustomBgColor(RGB(24,24,24))` nas notas (`EM_LINESCROLL`), botão primário quadrado, `OpenOrFocus()` com relayout + `SyncNotesScroll()`, progresso azul, **Forçar atualização**
│   ├── UpdateHelper.cpp           # `HttpGetRawUtf8()` envia `Cache-Control: no-cache\r\nPragma: no-cache\r\n`; `CheckViaGitHubReleasesApi()` anexa `?_=<GetTickCount64()>` contornando cache 60 s da CDN do GitHub
│   ├── IconSelectDlg.h/.cpp       # Diálogo compacto (~30% menor, `148×90` DLU), sem auto-adaptação claro/escuro (`m_notify_icon_auto_adapt = false` forçado), checkbox `TXT_SHOW_NOTIFY_ICON_CHECK` (marcado = visível, 21 idiomas, live sync via `SetNotifyIconVisibleLive()`), prévias `400×80` visíveis e ocultas (`notify_preview*.bmp`)
│   ├── HistoryTrafficListDlg.*    # Toolbar responsiva em 1 ou 2 linhas (`LayoutToolbar()`), `Sort by` + botão `↓ Recente / ↑ Antiga` à extrema direita após `Escala do gráfico:`, `Mais antigas primeiro`, `hidden_columns` bitmask (`0x1F`), 3 dicas azuis
│   ├── HistoryTrafficListCtrl.*   # Ordenação por `Data`/`Upload`/`Download`/`Tráfego Total`, chevron, `Colunas`, menu de linha (Detalhes/Copiar/Excluir/`Enter`/`Ctrl+C`/`Delete`), bloqueio de arraste em colunas ocultas (`HDN_BEGINTRACKW`/`A`, `HDN_DIVIDERDBLCLICKW`/`A`)
│   ├── HistoryTrafficDlg.*        # Rodapé **`Colunas ▸`** (`\u25B8`) abrindo menu à direita expandindo para cima (`TPM_LEFTALIGN | TPM_BOTTOMALIGN`)
│   ├── HistoryTrafficCalendarDlg.*# Painel **`Resumo do Mês`** (barra Upload/Download `%`, Dias ativos, Média diária, Dia de pico, Menor dia, Mês anterior `▲/▼`), **`Legenda:`** com contagem real de dias, barra de dica azul, `ON_WM_SIZE()` responsivo
│   ├── TabDlg.h/.cpp              # `SyncThinScrollBar()` verifica `(GetStyle() & WS_VISIBLE) != 0` garantindo visibilidade imediata do `ThinScroll` em **Métricas Barra de Tarefas**
│   ├── TaskBarSettingsDlg.*       # Margem `(7, 7)` DLU via `MapDialogRect` (paridade exata com abas `0` e `2`), ritmo vertical compactado (`grpTopPad S(18)`, `grpBotPad S(8)`, `grpGap S(6)`, `rowGap S(5)`), colapso da linha `IDC_EXE_PATH_*` quando `double_click_action != SEPCIFIC_APP`
│   ├── GeneralSettingsDlg.*       # `IsUacEnabled()` força `Agendador de Tarefas` e desabilita `Registro`; tooltips nas 4 opções de `Inicialização Automática` via `GetAutoRunTips()` + `ChildWindowFromPointEx(..., CWP_SKIPINVISIBLE)` em `PreTranslateMessage()` (inclusive desabilitadas); `Outras Opções` em 2 linhas (`Backup`/`Restaurar` + `Detalhes da Conexão`/`Histórico`/`Trocar Ícone`/`Gerenciar Plugins`)
│   ├── BackupManager.h            # Backups `.zip` únicos (`backup_DD-MM-YYYY_HH.MM.SS.zip` via `tar.exe` + fallback PowerShell, legado `.env`), `KeyScope()` por chave (incl. `abbreviate_metric_names`→Widget, `show_task_bar_wnd`→Taskbar, `show_notify_icon`/`notify_icon_selected`/`plugin_disabled`→General), flush de `CSkinManager::Save()`, merge por chave na restauração, `global_cfg.ini`, `history_traffic.dat`, `plugins\`, `skins\`
│   ├── BackupDlg.h/.cpp           # Diálogo não-modal em memória: multisseleção, menu direito, **Selecionar Backup Manual...**, confirmação escura, watcher (`FindFirstChangeNotificationW` + `F5`, hold 5 s)
│   ├── TaskbarItemOrderHelper.*   # Ordem canônica `{ 0,1,12,10,2,4,3,9,5,6,8,7,11 }` e **5 itens padrão** (`TDI_UP | TDI_DOWN | TDI_CPU | TDI_MEMORY | TDI_GPU_USAGE`, bitmask `31`)
│   ├── MetricsMonitorDlg.*        # `OnOptions2()` chama `_OnOptions(0, pParent)` abrindo diretamente `Configurações Gerais`; tooltip `TTDT_INITIAL=1000`, `TTDT_RESHOW=1000`, `AutoPopTipState` `3500 ms`
│   ├── TaskBarDlg.*               # Alinhamento matemático de colunas, Direct2D automático para `back_opacity < 100` ou transparente (qualquer cor mantendo cor da letra), atraso `1000 ms` + supressão no clique direito, clique direito preciso
│   ├── LocalizedExtras.h          # **UTF-8 BOM**: 30 dicas e sugestões, `Overlay Opacity` / `Opacidade das Sobreposições`, `GetHistoryColumnTexts()` (`Colunas ▸`), `GetHistoryCalendarStatsTexts()`, `GetAutoRunTips()`, **`Widget`/`Widgets`** capitalizados nos 21 idiomas
│   ├── language/*.ini             # 21 idiomas (**`435/435`** chaves com escopo de seção; `432` nomes únicos), nomes nativos, `Widget`/`Widgets` e substantivos principais capitalizados, zero créditos
│   └── skins/                     # 16 skins inglesas (`52` arquivos; `Skin 00 (Default)` e `Skin 01 (Blue)` em `236 px` completo / `206 px` abreviado)
├── OpenHardwareMonitorApi/        # Bridge C++/CLI + LHM `0.9.6.0` + target `CopyLhmDependencies` (9 DLLs)
├── include/                       # `PluginInterface.h` (API pública de plugins)
├── PluginDemo/                    # Exemplo de plugin (`PluginDemo.rc` em CP936/GBK)
├── CHANGELOG.md                   # Changelog `V1.1.0` em Português (Brasil), sem emojis
├── CHANGELOG_en-us.md             # Changelog `V1.1.0` em Inglês, sem emojis
└── .github/workflows/main.yml     # CI Release x64 (`windows-2022`) + pacote portátil + varredura Microsoft Defender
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
- **Padrões na primeira abertura e após reset de fábrica (`V1.1.0`):**
  - Widget aberto (`m_hide_main_window = false`), Barra de Tarefas visível (`m_show_task_bar_wnd = true`), `m_show_more_info = true`, `m_widget_hidden_items = GetDefaultWidgetHiddenItems()` (bitmask **`0`**: **todas as `9/9` métricas e 4 ícones de temperatura visíveis por padrão**), `m_widget_default_corner = 0` (inferior direito), **`m_widget_corner_margin_mm = 15` (`1,5 cm`, escala `0,5–2,5 cm` via EDID físico)**.
  - Fontes padrão tamanho **`10`** (Widget e Barra de Tarefas); abreviação ativada por padrão (`true`: `[general] abbreviate_metric_names` e `[task_bar] abbreviate_taskbar_texts`); `m_widget_tooltip_opacity = 90`, `m_taskbar_data.tooltip_opacity = 90` (`10–100%`, sem passo `95%`), `m_taskbar_data.back_opacity = 100` (`0–100%`).
  - Ordem da Barra de Tarefas: `kDefaultBuiltinOrder[] = { 0,1,12,10,2,4,3,9,5,6,8,7,11 }`, **5 itens padrão** (`TDI_UP | TDI_DOWN | TDI_CPU | TDI_MEMORY | TDI_GPU_USAGE`, bitmask **`31`**), `hardware_monitor_item = 15` (`HI_CPU | HI_GPU | HI_HDD | HI_MBD`), cores brancas `RGB(255,255,255)`, `backup_auto_enable = true` (`7d / 12:00 / 10 backups`), `m_history_oldest_first = false`, `m_history_hidden_cols = 0` (`[histroy_traffic] hidden_columns`).
- **Menus de contexto distintos (sem submenu `Outras Funções`):** **Widget** (opções visuais do Widget + `Opções de Métricas`, `Trocar Skin`, `Gerenciar Plugins`, `Opções Gerais`), **Barra de Tarefas** (`Detalhes da Conexão` não-negrito, `Histórico de Tráfego`, `Opções de Métricas`, `Trocar Ícone`, `Gerenciar Plugins`, `Opções Gerais` via `OnOptions2()` aba `0`), e **Ícone da Bandeja** (`OnNotifyIcon` `WM_RBUTTONUP`: hub rápido com `Selecionar Conexões`, `Detalhes`, `Histórico`, `Gerenciador de Tarefas`, toggles + `Opções de Métricas` de ambos os escopos, `Trocar Skin`, `Trocar Ícone`, `Gerenciar Plugins`, `Backup...`, `Opções Gerais`, `Ajuda`, `Sair`).
- **Unidades do Histórico (`Common.cpp`):** `CCommon::KBytesToString` usa base binária **`1024`** (`TiB` exibido como `TB`).
- **Codificação invariante:**

| Arquivo(s) | Codificação / Quebra de linha | Regra invariante |
| --- | --- | --- |
| `MetricsMonitor/MetricsMonitor.rc` | **UTF-16LE BOM + CRLF** (`FF FE 2F`) | Nunca salvar como UTF-8. Validar `AFX_DIALOG_LAYOUT` após editar. |
| `MetricsMonitor/HistoryTrafficFile.cpp`, `PluginDemo/PluginDemo.rc` | **GBK (`CP936`)** | Nunca salvar `PluginDemo.rc` como UTF-8 (`#pragma code_page(936)`). |
| `MetricsMonitor/language/*.ini` | Preservar BOM exato + CRLF (`Russian.ini` **NO-BOM** `5B 67 65`) | Manter **`435/435` chaves com escopo de seção** (`432` nomes únicos; `TXT_RESTORE_DEFAULT`, `TXT_CHECK_UPDATE` e `TXT_DISPLAY_SETTINGS` existem em 2 seções), `""` (nunca `\"`), `TRANSLATOR = ""`, `•` em `TXT_ABOUT_VERSION`, **`Widget`/`Widgets`** capitalizados. |
| `MetricsMonitor/LocalizedExtras.h` | **UTF-8 BOM** (`EF BB BF`) | Traduzir sempre todos os **21 idiomas**. |
| `*.md` | UTF-8 NO-BOM + CRLF | Sem Gitee, sem emojis em `CHANGELOG*.md`/release notes, preservando `LICENSE` Anti 996 e atribuição a `zhongyang219`. |

## 4. Invariantes Win32 / MFC e regras operacionais (não violar)

1. **`V1.0.0` é intocável:** nunca excluir, editar ou mover a tag `V1.0.0` (`bd6ffec71b580a8f51010db4b798fcda65c1fced`).
2. **Nunca encerrar `MetricsMonitor.exe` à força** em execução (sem `Stop-Process -Force` / `taskkill /F`).
3. **Release notes do GitHub (`V1.1.0`):** **somente Português (Brasil)** — sem `## English`, zero emojis, UTF-8 sem BOM, `< 125.000` caracteres.
4. **Pacote `.zip` puro:** exatamente `TOTAL=85` (`EXE=1`, `DLL=10`, `INI=21`, `LIC=1`, `SKINS=52`, `BAD=0`). Nunca incluir `config.ini`, `config-backup\`, `history_traffic.dat`, `global_cfg.ini`, `error.log`, `Logo\` ou arquivos temporários.
5. **`ShowMessageBox()` nunca deve travar a janela dona:** não usar `EnableWindow(hParent, FALSE)`; usar `GetAncestor(hParent, GA_ROOT)` para centralização, restringir `Esc`/`Enter`/`Ctrl+C` ao foco da caixa de aviso, tratar `WM_DESTROY`/`WM_QUIT` e deduplicar por janela dona.
6. **Tooltips / Sobreposições:** `TTDT_INITIAL = 1000`, `TTDT_RESHOW = 1000`, `AutoPopTipState` (`3500 ms`, `WM_WINDOWPOSCHANGING` + timer `0x77D1` + leave watcher `0x77D2`), bloqueio imediato no clique direito dentro de `1 s`; em `GeneralSettingsDlg::PreTranslateMessage()`, usar `ChildWindowFromPointEx(..., CWP_SKIPINVISIBLE)` para exibir tooltips mesmo em controles desabilitados (`Registro`).
7. **`ThinScroll` em ListViews e `UpdateDlg`:** manter `rcV.left = rcList.right - border - vW - 1` cobrindo a costura de `1 px`; em `TabDlg::SyncThinScrollBar()`, checar estilo local `(GetStyle() & WS_VISIBLE) != 0`; em `UpdateDlg.h`, manter `SetCustomBgColor(RGB(24,24,24))` e botão primário quadrado.
8. **Reflow de ícones (`SkinFile.cpp`):** proteger extração/apagamento dos 4 ícones de temperatura com `plan.tempChanged`.
9. **Checklists, `Enter` e `Alt + Seta`:** clique simples no texto apenas seleciona/pisca; duplo clique em qualquer parte da linha ou `Enter` alterna seleção; `Alt + Seta` tratado via `WM_SYSKEYDOWN`.
10. **Sincronização ao vivo e watcher:** mudanças de menu chamam `SyncOpenOptionsDialogLive()` e `SyncWidgetExtrasLive()`; `BackupDlg` mantém watcher (`FindFirstChangeNotificationW`, `500 ms`, encerrado em `OnDestroy()`) + `F5` + hold de `5 s`.
11. **Sem `WM_SETREDRAW(FALSE/TRUE)` nem `UpdateWindow()` em subclasses filhas**, e preservar `AFX_DIALOG_LAYOUT` (`59 == 59` em `IDD_GENERAL_SETTINGS_DIALOG`; `IDD_ICON_SELECT_DIALOG` sem a linha do checkbox removido).
12. **Arquivos fora do Git:** nunca rastrear `Logo\`, `config.ini`, `config-backup\`, `history_traffic.dat`, `global_cfg.ini`, `error.log`, `.bak`, `.orig`, `.pdb`, `.vcxproj.user` ou `.dmp`.

## 5. Checklist de release

1. Sincronizar `VERSION` em `stdafx.h`, `MetricsMonitor.rc`, `README*.md`, `Help*.md`, `TutorialDeSkins.md`, `CHANGELOG*.md`, `AGENTS.md` e `TXT_ABOUT_VERSION` nos 21 `.ini`.
2. Auditar os **21** `MetricsMonitor/language/*.ini` (**`435/435`** chaves com escopo de seção, `0` faltando, `0` erros de sintaxe, `0` marcas residuais, BOMs exatos preservados, **`Widget`/`Widgets`** capitalizados).
3. Compilar `Release|x64` (`MSBUILD_EXIT=0`), validar `Skin 00`..`Skin 15`, zero `.sys` embutidos e escanear `MetricsMonitor.exe` (build + destino `D:\_Meus\MetricsMonitor\`) e o `.zip` com `MpCmdRun.exe -Scan -ScanType 3`.
4. Empacotar no ZIP público puro (`MetricsMonitor-V<versão>-x64-Portable.zip`): `TOTAL=85` (`EXE=1`, `DLL=10`, `INI=21`, `LIC=1`, `SKINS=52`).
5. Confirmar zero emojis em `CHANGELOG*.md`/release notes, notas **somente em Português (BR)** (`< 125.000` chars), manter `V1.0.0` intocada, publicar commit/tag `V<versão>` e release via `gh release create`.

---

# English Technical Reference

Concise technical reference for AI agents and maintainers working safely in this repository (**portable complete x64 edition**, **pt-BR** primary docs, **English** complementary docs, `en-US` runtime fallback, **based on original `V1.86`**, current release **`V1.1.0`**).

## 1. Architecture & Scope

- **Active solution:** `MetricsMonitor.sln` (`MetricsMonitor`, `OpenHardwareMonitorApi`, and `PluginDemo`). Lite edition (`MetricsMonitor_Lite.sln`) has been removed.
- **Stack:** C++17 / Win32 / MFC / Direct2D (`D2D1`) / GDI+ (`v143`, Unicode) + managed C++/CLI bridge (`OpenHardwareMonitorApi.dll`) wrapping `LibreHardwareMonitorLib.dll` `0.9.6.0` (`.NET Framework 4.7.2`).
- **Version source of truth:** `MetricsMonitor/stdafx.h` (`#define VERSION L"1.1.0"`), rendered as **`v1.1.0 • x64 Portable`** in the About banner (`DarkModeHelper.h`) and `TXT_ABOUT_VERSION` lines (`MetricsMonitor • v1.1.0 (x64)`), mirrored across `MetricsMonitor.rc`, `README*.md`, `Help*.md`, `TutorialDeSkins.md`, `CHANGELOG*.md`, and `AGENTS.md`. **Stay on `1.1.0` until explicitly bumped (next planned: `1.2.0`).**
- **Exclusively dark UI:** no light mode on the taskbar and no automatic light/dark tray icon adaptation.
- **Official channel & updater:** exclusively `https://github.com/Emertels/MetricsMonitor` (`UpdateDlg.h` + `UpdateHelper.cpp`). Zero Gitee, external emails, or UI translator credits (`TRANSLATOR = ""`); original `zhongyang219` Anti 996 credit kept in `LICENSE` and README footers.
- **Source comment language:** C/C++ comments standardized in **English** (`3,408` translated comments). Write all new comments in English.
- **No emojis:** keep `CHANGELOG.md`, `CHANGELOG_en-us.md`, and release notes emoji-free.

## 2. Key Modules & Build

- **Key modules:** `DarkModeHelper.h` (dark-only UI, `ThinScroll` with `SetCustomBgColor()` and `rcV.left = rcList.right - border - vW - 1` covering the 1 px ListView seam, `AutoPopTipState` `3.5 s`, unlocked `GA_ROOT`-centered `ShowMessageBox()`, `DarkToggleButtonSubclassProc` universal `Enter`), `UnifiedMetricsDlg.h` (`Metric Options`, `Alt + Arrow` via `WM_SYSKEYDOWN`, `Choose Font...` beside `Restore Previous State`, 4 blue tips), `DarkColorDlg.h`, `DarkFontDlg.h`, `UpdateDlg.h` (slim blue `ThinScroll` on `RGB(24,24,24)` notes, square primary button, `OpenOrFocus()` relayout + `SyncNotesScroll()`), `UpdateHelper.cpp` (`Cache-Control: no-cache\r\nPragma: no-cache\r\n` + `?_=<GetTickCount64()>`), `IconSelectDlg.*` (~30% narrower `148×90` DLU, no auto-adapt, `400×80` 7-icon Windows 11 dark/light previews aligned at `(46, 12)`), `HistoryTrafficListDlg.*` (1/2-row wrapping toolbar, `↓ Newest / ↑ Oldest` far right after `Figure view scale:`, `hidden_columns` bitmask `0x1F`, 3 blue tips), `HistoryTrafficDlg.*` (`Columns ▸` menu opening right & upward via `TPM_LEFTALIGN | TPM_BOTTOMALIGN`), `HistoryTrafficCalendarDlg.*` (`Month Summary` card, `Legend:` live day counts, bottom blue tip bar, `OnSize`), `TabDlg.*` (`SyncThinScrollBar` checks local `WS_VISIBLE`), `TaskBarSettingsDlg.*` (tighter vertical rhythm, collapsed hidden `IDC_EXE_PATH_*`), `GeneralSettingsDlg.*` (`IsUacEnabled()`, `GetAutoRunTips()` + `ChildWindowFromPointEx` disabled-control tooltips, 2-row `Other Options`), `BackupManager.h` / `BackupDlg.*`, `TaskbarItemOrderHelper.*`, `MetricsMonitorDlg.*` (`OnOptions2()` → `_OnOptions(0, pParent)`), `TaskBarDlg.*` (Direct2D auto-enable for `back_opacity < 100` or transparent, mathematical column alignment, `1000 ms` delay + right-click suppression), `LocalizedExtras.h` (UTF-8 BOM, 21 locales, `Widget`/`Widgets` capitalized).
- **Build & Defender scan:**
  ```powershell
  & "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\MSBuild\Current\Bin\MSBuild.exe" `
    "MetricsMonitor.sln" -t:MetricsMonitor -p:Configuration=Release -p:Platform=x64 `
    -p:PlatformToolset=v143 -p:WindowsTargetPlatformVersion=10.0.22621.0 -m -v:minimal

  & "C:\Program Files\Windows Defender\MpCmdRun.exe" -Scan -ScanType 3 -File "Bin\x64\Release\MetricsMonitor.exe"
  ```

## 3. Defaults, Encoding & Core Invariants

- **First-launch & factory-reset defaults (`V1.1.0`):** Widget open (`m_hide_main_window = false`), Taskbar visible (`m_show_task_bar_wnd = true`), `m_show_more_info = true`, `m_widget_hidden_items = GetDefaultWidgetHiddenItems()` (bitmask **`0`**: **all `9/9` metrics and 4 temperature icons visible by default**), `m_widget_default_corner = 0` (bottom-right), **`m_widget_corner_margin_mm = 15` (`1.5 cm`, `0.5–2.5 cm` EDID scale)**, font size **`10`**, abbreviations on (`true`), `tooltip_opacity = 90` (`10–100%`, no `95%` step), `back_opacity = 100` (`0–100%`), Taskbar canonical order `{ 0,1,12,10,2,4,3,9,5,6,8,7,11 }`, **5 default checked items** (`TDI_UP | TDI_DOWN | TDI_CPU | TDI_MEMORY | TDI_GPU_USAGE`, bitmask **`31`**), `hardware_monitor_item = 15`, all-white colors `RGB(255,255,255)`, `backup_auto_enable = true` (`7d / 12:00 / 10 backups`), `m_history_oldest_first = false`, `m_history_hidden_cols = 0`.
- **Clean top-level context menus (no `Other Functions` submenu):** Widget (`Metric Options`, `Change Skin`, `Plugin Management`, `General Options`); Taskbar (non-bold `Connection Details`, `Historical Traffic Statistics`, `Metric Options`, `Change Icon`, `Plugin Management`, `General Options` opening tab `0`).
- **Traffic History unit math:** `CCommon::KBytesToString` uses binary base **`1024`** (`TiB` displayed as `TB`).
- **Encoding rules:** `MetricsMonitor.rc` = **UTF-16LE BOM + CRLF** (`FF FE 2F`); `HistoryTrafficFile.cpp` and `PluginDemo/PluginDemo.rc` = **GBK (`CP936`)**; `language/*.ini` = exact per-file BOM + CRLF (`Russian.ini` **NO-BOM** `5B 67 65`), **`435/435` section-scoped keys** (`432` unique bare keys), `""` escaping, `TRANSLATOR = ""`, `•` in `TXT_ABOUT_VERSION`, capitalized **`Widget`/`Widgets`**; `LocalizedExtras.h` = **UTF-8 BOM** (`EF BB BF`); `*.md` = UTF-8 NO-BOM + CRLF.
- **Operational & Win32/MFC invariants:** **never** delete, modify, or re-tag `V1.0.0` (`bd6ffec71b580a8f51010db4b798fcda65c1fced`); **never** force-kill a running `MetricsMonitor.exe`; GitHub release notes must be **Portuguese (BR) only** (zero emojis, `< 125,000` chars); pure ZIP only (`TOTAL=85`: `EXE=1`, `DLL=10`, `INI=21`, `LIC=1`, `SKINS=52`, `BAD=0`); keep `ShowMessageBox()` unlocked, `1000 ms` hover delay + `AutoPopTipState` `3500 ms` + right-click suppression, `ChildWindowFromPointEx` disabled-control tooltips, `ThinScroll` 1 px seam cover + local `WS_VISIBLE` check, `plan.tempChanged` guard, `WM_SYSKEYDOWN` `Alt + Arrow`, live menu sync, `BackupDlg` watcher + `5 s` hold, and `AFX_DIALOG_LAYOUT` integrity. Never commit `Logo\`, `config.ini`, `config-backup\`, `history_traffic.dat`, `global_cfg.ini`, `error.log`, `.bak`, `.orig`, `.pdb`, `.vcxproj.user`, or `.dmp`.

## 4. Release Packaging Checklist

1. Sync `VERSION` (`stdafx.h`, `MetricsMonitor.rc`, `README*.md`, `Help*.md`, `TutorialDeSkins.md`, `CHANGELOG*.md`, `AGENTS.md`) and `TXT_ABOUT_VERSION` across all 21 `.ini` files.
2. Audit all **21** `MetricsMonitor/language/*.ini` files (**`435/435`** section-scoped keys, `0` missing, `0` syntax errors, exact BOMs preserved, `Widget`/`Widgets` capitalized).
3. Build `Release|x64`, validate all 16 skins, confirm zero embedded `.sys` files, and scan `MetricsMonitor.exe` (build + `D:\_Meus\MetricsMonitor\`) and the `.zip` with `MpCmdRun.exe -Scan -ScanType 3`.
4. Package **pure ZIP only** (`MetricsMonitor-V<version>-x64-Portable.zip`: `TOTAL=85`, `EXE=1`, `DLL=10`, `INI=21`, `LIC=1`, `SKINS=52`).
5. Ensure zero emojis in `CHANGELOG*.md` / release notes, Portuguese-only release notes (`< 125,000` chars), keep `V1.0.0` untouched, push commit + tag `V<version>`, and update/create the GitHub Release via `gh release create`.
