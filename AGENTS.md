# AGENTS.md — Referência Técnica / Technical Reference (MetricsMonitor V1.0.0)

**Português (Brasil)** abaixo • **[English section below](#-english-technical-reference)**

---

# Referência Técnica (Português — Brasil)

Guia técnico completo para agentes de IA e mantenedores trabalharem com segurança neste repositório (**versão completa x64 portátil**, idioma principal **pt-BR**, inglês complementar, `en-US` como fallback em tempo de execução, **baseado na `V1.86` original** e reformulado como **`V1.0.0`**).

## 1. Arquitetura e escopo

- **Solução ativa:** `TrafficMonitor.sln` (projetos `MetricsMonitor`, `OpenHardwareMonitorApi` e `PluginDemo`). A variante Lite (`TrafficMonitor_Lite.sln`) foi removida.
- **Stack:** C++17 / Win32 / MFC / Direct2D (`D2D1`) / GDI+ (`v143`, Unicode) + wrapper/bridge gerenciado C++/CLI (`OpenHardwareMonitorApi.dll`) sobre `LibreHardwareMonitorLib.dll` `0.9.6.0` (`.NET Framework 4.7.2`).
- **Versão:** definida em `TrafficMonitor/stdafx.h` (`#define VERSION L"1.0.0"`), exibida como **`v1.0.0`** no banner (`DarkModeHelper.h`: `L"v" VERSION L"  \u2022  x64 Portable"`) e nos `TXT_ABOUT_VERSION` aplicáveis em `language/*.ini`, e espelhada em `TrafficMonitor/TrafficMonitor.rc`, `README.md`, `README_en-us.md`, `CHANGELOG.md` e `CHANGELOG_en-us.md`.
- **Canal oficial e atualizador:** exclusivamente `https://github.com/Emertels/MetricsMonitor`. Sem Gitee, sem e-mails externos e sem créditos de tradutores dentro da UI (`TRANSLATOR = ""`); créditos originais (`zhongyang219`, licença Anti 996) preservados apenas no rodapé dos READMEs e em `LICENSE`.
- **Idioma de código:** **3.408 comentários** em chinês em **166 arquivos C/C++** (além de filtros `.vcxproj.filters`, comentários `.rc`/`.rc2` e `.bat`) foram padronizados para **inglês**. Mantenha novos comentários sempre em inglês.
- **Sem emojis:** mantenha `CHANGELOG.md`, `CHANGELOG_en-us.md` e notas de release limpos, sem emojis.

```text
TrafficMonitor.sln
├── TrafficMonitor/            # Aplicação Win32/MFC principal (x64 Release)
│   ├── DarkModeHelper.h       # Tema escuro nativo, divisórias #464646, títulos #60CDFF, banner Sobre v1.0.0, tooltips anti-pisca/double-buffered (`MeasureBulletTooltip`), ícones vetoriais (kind 0..11, incluindo eye-off) e ApplyPairedMetricsWindowSizeAndCenter()
│   ├── BackupManager.h        # Backup/restauração abrangente em .env (config-backup\backup.env + cópias datadas, global_cfg.ini, history_traffic.dat, plugins\*.{ini,cfg,xml,json}, skins_*\), tamanho total real, ordenação, limpeza de [skin_*] e retorno ao idioma do Windows (language = ||)
│   ├── BackupDlg.h/.cpp       # Diálogo não-modal em memória (DLGTEMPLATE) para Backup... (4 escopos localizados, padrão 7d/12:00/10 backups, seletor Mais recentes/Mais antigos primeiro, restauração seletiva ao vivo)
│   ├── TaskbarItemOrderHelper.* # Ordem padrão canônica kDefaultBuiltinOrder[] = { 0,1,12,10,2,4,3,9,5,6,8,7,11 } e 6 itens padrão (bitmask 119)
│   ├── ColorSettingListCtrl.* # Clique único (NM_CLICK), cursor IDC_HAND somente em células de cor e destaque piscante SetFlashRow() (#60CDFF, 3 pulsos)
│   ├── MainWndColorDlg.*      # Cores individuais da janela principal (clique único, IDC_HAND, Restaurar padrão branco, ReloadColors())
│   ├── TaskbarColorDlg.*      # Cores da barra de tarefas (clique único, IDC_HAND, Restaurar padrão branco, ordem/flash sincronizados, tamanho pareado)
│   ├── SetItemOrderDlg.*      # Métricas Exibidas (CDarkCheckListBox sem duplicata, Enter, Restaurar padrão, clique em tempo real, tamanho pareado sem scrollbar)
│   ├── DisplayTextSettingDlg.*# Textos das Métricas (edição inline com auto-save, Restaurar padrão, ícone lápis kind 7, tamanho pareado sem scrollbar)
│   ├── AboutDlg.h/.cpp        # Diálogo Sobre enxuto (sem botão OK nem barra cinza inferior; apenas X normal)
│   ├── UpdateHelper.h/.cpp    # GitHub Releases API (WinINet UTF-8 bruto) + comparação numérica SemVer
│   ├── IniHelper.h/.cpp       # Leitura binária, strip BOM UTF-8, normalização CRLF, gravação atômica (.tmp + MoveFileExW) + .bak
│   ├── HistoryTrafficFile.*   # Gravação atômica (CP936/GBK preservado) e BackupHistoryTrafficFile protegido
│   ├── StrTable.h/.cpp        # Cascata de detecção do Windows, LCID exato + fallback primário, Reload() ao vivo
│   ├── BaseDialog.h/.cpp      # Snapshot TXT_*, SetModeless(true), suporte a Enter em checkboxes/rádios e RefreshLanguage()
│   ├── TabDlg.h/.cpp          # Páginas de aba com rolagem preservada, Enter em controles e hook PostResizeLayout()
│   ├── OptionsDlg.h/.cpp      # Auto-save (200 ms; imediato nos toggles de gráfico), apenas OK, SnapshotSavedData(), WM_REFRESH_LANG_LIVE, 4ª aba Sobre
│   ├── MainWndSettingsDlg.*   # Seção Outras Funções (Trocar Skin, Trocar Ícone, Histórico, Plugins, Fechar, Reset de fábrica, Backup...), botão Textos das Métricas (kind 7)
│   ├── TaskBarSettingsDlg.*   # Aparência e Layout, Métricas Exibidas primeiro / Textos das Métricas segundo (kind 7), fonte modular
│   ├── SkinFile.h/.cpp        # Atributos opcionais compact_width, compact_x, supports_compact_text (-1/0/1) e baked_memory_rect_l
│   ├── SkinManager.cpp        # Ordenação determinística das 16 skins inglesas e auto-localização de labels
│   ├── LocalizedExtras.h      # UTF-8 BOM: Curadoria, 10 Dicas rápidas, Backup..., Botão fechar (×), Todos, Reset, Texto Compacto/Completo (21 idiomas)
│   ├── language/*.ini         # 21 idiomas (440/440 chaves em paridade exata, nomes nativos, zero créditos)
│   └── skins/                 # 16 skins padronizadas em inglês: Skin 00 (Default), Skin 01 (Blue), Skin 02..Skin 15
├── OpenHardwareMonitorApi/    # Bridge C++/CLI + LHM 0.9.6.0 + target CopyLhmDependencies (9 DLLs)
├── include/                   # PluginInterface.h (API pública de plugins)
├── PluginDemo/                # Exemplo de plugin (PluginDemo.rc em CP936/GBK)
├── CHANGELOG.md               # Changelog V1.0.0 em Português (Brasil), sem emojis
├── CHANGELOG_en-us.md         # Changelog V1.0.0 em Inglês, sem emojis
└── .github/workflows/main.yml # CI Release x64 (windows-2022) + pacote portátil + varredura Microsoft Defender
```

## 2. Compilação e segurança (`LibreHardwareMonitor` + Defender)

Pré-requisitos: Visual Studio 2022 / Build Tools (`v143` + ATL/MFC + C++/CLI), Windows 11 SDK (`10.0.22621.0`) e `.NET Framework 4.7.2 Developer Pack`.

```powershell
& "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\MSBuild\Current\Bin\MSBuild.exe" `
  "TrafficMonitor.sln" -t:TrafficMonitor -p:Configuration=Release -p:Platform=x64 `
  -p:PlatformToolset=v143 -p:WindowsTargetPlatformVersion=10.0.22621.0 -m -v:minimal

& "C:\Program Files\Windows Defender\MpCmdRun.exe" -Scan -ScanType 3 -File "Bin\x64\Release"
```

- **Sem falso positivo no Windows Defender:** `LibreHardwareMonitorLib.dll` `0.9.6.0` (zero drivers `.sys`, `WinRing0` ou `InpOut` embutidos). Sensores kernel (MSR/SuperIO) dependem do driver assinado opcional PawnIO.
- Target MSBuild `CopyLhmDependencies` copia as 9 DLLs de runtime para `$(OutDir)`.

## 3. Paleta, padrões canônicos e invariantes de codificação

- **Paleta (`DarkModeHelper.h`):** fundo `#202020` (`BG_COLOR`), controles `#2D2D2D` (`CTRL_BG_COLOR`), cabeçalhos/rodapé `#282828` (`HEADER_BG_COLOR`), bordas/divisórias/tooltips `#464646` (`BORDER_COLOR`), destaque/títulos/flash `#60CDFF` (`ACCENT_COLOR`/`LINK_COLOR`), texto primário `#F0F0F0`, desabilitado `#919191`.
- **Monitoramento de hardware padrão:** `hardware_monitor_item` vem ativado por padrão com `HI_CPU | HI_GPU | HI_HDD | HI_MBD` (`15`), usando `LibreHardwareMonitorLib.dll 0.9.6.0` embutida (sem drivers legados, limpo no Defender).
- **Ordem e itens padrão (barra de tarefas):** `kDefaultBuiltinOrder[] = { 0, 1, 12, 10, 2, 4, 3, 9, 5, 6, 8, 7, 11 }` (Upload, Download, Tráfego Total, Velocidade Total, Uso de CPU, Uso de GPU, Uso de Memória, Uso de Disco, Temperatura da CPU, Temperatura da GPU, Temperatura da Placa-mãe, Temperatura do Disco, Frequência da CPU). Os 6 itens marcados por padrão são `TDI_UP | TDI_DOWN | TDI_CPU | TDI_GPU_USAGE | TDI_CPU_TEMP | TDI_GPU_TEMP` (bitmask `119`). As 3 janelas usam `displayed_only = false` (nunca remover temperaturas ao resetar ou com monitoramento desligado), e `show_status_bar` / `show_netspeed_figure` vêm desativados por padrão (`false`).
- **Seção `Outras Funções` (`MainWndSettingsDlg`):** grade 3×2 pareada com mesma largura/altura e ícones nas 7 opções — **Trocar Skin** / **Trocar Ícone**, **Histórico de Tráfego** / **Gerenciar Plugins**, **Restaurar padrões de fábrica** (`kind == 9`) / **Backup** (`kind == 8`), e **Botão fechar (`×`)** por último (`kind == 10`). `backup_auto_enable` vem ativado por padrão (`true`).
- **Seção `Texto de Exibição` (`MainWndSettingsDlg`):** o botão `IDC_DISPLAY_TEXT_SETTING_BUTTON` é ocultado na aba **Janela Principal** (mantido na aba **Barra de Tarefas**) e as 4 caixas abaixo são alinhadas ao `rcBtn.top` de forma idempotente em `PostResizeLayout()`.
- **Restauração de backup (`BackupDlg::OnBnClickedRestore`):** usa `CCommon::MessageBoxDark`, formata data/hora pelo idioma ativo (`GetDateFormatEx`/`GetTimeFormatEx`), recarrega `CSkinManager::Instance().Reload()`, idioma, fecha diálogos secundários abertos, aplica skin/posição (ou `MoveToDefaultCorner()`), atualiza barra de tarefas e fecha `OptionsDlg` sem auto-save antigo. `BackupManager.h` usa `theApp.m_module_dir` para `global_cfg.ini` e `plugins\`, e também arquiva/restaura as skins ativas e personalizadas em `skins_<timestamp>\` (`MM_BACKUP_SKINS_DIR`).
- **Aviso de auto-save (`OptionsDlg`):** começa oculto, aparece por `5000 ms` (`TIMER_AUTO_SAVE_HIDE`) a cada salvamento efetivo e reinicia a contagem em novas alterações.
- **Posição padrão e reset de fábrica:** `CTrafficMonitorDlg::MoveToDefaultCorner()` posiciona `Skin 00 (Default)` no canto inferior direito de `rcWork` com margem `theApp.DPI(38)` (~1 cm). Os handlers de reset chamam `CSkinManager::Instance().ClearSkinSettings()`, `ApplySkin(defaultSkin, false)` e `MoveToDefaultCorner()`.
- **Cores padrão:** todas brancas `RGB(255,255,255)` tanto na barra de tarefas quanto na janela principal (ao marcar **Definir cor para cada item**, clicar em **Restaurar padrão da skin** ou usar **Restaurar padrão** em `MainWndColorDlg` / `TaskbarColorDlg`). `SkinFile.cpp` usa `.find()` com fallback branco (nunca `text_colors[item]`, que inseria preto `RGB(0,0,0)` em GPU/temperaturas ausentes), e `SkinManager.cpp` usa fallback branco em vez de `16384`.
- **Skins padrão e compactas:** `Skin 00 (Default)` (padrão na inicialização/reset, cor unificada `#F0F0F0` / `15790320`) e `Skin 01 (Blue)` (cor unificada `#8CE2FF` / `16769676`) exibem a linha superior em **`CPU | GPU | MEMÓRIA`** e usam `background.png` / `background_l.png` (`262 px` completo) e `background_compact.png` / `background_l_compact.png` (`232 px` abreviado). `Skin 14` = azul só de ícones (`no_text=1`); `Skin 15` = blocos `CPU`/`MEM` (`supports_compact_text=0`, `text_color=16777215`).
- **Menus e ícones:** `Métricas Exibidas...` (`IDI_ITEM`) **sempre primeiro**, `Textos das Métricas...` (ícone lápis branco `CreateMonochromeMenuIcon(7, ...)`) **sempre segundo** e `Configurações de Cor da Janela...` (`IDI_TASKBAR_WINDOW`) **terceiro** no menu da barra de tarefas. `Backup...` usa `CreateMonochromeMenuIcon(8, ...)`. `Mostrar Widgets na Área de Trabalho` substitui *Mostrar Janela Principal*, e `Mostrar Métricas na Barra de Tarefas` / `Ocultar Métricas da Barra de Tarefas` alterna dinamicamente via `LocalizedExtras::GetTaskbarMetricsToggleText()`.

| Arquivo(s) | Codificação / Quebra de linha | Regra invariante |
| --- | --- | --- |
| `TrafficMonitor/TrafficMonitor.rc` | **UTF-16LE BOM + CRLF** | Nunca salvar como UTF-8. Validar `AFX_DIALOG_LAYOUT` após editar. |
| `TrafficMonitor/HistoryTrafficFile.cpp`, `PluginDemo/PluginDemo.rc` | **GBK (`CP936`)** | **Nunca** salvar `PluginDemo.rc` como UTF-8 (`#pragma code_page(936)`). |
| `TrafficMonitor/language/*.ini` | Preservar BOM exato de cada arquivo + CRLF | Manter **440/440 chaves**, zero duplicatas, `""` (nunca `\"`), `TRANSLATOR = ""`, Title Case em métricas e `v<%2%>` nos idiomas que usam `V`. |
| `TrafficMonitor/LocalizedExtras.h` | UTF-8 BOM | Traduzir sempre todos os **21 idiomas**. |
| `*.md` | UTF-8 | Sem Gitee, sem emojis em changelogs/release notes e mantendo créditos Anti 996 nos READMEs. |

## 4. Invariantes e armadilhas Win32 / MFC (não reintroduzir)

1. **`AFX_DIALOG_LAYOUT` posicional:** manter paridade `59 == 59` em `IDD_GENERAL_SETTINGS_DIALOG`. Em `IDD_OPTIONS_DIALOG`, ocultar `IDCANCEL` sem `EnableWindow(FALSE)` para preservar `SC_CLOSE`/`WM_CLOSE`.
2. **Proibido `WM_SETREDRAW(FALSE/TRUE)` e `UpdateWindow()` em subclasses filhas** (`DarkToggleButtonSubclassProc`): invalide apenas se `::IsWindowVisible(hWnd)`.
3. **Proibido `WS_CLIPCHILDREN | WS_CLIPSIBLINGS` em `CTabCtrlEx`/`CTabDlg`** durante `RefreshLanguage()`. Use `SWP_NOREDRAW` só em abas ocultas e adie `RefreshAllLanguages()` via `PostMessage(WM_REFRESH_LANG_LIVE)`.
4. **Paridade das 3 janelas de métricas:** qualquer mudança em `SetItemOrderDlg` chama `CTrafficMonitorDlg::SyncTaskbarMetricDialogsOrder()`. Cliques em `DisplayTextSettingDlg` ou `SetItemOrderDlg` chamam `CTrafficMonitorDlg::HighlightTaskbarMetricColor()` (flash `#60CDFF` sem roubar foco). Todas usam `ApplyPairedMetricsWindowSizeAndCenter()`.
5. **Seletor de cor em clique único:** `MainWndColorDlg` e `TaskbarColorDlg` tratam `NM_CLICK` (não `NM_DBLCLK`) com guarda de reentrância/limites; `CColorSettingListCtrl` exibe `IDC_HAND` apenas nas células de cor.
6. **Checklists escuros (`CDarkCheckListBox`):** sobrescreve `OnChildNotify(WM_DRAWITEM)` (zero checkbox branco duplicado), `OnNcPaint()` (`#464646`) e trata `Enter` para alternar seleção.
7. **Backup automático (`BackupManager.h`):** verificado a cada ~60 s no `OnTimer` de `CTrafficMonitorDlg`; grava `config-backup\backup.env` e `backup_YYYYMMDD_HHMMSS.env` respeitando `backup_max_count` (`1..50`), `backup_interval_days` (`1..365`) e `backup_time_hour:min`.
8. **Logs em tempo real:** `CCommon::WriteLog` escreve `error.log` em UTF-8 com flush imediato.
9. **Arquivos fora do Git:** nunca rastrear `Logo\`, `config.ini`, `history_traffic.dat`, `error.log`, `.bak`, `.orig`, `.pdb`, `.vcxproj.user` ou `.dmp`.
10. **Strings auxiliares:** `CCommon::StrToUnicode` e `CCommon::UnicodeToStr` exigem `const char*`/`const wchar_t*` (`.c_str()`).

## 5. Checklist de release

1. Sincronizar `VERSION` em `stdafx.h`, `TrafficMonitor.rc`, `README*.md`, `CHANGELOG*.md` e conferir `v1.0.0` em `DarkModeHelper.h` / `TXT_ABOUT_VERSION`.
2. Auditar os **21** `TrafficMonitor/language/*.ini` (`440/440` chaves, `0` faltando, `0` duplicadas, `0` créditos, `0` escapes `\"`, BOM preservado).
3. Compilar `Release|x64` (`MSBUILD_EXIT=0`), validar `Skin 00`..`Skin 15` (`skin.xml` ou `skin.ini`), zero `.sys` embutidos e escanear `dist\MetricsMonitor` + ZIP + pasta local com `MpCmdRun.exe -Scan -ScanType 3` (`found no threats.`).
4. Empacotar no ZIP público **apenas**: `MetricsMonitor.exe`, 10 DLLs, `global_cfg.ini` (`portable_mode = true`), 21 `language\*.ini` e 16 `skins\`.
5. Verificar zero emojis em `CHANGELOG*.md` / release notes, atualizar tag `V<versão>` e release via `gh release` e confirmar `Release CI` verde (`windows-2022`).

---

# English Technical Reference

Concise technical reference for AI agents and maintainers working safely in this repository (**portable complete x64 edition**, **pt-BR** primary docs, **English** complementary docs, `en-US` runtime fallback, **based on original `V1.86`** and relaunched as **`V1.0.0`**).

## 1. Architecture & Scope

- **Active solution:** `TrafficMonitor.sln` (`MetricsMonitor`, `OpenHardwareMonitorApi`, and `PluginDemo`). Lite edition (`TrafficMonitor_Lite.sln`) has been removed.
- **Stack:** C++17 / Win32 / MFC / Direct2D (`D2D1`) / GDI+ (`v143`, Unicode) + managed C++/CLI bridge (`OpenHardwareMonitorApi.dll`) wrapping `LibreHardwareMonitorLib.dll` `0.9.6.0` (`.NET Framework 4.7.2`).
- **Version source of truth:** `TrafficMonitor/stdafx.h` (`#define VERSION L"1.0.0"`), displayed as **`v1.0.0`** in the About banner (`DarkModeHelper.h`: `L"v" VERSION L"  \u2022  x64 Portable"`) and applicable `TXT_ABOUT_VERSION` lines, and mirrored across `TrafficMonitor.rc`, `README*.md`, and `CHANGELOG*.md`.
- **Official channel & updater:** exclusively `https://github.com/Emertels/MetricsMonitor`. Zero Gitee, external emails, or UI translator credits (`TRANSLATOR = ""`); original `zhongyang219` Anti 996 credit kept strictly in README footers and `LICENSE`.
- **Source comment language:** **3,408 Chinese comments** across **166 C/C++ files** (plus `.vcxproj.filters`, `.rc`/`.rc2` comments, and `.bat`) are standardized in **English**. Write all new comments in English.
- **No emojis:** keep `CHANGELOG.md`, `CHANGELOG_en-us.md`, and release notes emoji-free.

## 2. Key Modules & Build

- **New/key modules:** `BackupManager.h` + `BackupDlg.h/.cpp` (in-memory modeless `DLGTEMPLATE`, `.env` backup/restore + scheduler), `TaskbarItemOrderHelper.*` (canonical order `0,1,12,10,2,4,3,9,5,6,8,7,11`, 6 defaults = bitmask `119`), `ColorSettingListCtrl.*` (`NM_CLICK`, `IDC_HAND`, `SetFlashRow()`), `MainWndColorDlg.*` / `TaskbarColorDlg.*` (pure-white defaults + dedicated **Restore default** buttons), `SetItemOrderDlg.*` / `DisplayTextSettingDlg.*` (zero-scrollbar paired sizing via `ApplyPairedMetricsWindowSizeAndCenter()`), `AboutDlg.*` (no OK/grey bar, `X` only), `SkinFile.*` (`compact_width`, `compact_x`, `supports_compact_text`, `baked_memory_rect_l`), `DarkModeHelper.h` (`DarkTooltipSubclassProc` `#464646`, `CreateMonochromeMenuIcon(7)` pencil, `CreateMonochromeMenuIcon(8)` backup), `LocalizedExtras.h` (UTF-8 BOM, 10 Quick tips, 21 languages).
- **Build & Defender scan:**
  ```powershell
  & "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\MSBuild\Current\Bin\MSBuild.exe" `
    "TrafficMonitor.sln" -t:TrafficMonitor -p:Configuration=Release -p:Platform=x64 `
    -p:PlatformToolset=v143 -p:WindowsTargetPlatformVersion=10.0.22621.0 -m -v:minimal

  & "C:\Program Files\Windows Defender\MpCmdRun.exe" -Scan -ScanType 3 -File "Bin\x64\Release"
  ```

## 3. Encoding & Core Invariants

- **Encoding rules:** `TrafficMonitor.rc` = **UTF-16LE BOM + CRLF**; `HistoryTrafficFile.cpp` and `PluginDemo/PluginDemo.rc` = **GBK (`CP936`)** (never UTF-8); `language/*.ini` = exact per-file BOM + CRLF, **440/440 keys**, zero duplicates, `""` escaping, `TRANSLATOR = ""`, `v<%2%>` where applicable; `LocalizedExtras.h` = UTF-8 BOM (21 languages).
- **Defaults & skins:** `kDefaultBuiltinOrder[] = { 0, 1, 12, 10, 2, 4, 3, 9, 5, 6, 8, 7, 11 }`, 6 checked defaults (`bitmask 119`), all-white colors `RGB(255,255,255)`. `Skin 00 (Default)` (default) & `Skin 01 (Blue)` use `background*.png` (`262 px` full) + `background*_compact.png` (`232 px` compact). `Skin 14` = icon-only (`no_text=1`); `Skin 15` = `CPU`/`MEM` (`supports_compact_text=0`, `text_color=16777215`).
- **Menu & icon order:** `Displayed Metrics...` (`IDI_ITEM`) first, `Metric Texts...` (white pencil `kind == 7`) second, `Window Color Settings...` (`IDI_TASKBAR_WINDOW`) third. `Backup...` uses `kind == 8`. `Show Desktop Widgets` replaces *Show Main Window*.
- **Win32/MFC rules:** preserve `AFX_DIALOG_LAYOUT` `59 == 59` in `IDD_GENERAL_SETTINGS_DIALOG`; never call `WM_SETREDRAW(FALSE/TRUE)` or `UpdateWindow()` in child subclasses; never set `WS_CLIPCHILDREN | WS_CLIPSIBLINGS` on `CTabCtrlEx`/`CTabDlg` during live language switches; keep `IDCANCEL` enabled when hidden on `COptionsDlg`; keep `CCommon::StrToUnicode`/`UnicodeToStr` `.c_str()` calls; keep `error.log` UTF-8 flushed.
- **Tracked-file exclusions:** never commit `Logo\`, `config.ini`, `history_traffic.dat`, `error.log`, `.bak`, `.orig`, `.pdb`, `.vcxproj.user`, or `.dmp`.

## 4. Release Packaging Checklist

1. Sync `VERSION` (`stdafx.h`, `TrafficMonitor.rc`, `README*.md`, `CHANGELOG*.md`) and verify `v1.0.0` in `DarkModeHelper.h` / `TXT_ABOUT_VERSION`.
2. Audit all **21** `TrafficMonitor/language/*.ini` files (`440/440` keys, `0` missing, `0` duplicates, `0` credits, `0` `\"`, exact BOMs preserved).
3. Build `Release|x64`, validate all 16 skins (`skin.xml` or `skin.ini`), confirm zero `.sys` files, and scan staging + ZIP + local install with `MpCmdRun.exe -Scan -ScanType 3` (`found no threats.`).
4. Package **only** `MetricsMonitor.exe`, 10 DLLs, `global_cfg.ini` (`portable_mode = true`), 21 `language\*.ini`, and 16 `skins\`.
5. Confirm zero emojis in `CHANGELOG*.md`/release notes, push tag `V<version>`, update/create GitHub Release, and verify `Release CI` (`windows-2022`) succeeds.
