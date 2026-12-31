**Português (Brasil) | [English](./README_en-us.md)**

[![Release](https://img.shields.io/github/v/release/Emertels/MetricsMonitor?style=flat-square&label=Release)](https://github.com/Emertels/MetricsMonitor/releases/latest)
[![Release CI](https://img.shields.io/github/actions/workflow/status/Emertels/MetricsMonitor/main.yml?branch=master&label=Release%20CI&logo=github&style=flat-square)](https://github.com/Emertels/MetricsMonitor/actions)
[![Platform](https://img.shields.io/badge/platform-Windows%20x64-0078D4?style=flat-square)](https://github.com/Emertels/MetricsMonitor/releases/latest)
[![Languages](https://img.shields.io/badge/languages-21-60CDFF?style=flat-square)](#-21-idiomas-suportados)
[![License](https://img.shields.io/badge/license-Anti%20996-blue?style=flat-square)](./LICENSE)

# MetricsMonitor V1.1.0

Monitor portátil de rede e hardware para Windows (**versão completa x64**, sem instalador), com janela flutuante personalizável, exibição integrada na barra de tarefas, skins, histórico de tráfego, plugins e **tema escuro completo**.

> **Versão atual: `V1.1.0`** — edição independente baseada na `V1.86` original, com centenas de melhorias em segurança, visual escuro, paridade entre janelas, backups em arquivo único `.zip`, atualizador integrado via GitHub e 21 idiomas completos.
>
> **Por que somente a versão completa `x64` (sem Lite)?** Diferente do projeto original (que distribuía **6 pacotes diferentes** — `x64`, `x64_Lite`, `x86`, `x86_Lite`, `arm64ec` e `arm64ec_Lite`), esta edição prioriza **um único executável padrão `x64` completo**. O próprio programa já é extremamente leve e compacto, tornando uma versão **Lite** totalmente desnecessária; além disso, focar apenas no padrão `x64` simplifica a manutenção e garante maior estabilidade, polimento e atualizações mais rápidas.

---

## Capturas de tela

*Clique em qualquer imagem para ampliar em tamanho original.*

<table>
  <tr>
    <td align="center" width="50%">
      <a href="./docs/screenshots/options-general.png">
        <img src="./docs/screenshots/options-general.png" alt="MetricsMonitor — Aba Configurações Gerais" width="100%" />
      </a>
      <br /><strong>Configurações Gerais</strong>
      <br /><sub>Idiomas, atualizações via GitHub, inicialização pelo Agendador de Tarefas, alertas e hardware.</sub>
    </td>
    <td align="center" width="50%">
      <a href="./docs/screenshots/options-taskbar.png">
        <img src="./docs/screenshots/options-taskbar.png" alt="MetricsMonitor — Aba Métricas Barra de Tarefas" width="100%" />
      </a>
      <br /><strong>Métricas Barra de Tarefas</strong>
      <br /><sub>Fonte, cores, Opções de Métricas, adaptação claro/escuro, espaçamento e gráfico de recursos.</sub>
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <a href="./docs/screenshots/options-main-window.png">
        <img src="./docs/screenshots/options-main-window.png" alt="MetricsMonitor — Aba Widget Área de Trabalho" width="100%" />
      </a>
      <br /><strong>Widget Área de Trabalho</strong>
      <br /><sub>Fonte, cores por skin, Opções de Métricas, skins, opacidade, canto padrão e margem.</sub>
    </td>
    <td align="center" width="50%">
      <a href="./docs/screenshots/options-about.png">
        <img src="./docs/screenshots/options-about.png" alt="MetricsMonitor — Aba Sobre" width="100%" />
      </a>
      <br /><strong>Sobre</strong>
      <br /><sub>Banner escuro unificado, curadoria, bibliotecas agregadas, 30 dicas rápidas e links oficiais.</sub>
    </td>
  </tr>
</table>

<table>
  <tr>
    <td align="center" width="50%">
      <a href="./docs/screenshots/widget-tooltip-showcase.jpg">
        <img src="./docs/screenshots/widget-tooltip-showcase.jpg" alt="MetricsMonitor — Widget Skin 00 e métricas em tempo real na barra de tarefas" width="100%" />
      </a>
      <br /><strong>Widget flutuante e barra de tarefas</strong>
      <br /><sub>Skin 00 (Default) no canto inferior direito com métricas em tempo real na barra de tarefas.</sub>
    </td>
    <td align="center" width="50%">
      <a href="./docs/screenshots/tooltip-hover-showcase.jpg">
        <img src="./docs/screenshots/tooltip-hover-showcase.jpg" alt="MetricsMonitor — Tooltip escuro ao passar o mouse sobre o widget ou a barra de tarefas" width="100%" />
      </a>
      <br /><strong>Tooltip escuro (widget e barra de tarefas)</strong>
      <br /><sub>Resumo completo ao passar o mouse com bolinhas azuis <code>#60CDFF</code> em tempo real.</sub>
    </td>
  </tr>
</table>

---

## 🛡️ Sem falso positivo no Windows Defender

Na **versão completa (`V1.86`) original**, o Windows Defender frequentemente sinalizava o programa como vírus/ameaça por causa do `LibreHardwareMonitorLib.dll` `0.9.4.0`, que embutia os drivers legados `WinRing0` e `InpOut` (`CVE-2020-14979`).

Nesta **V1.1.0**, a biblioteca continua em **`LibreHardwareMonitorLib.dll` `0.9.6.0`** (9 DLLs de runtime), **removendo completamente drivers `.sys`, `WinRing0` e `InpOut` embutidos**. O pacote passa limpo na verificação do Microsoft Defender:

- **Rede, CPU, RAM, GPU e armazenamento** funcionam normalmente sem o driver legado.
- Para sensores de baixo nível (temperatura de CPU/placa-mãe via MSR/SuperIO), é possível instalar separadamente o driver assinado opcional **PawnIO**.

---

## ✨ Principais melhorias em relação à base `V1.86`

| Área | Base original (`V1.86`) | Esta edição (`V1.1.0`) |
| --- | --- | --- |
| **Segurança / Antivírus** | `LibreHardwareMonitorLib.dll` `0.9.4.0` com `WinRing0`/`InpOut` (`CVE-2020-14979`), detectado pelo Windows Defender | **`LibreHardwareMonitorLib.dll` `0.9.6.0`** + suporte opcional ao driver assinado PawnIO; zero drivers legados embutidos e varredura limpa no Defender |
| **Edição distribuída** | 6 pacotes separados (`x64`, `x64_Lite`, `x86`, `x86_Lite`, `arm64ec`, `arm64ec_Lite`) | **Pacote único: versão completa `x64` portátil** (prioridade em manter uma única arquitetura padrão com máxima qualidade e estabilidade, em vez de dividir manutenção entre `x86`, `arm64ec` e variantes Lite) |
| **Tema escuro completo** | Menus, diálogos de configuração, pop-ups, tooltips e ícone claros | **Interface escura unificada**: barra de título (`DWMWA_USE_IMMERSIVE_DARK_MODE`), menus nativos (`ForceDark`), pop-ups (`MessageBox`/`AfxMessageBox`/`SHMessageBoxCheck`) **desbloqueados e centralizados na janela dona** (permite arrastar todas as janelas livremente), tooltips internos e da bandeja (`#464646`, **fechamento automático em `3,5 s`** no widget e barra de tarefas), **Métricas Exibidas** e **Selecionar Conexões** escuras (`CDarkCheckListBox` com **duplo clique em qualquer parte da linha**), seletor de fonte escuro nativo (`CDarkFontDlg`), spinners escuros, barras de rolagem finas em azul, janela **Licença** escura não-modal e aba **Sobre** `v1.1.0` com **30 dicas e sugestões** |
| **Visual, divisórias e títulos** | Bordas brancas de groupbox desalinhadas e letras embaçadas em itens desabilitados | **Linhas de separação discretas (`#464646`)** horizontais e verticais entre seções, **títulos de seção diferenciados em azul (`#60CDFF`)**, e **checkboxes/rádios vetoriais GDI+ no estilo Fluent** com texto `ClearType` nítido |
| **Correção de sobreposições** | Controles sobrepostos ao redimensionar a janela e ao trocar idioma | **Layout totalmente responsivo** (`AFX_DIALOG_LAYOUT` `59/59` + `PostResizeLayout()` pós-redimensionamento com barreiras de coluna e folga vertical `PushRowBelow()`), caixas de seleção/botões justos ao texto (incluindo **`Português (Portugal)`**), fim de sobreposição entre abas/controles e troca de aba/idioma sem piscar |
| **Métricas, cores e paridade** | Ordem fixa, cores com duplo clique, janelas modais travadas e sem destaque cruzado | **Painel unificado `Opções de Métricas`** (**1 clique direto** nos menus de contexto da Barra de Tarefas e do Widget, sem barra de rolagem): reúne **checkboxes Fluent + bolinha azul `#60CDFF`** de métrica ativa, **reordenação** (Barra de Tarefas), **edição inline de texto** (`F2`/duplo clique), **`Abreviar`** (ativado por padrão), **`Negrito`** independente, **cores separadas de rótulo e valor** em todas as **16 skins do Widget** e Barra de Tarefas, **estúdio de cores escuro não-modal (`DarkColorDlg`)** (prévia ao vivo no hover, clique aplica direto sem botão `OK`, conta-gotas e 3 piscadas na cor vizinha), **autoexpansão horizontal automática** por idioma, cartão com **4 dicas azuis** e **atualização em tempo real dos rótulos nos 21 idiomas** (preservando nomes personalizados) |
| **Aplicação automática e backup `.zip`** | Botões `OK`, `Cancelar` e `Aplicar`; sem backup completo agendável | **Salvamento e aplicação automáticos em tempo real** (200 ms em **Opções**; instantâneo nas janelas secundárias e sincronizado com menus de contexto) e **gerenciador completo de `Backup...`** em **arquivo único `.zip`** (`backup_DD-MM-YYYY_HH.MM.SS.zip`, compatível com `.env` legado) incluindo configurações, `global_cfg.ini`, `history_traffic.dat`, `plugins\` e `skins\`: **Selecionar Backup Manual...**, multisseleção (`Ctrl+Click`, `Shift+Click`, `Ctrl+A`, `Delete`), **menu de clique direito**, **atualização automática da pasta + `F5`**, largura modular da coluna **Escopo**, confirmação escura centralizada no botão e no duplo clique, e preservação fiel do idioma salvo |
| **21 idiomas independentes** | 18 arquivos com chaves ausentes, abreviações, créditos externos e rótulos chineses | **21 idiomas completos** (`437/437` chaves em paridade exata, incluindo **Português de Portugal**, **Holandês** e **Ucraniano**), nomes nativos, iniciais maiúsculas, abreviação independente entre **Widget** e **Barra de Tarefas**, **30 dicas e sugestões** em `LocalizedExtras.h`, detecção automática do Windows, troca ao vivo sem reiniciar e fallback `en-US` |
| **Configuração e backup atômicos** | Risco de truncamento ou reset de `config.ini` e histórico | Leitura binária com remoção de BOM UTF-8 e normalização `\r\n`; **gravação atômica** (`.tmp` + `flush()` + `MoveFileExW` `MOVEFILE_WRITE_THROUGH`) para `config.ini` e `history_traffic.dat`, backups `.bak` protegidos e **recuperação automática** na inicialização |
| **Atualizações independentes** | Gitee, links externos antigos e comparação textual de versão | **Somente GitHub (`Emertels/MetricsMonitor`)** via API de Releases (`/releases/latest`), **janela nativa escura de atualização (`UpdateDlg.h`)** com progresso azul em tempo real, detecção automática ao iniciar (aguardando janela principal), opções **Fechar automaticamente** e **Abrir automaticamente após atualizar**, borda `#464646` nas notas, extração/substituição na pasta de origem e **Forçar atualização** |
| **Estabilidade e logs** | Leituras nulas, divisão por zero, pop-ups repetidos e diagnóstico difícil | Leituras `Nullable<float>` seguras (`HasValue`/`IsNaN`/`IsInfinity`), limpeza de buffers de clock/temperatura, proteção contra divisão por zero em `GetCPUFreq`, correções em `GetCpuUsage`/`GetGpuUsage`, supressão de pop-ups repetidos, guarda na barra de tarefas clássica contra salto inicial, **`error.log` UTF-8 em tempo real** com flush imediato e **3.408 comentários padronizados em inglês** em 166 arquivos C/C++ |
| **Limpeza e independência** | E-mails, links de terceiros, Gitee, downloads externos e documentação em chinês | Interface, metadados PE, atualização e documentação totalmente independentes; **abas reorganizadas** (**Configurações Gerais** → **Métricas Barra de Tarefas** → **Widget Área de Trabalho** → **Sobre** sem rolagem), **seletor de fonte escuro nativo (`CDarkFontDlg`)** (padrão `10`, limite `5–50` no Widget e `5–15` na Barra de Tarefas), **6 janelas de métricas pareadas** (com flash `#60CDFF` de 3 pulsos nas irmãs), menus de contexto simétricos (**`Opções de Métricas`** → **`Outras Funções`** → **`Opções Gerais...`**), **reflow modular de métricas e ícones** nas 16 skins (`Skin 00`/`01` em **`236 px`** completo / **`206 px`** abreviado), **margem padrão `1,5 cm`** (escala **`0,5–2,5 cm`**, cálculo físico EDID), widget aberto + **6 métricas padrão** na barra de tarefas, e links externos mantidos apenas para `LibreHardwareMonitor` e `TinyXML2` |

---

## 🌍 21 idiomas suportados

Todos os **21 idiomas** possuem **437 chaves em paridade exata**, exibem seus **nomes nativos no seletor de idioma**, foram revisados e aprimorados de forma independente (sem vínculos externos ou créditos de tradutores na interface), funcionam com **troca em tempo real sem reiniciar** e são **detectados automaticamente pelo idioma do Windows** na primeira abertura (`en-US` como fallback padrão):

| Idioma | Código (`BCP 47`) | Arquivo |
| --- | :---: | --- |
| 🇩🇪 Alemão (*Deutsch*) | `de-DE` | `German.ini` |
| 🇨🇳 Chinês (Simplificado) | `zh-CN` | `Simplified_Chinese.ini` |
| 🇹🇼 Chinês (Tradicional) | `zh-TW` | `Traditional_Chinese.ini` |
| 🇰🇷 Coreano (*Korean*) | `ko-KR` | `Korean.ini` |
| 🇸🇮 Esloveno (*Slovenščina*) | `sl-SI` | `Slovenian.ini` |
| 🇪🇸 Espanhol (*Español*) | `es-ES` | `Spanish.ini` |
| 🇪🇸 Espanhol — Espanha (*Español — España*) | `es-ES` | `Spanish_Spain.ini` |
| 🇫🇷 Francês (*Français*) | `fr-FR` | `French.ini` |
| 🇮🇱 Hebraico (*Hebrew*) | `he-IL` | `Hebrew.ini` |
| 🇳🇱 **Holandês (*Nederlands*)** *(novo)* | `nl-NL` | `Dutch.ini` |
| 🇭🇺 Húngaro (*Magyar*) | `hu-HU` | `Hungarian.ini` |
| 🇺🇸 Inglês (*English*) | `en-US` | `English.ini` |
| 🇮🇹 Italiano (*Italiano*) | `it-IT` | `Italian.ini` |
| 🇯🇵 Japonês (*Japanese*) | `ja-JP` | `Japanese.ini` |
| 🇵🇱 Polonês (*Polski*) | `pl-PL` | `Polish.ini` |
| 🇧🇷 Português (Brasil) | `pt-BR` | `Portuguese_Brazilian.ini` |
| 🇵🇹 **Português (Portugal)** *(novo)* | `pt-PT` | `Portuguese_Portugal.ini` |
| 🇷🇺 Russo (*Russian*) | `ru-RU` | `Russian.ini` |
| 🇹🇷 Turco (*Türkçe*) | `tr-TR` | `Turkish.ini` |
| 🇺🇦 **Ucraniano (*Українська*)** *(novo)* | `uk-UA` | `Ukrainian.ini` |
| 🇻🇳 Vietnamita (*Tiếng Việt*) | `vi-VN` | `Vietnamese.ini` |

---

## ⚙️ Recursos da versão completa

- Monitoramento em tempo real de velocidade de **download/upload**, **CPU**, **memória**, **GPU**, **disco** e **temperaturas**.
- Seleção automática ou manual de adaptadores de rede (com suporte a múltiplas interfaces).
- Janela flutuante personalizável com suporte a skins (`.ini` ou `.xml`, incluindo PNG transparente).
- Barra de tarefas integrada com gráficos de uso e velocidade, modo Windows 11 e suporte a monitores secundários.
- Personalização individual de cores por item em **clique único** (`IDC_HAND`) com padrões brancos e botão **Restaurar padrão** tanto em **Configurações de Cor da Janela Principal** (ativada em **Opções → Widget Área de Trabalho → Definir cor para cada item**) quanto em **Configurações de Cor da Janela da Barra de Tarefas** (com destaque piscante azul `#60CDFF` ao clicar na métrica em **Métricas Exibidas** ou **Textos das Métricas**).
- Gerenciador completo de **Backup...** em **Opções → Configurações Gerais → Outras Opções** (arquivo único `backup_DD-MM-YYYY_HH.MM.SS.zip` em `config-backup\`, compatível com `.env` legado, **Selecionar Backup Manual...**, multisseleção `Ctrl+Click`/`Ctrl+A`/`Delete`, menu de clique direito, watcher automático + `F5`, agendamento, escopo por janela, `global_cfg.ini`, `history_traffic.dat`, plugins e skins).
- Skins personalizáveis (`.ini`/`.xml` e PNG transparente) com alternância **Mostrar Texto Compacto / Completo** (detecção automática de skins com texto vs. apenas ícones e suporte opcional a `compact_width`, `compact_x`, `supports_compact_text` e `baked_memory_rect_l`).
- Histórico de tráfego com visualização em lista, gráficos e calendário.
- Sistema de plugins (`plugins\*.dll`).
- Modo portátil ativo por padrão (`global_cfg.ini` com `portable_mode = true`), com restauração segura de fábrica em **Opções → Configurações Gerais → Outras Opções** (backup automático em `config-backup\` sem sobrescrever `config.ini`).

---

## 🚀 Uso rápido

1. Baixe `MetricsMonitor-V1.1.0-x64-Portable.zip` na página de [Releases](https://github.com/Emertels/MetricsMonitor/releases/latest).
2. Extraia para uma pasta gravável de sua preferência e execute `MetricsMonitor.exe`.
3. O idioma do Windows é reconhecido automaticamente na primeira abertura e pode ser alternado ao vivo em **Opções → Configurações Gerais → Idioma** sem reiniciar.
4. Clique com o botão direito na janela flutuante ou no ícone da bandeja para acessar **Opções**, **Mostrar Janela da Barra de Tarefas**, **Trocar Skin** ou **Histórico de Tráfego**.

> **Nota sobre monitoramento de hardware:** o monitoramento de temperatura (**CPU, GPU, Disco e Placa-mãe**) já vem **ativado por padrão** usando a biblioteca embutida `LibreHardwareMonitor 0.9.6.0` (zero drivers antigos bloqueados pelo Defender; pode ser desativado a qualquer momento em **Opções → Configurações Gerais → Monitoramento de Hardware**).

---

## 📦 Estrutura do pacote portátil (`MetricsMonitor-V1.1.0-x64-Portable.zip`)

```text
MetricsMonitor/
├── MetricsMonitor.exe
├── OpenHardwareMonitorApi.dll
├── LibreHardwareMonitorLib.dll (+ 8 DLLs de runtime)
├── global_cfg.ini              # portable_mode = true
├── language/                   # 21 idiomas (.ini, 437 chaves em paridade exata)
└── skins/                      # 16 skins padronizadas em inglês (Skin 00 (Default)..Skin 15)
```

---

## 🛠️ Compilação local

Requisitos:
- **Visual Studio 2022** ou **Build Tools 2022** com `v143` (C++), **ATL/MFC** e **C++/CLI**
- **Windows 11 SDK** (`10.0.22621.0`)
- **.NET Framework 4.7.2 Developer Pack**

```powershell
& "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\MSBuild\Current\Bin\MSBuild.exe" `
  "MetricsMonitor.sln" -t:MetricsMonitor -p:Configuration=Release -p:Platform=x64 `
  -p:PlatformToolset=v143 -p:WindowsTargetPlatformVersion=10.0.22621.0 -m -v:minimal
```

Verificação com o Microsoft Defender:

```powershell
& "C:\Program Files\Windows Defender\MpCmdRun.exe" -Scan -ScanType 3 -File "Bin\x64\Release"
```

---

## 📚 Documentação

- [Registro de alterações (`CHANGELOG.md`)](./CHANGELOG.md) • [Changelog em inglês (`CHANGELOG_en-us.md`)](./CHANGELOG_en-us.md)
- [Perguntas frequentes (`Help.md`)](./Help.md) • [FAQ in English (`Help_en-us.md`)](./Help_en-us.md)
- [Guia de criação de skins (`TutorialDeSkins.md`)](./TutorialDeSkins.md)
- [Referência técnica bilíngue para agentes e mantenedores (`AGENTS.md`)](./AGENTS.md)
- [Versão em inglês deste README (`README_en-us.md`)](./README_en-us.md)

---

## 👨‍💻 Sobre o Autor

Mantido e reformulado por **Emerson Teles** (conhecido na comunidade como **Emertels**).

Entusiasta de tecnologia, informática, jogos, manutenção de sistemas e tradução/localização técnica de softwares para Português do Brasil (PT-BR). Desenvolvedor focado em utilitários práticos, ferramentas de produtividade, automação inteligente e soluções completas de localização que aproximam ferramentas modernas do público brasileiro.

### 🛠️ Outros Projetos & Contribuições

- [AI-Chat-Vault](https://github.com/Emertels/AI-Chat-Vault) — Backup portátil e recuperação de conversas locais de 20 IAs agênticas e ferramentas de programação.
- [AmbientTime](https://github.com/Emertels/AmbientTime) — Live Wallpaper leve e unificado para Android 14+ e Android TV em 10 idiomas.
- [Antigravity — Tradução PT-BR](https://github.com/Emertels/Antigravity-Traducao-PTBR) — Localização completa do Google Antigravity Desktop para Português do Brasil.
- [A4Tech G10-810FL Remapper](https://github.com/Emertels/A4Tech-G10-810FL-Remapper) — Utilitário leve, portátil e nativo para Windows 10/11.
- [FileFlow](https://github.com/Emertels/FileFlow) — Transferência direta de arquivos de alta velocidade na rede local entre Android, Tablets, Android TV e Google TV.
- [ICYoosee Viewer](https://github.com/Emertels/ICYoosee-Viewer) — Aplicativo desktop portátil para visualização, gravação e controle de câmeras ICSee / Xiongmai e ONVIF no Windows.
- [Nocturne Dock](https://github.com/Emertels/NocturneDock) — Dock portátil para Windows com atalhos fixados, personalização visual e múltiplos docks independentes.
- [Office-2024-Installer](https://github.com/Emertels/Office-2024-Installer) — Gerenciador portátil em PowerShell para Microsoft Office LTSC Professional Plus 2024 via ODT oficial.
- [PSBBN-Translator](https://github.com/Emertels/PSBBN-Translator) — Suíte de tradução e localização automatizada para o PSBBN Definitive Project (PlayStation 2) em 40 idiomas.
- [ROCCAT-Torch-Fix](https://github.com/Emertels/ROCCAT-Torch-Fix) — Solução técnica em PowerShell e C# para o microfone ROCCAT Torch no Windows.
- [Silent Hill 5 Camera Fix](https://github.com/Emertels/Silent-Hill-5-Camera-Fix) — Correção de câmera e sensibilidade independente para Silent Hill: Homecoming (PC).
- [Studio-Vox](https://github.com/Emertels/Studio-Vox) — Estúdio multilíngue (10 idiomas) de Texto para Áudio, direção multi-vozes e transcrição.
- [Suite-Emuladores](https://github.com/Emertels/Suite-Emuladores) — Suíte inteligente em PowerShell para download e atualização autônoma de 57 emuladores e frontends no Windows.
- [Total-Apps](https://github.com/Emertels/Total-Apps) — Gerenciador de aplicativos leve e multilíngue (11 idiomas) para Android TV, Google TV e TV Boxes.
- [Xbox 360 Controller Calibration Tool](https://github.com/Emertels/Xbox-360-Controller-Calibration-Tool) — Ferramenta para calibração avançada de controles Xbox 360 no Windows.
- [ZCode — Tradução PT-BR](https://github.com/Emertels/ZCode-Traducao-PTBR) — Tradução e localização completa do ZCode Desktop para Português do Brasil.

### 🌐 Conecte-se comigo & Comunidades Oficiais

<div align="left">

[![GitHub](https://img.shields.io/badge/GitHub-Emertels-181717?style=for-the-badge&logo=github&logoColor=white)](https://github.com/emertels)
[![Website](https://img.shields.io/badge/Website-Emerson_Teles-0070F3?style=for-the-badge&logo=googlechrome&logoColor=white)](https://emertels.github.io)
[![Discord](https://img.shields.io/badge/Discord-Emertels%20Server-5865F2?style=for-the-badge&logo=discord&logoColor=white)](https://emertels.github.io/discord)
[![X / Twitter](https://img.shields.io/badge/X_Twitter-@emertels-000000?style=for-the-badge&logo=x&logoColor=white)](https://x.com/emertels)
[![YouTube](https://img.shields.io/badge/YouTube-Emerson_Teles-FF0000?style=for-the-badge&logo=youtube&logoColor=white)](https://www.youtube.com/@emersonteles2379)
[![Telegram](https://img.shields.io/badge/Telegram-Aplicativos%20Mods-2CA5E0?style=for-the-badge&logo=telegram&logoColor=white)](https://t.me/apksmodsandroid)
[![Ko-fi](https://img.shields.io/badge/Ko--fi-Apoiar%20Projeto-FF5E5B?style=for-the-badge&logo=kofi&logoColor=white)](https://ko-fi.com/emertels)

</div>

---

## 📜 Créditos originais e licença

O **MetricsMonitor** foi originalmente criado com o nome de **`TrafficMonitor`** por **`zhongyang219`** ([zhongyang219/TrafficMonitor](https://github.com/zhongyang219/TrafficMonitor)) e distribuído sob a licença **[Anti 996](./LICENSE)**.

Em respeito à licença original, este repositório dá **continuidade independente** ao projeto a partir da versão **`V1.86`** do `TrafficMonitor` — agora renomeado para **MetricsMonitor** (por monitorar não apenas rede, mas também CPU, GPU, memória, disco, porcentagens, clocks e temperaturas) e lançado como **`V1.0.0`** com centenas de melhorias (tema escuro completo, linhas divisórias e títulos em azul, fim de sobreposições, salvamento automático sem reinício, eliminação do falso positivo no Windows Defender, 21 idiomas revisados e atualizador exclusivo via GitHub Releases).

*(Aviso: domínios externos de terceiros não têm qualquer relação com este repositório. Baixe sempre apenas pelas [Releases oficiais de Emertels/MetricsMonitor](https://github.com/Emertels/MetricsMonitor/releases/latest).)*
