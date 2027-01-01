**Português (Brasil) | [English](./README_en-us.md)**

[![Release](https://img.shields.io/github/v/release/Emertels/MetricsMonitor?style=flat-square&label=Release)](https://github.com/Emertels/MetricsMonitor/releases/latest)
[![Release CI](https://img.shields.io/github/actions/workflow/status/Emertels/MetricsMonitor/main.yml?branch=master&label=Release%20CI&logo=github&style=flat-square)](https://github.com/Emertels/MetricsMonitor/actions)
[![Platform](https://img.shields.io/badge/platform-Windows%20x64-0078D4?style=flat-square)](https://github.com/Emertels/MetricsMonitor/releases/latest)
[![Languages](https://img.shields.io/badge/languages-21-60CDFF?style=flat-square)](#-21-idiomas-suportados)
[![License](https://img.shields.io/badge/license-Anti%20996-blue?style=flat-square)](./LICENSE)

# MetricsMonitor V1.1.0

Monitor portátil de rede e hardware para Windows (**versão completa x64**, sem instalador), com janela flutuante personalizável, exibição integrada na barra de tarefas, skins, histórico de tráfego com painel mensal, plugins e **tema exclusivamente escuro**.

> **Versão atual: `V1.1.0`** — edição independente baseada na `V1.86` original, com centenas de melhorias em segurança, visual escuro, transparência Direct2D, paridade entre janelas, backups em arquivo único `.zip`, histórico de tráfego renovado, atualizador integrado via GitHub e 21 idiomas completos.
>
> **Por que somente a versão completa `x64` (sem Lite)?** Diferente do projeto original (que distribuía **6 pacotes diferentes** — `x64`, `x64_Lite`, `x86`, `x86_Lite`, `arm64ec` e `arm64ec_Lite`), esta edição prioriza **um único executável padrão `x64` completo**. O próprio programa já é extremamente leve e compacto, tornando uma versão **Lite** totalmente desnecessária; além disso, focar apenas no padrão `x64` simplifica a manutenção e garante maior estabilidade, polimento e atualizações mais rápidas.

---

## Capturas de tela

*Clique em qualquer imagem para ampliar em tamanho original.*

<table>
  <tr>
    <td align="center" width="50%">
      <a href="./options-general.png">
        <img src="./options-general.png" alt="MetricsMonitor — Aba Configurações Gerais" width="100%" />
      </a>
      <br /><strong>Configurações Gerais</strong>
      <br /><sub>Idiomas, atualizações via GitHub, inicialização pelo Agendador de Tarefas (com tooltips), alertas e hardware.</sub>
    </td>
    <td align="center" width="50%">
      <a href="./options-taskbar.png">
        <img src="./options-taskbar.png" alt="MetricsMonitor — Aba Métricas Barra de Tarefas" width="100%" />
      </a>
      <br /><strong>Métricas Barra de Tarefas</strong>
      <br /><sub>Fonte, cores, Opções de Métricas, Opacidade do fundo, Opacidade das Sobreposições e gráfico de recursos.</sub>
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <a href="./options-main-window.png">
        <img src="./options-main-window.png" alt="MetricsMonitor — Aba Widget Área de Trabalho" width="100%" />
      </a>
      <br /><strong>Widget Área de Trabalho</strong>
      <br /><sub>Fonte, cores por skin, Opções de Métricas, skins, opacidade do Widget e das Sobreposições, canto padrão e margem.</sub>
    </td>
    <td align="center" width="50%">
      <a href="./options-about.png">
        <img src="./options-about.png" alt="MetricsMonitor — Aba Sobre" width="100%" />
      </a>
      <br /><strong>Sobre</strong>
      <br /><sub>Banner escuro unificado, curadoria, bibliotecas agregadas, 30 dicas rápidas e links oficiais.</sub>
    </td>
  </tr>
</table>

<table>
  <tr>
    <td align="center" width="50%">
      <a href="./widget-tooltip-showcase.jpg">
        <img src="./widget-tooltip-showcase.jpg" alt="MetricsMonitor — Widget Skin 00 e métricas alinhadas na barra de tarefas" width="100%" />
      </a>
      <br /><strong>Widget flutuante e barra de tarefas</strong>
      <br /><sub>Skin 00 (Default) no canto inferior direito (1,5 cm) e 5 métricas padrão alinhadas com cores individuais.</sub>
    </td>
    <td align="center" width="50%">
      <a href="./tooltip-hover-showcase.jpg">
        <img src="./tooltip-hover-showcase.jpg" alt="MetricsMonitor — Sobreposição escura ao passar o mouse sobre o Widget ou a barra de tarefas" width="100%" />
      </a>
      <br /><strong>Sobreposição escura (Widget e barra de tarefas)</strong>
      <br /><sub>Resumo ao passar o mouse (atraso de 1 s, opacidade independente e indicadores <code>#60CDFF</code>).</sub>
    </td>
  </tr>
</table>

<table>
  <tr>
    <td colspan="2" align="center">
      <a href="./metric-options-showcase.jpg">
        <img src="./metric-options-showcase.jpg" alt="MetricsMonitor — Painéis unificados Opções de Métricas Barra de Tarefas e Área de Trabalho" width="100%" />
      </a>
      <br /><strong>Opções de Métricas (Barra de Tarefas e Área de Trabalho)</strong>
      <br /><sub>Painel unificado em 1 clique: <code>5/13</code> na Barra de Tarefas e <code>9/9</code> no Widget, <code>Abreviar</code>, <code>Negrito</code>, bolinha <code>#60CDFF</code>, cores separadas e 4 dicas azuis.</sub>
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <a href="./history-traffic-list.png">
        <img src="./history-traffic-list.png" alt="MetricsMonitor — Histórico de Tráfego aba Lista" width="100%" />
      </a>
      <br /><strong>Histórico de Tráfego — Lista</strong>
      <br /><sub>Ordenação sincronizada, botão <code>↓ Recente</code>, <code>Mais antigas primeiro</code>, menu <code>Colunas ▸</code> e 3 dicas azuis.</sub>
    </td>
    <td align="center" width="50%">
      <a href="./history-traffic-calendar.png">
        <img src="./history-traffic-calendar.png" alt="MetricsMonitor — Histórico de Tráfego aba Calendário" width="100%" />
      </a>
      <br /><strong>Histórico de Tráfego — Calendário</strong>
      <br /><sub>Painel <strong>Resumo do Mês</strong>, barra proporcional Upload/Download, <strong>Legenda</strong> com contagem de dias e dica azul.</sub>
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <a href="./change-skin-showcase.png">
        <img src="./change-skin-showcase.png" alt="MetricsMonitor — Janela Trocar Skin" width="100%" />
      </a>
      <br /><strong>Trocar Skin</strong>
      <br /><sub>16 skins padronizadas, abreviação no Widget, prévia em tempo real e troca agendada por horário.</sub>
    </td>
    <td align="center" width="50%">
      <a href="./backup-settings-showcase.png">
        <img src="./backup-settings-showcase.png" alt="MetricsMonitor — Janela Configurações de Backup" width="100%" />
      </a>
      <br /><strong>Configurações de Backup</strong>
      <br /><sub>Backups em arquivo único <code>.zip</code>, agendamento automático, escopo granular e seleção manual.</sub>
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <a href="./dark-color-studio-showcase.png">
        <img src="./dark-color-studio-showcase.png" alt="MetricsMonitor — Estúdio de cores escuro nativo" height="290" />
      </a>
      <br /><strong>Estúdio de Cores (Escuro)</strong>
      <br /><sub>127 hexágonos, abas Padrão/Personalizado, conta-gotas, prévia no hover, clique aplica direto e dica azul.</sub>
    </td>
    <td align="center" width="50%">
      <a href="./choose-font-showcase.png">
        <img src="./choose-font-showcase.png" alt="MetricsMonitor — Seletor de fonte escuro nativo" height="290" />
      </a>
      <br /><strong>Escolher Fonte (Escuro)</strong>
      <br /><sub>Seletor escuro nativo com busca ao vivo, limites <code>5–15</code>/<code>5–50</code>, efeitos e prévia imediata.</sub>
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <a href="./select-connections-showcase.png">
        <img src="./select-connections-showcase.png" alt="MetricsMonitor — Selecionar conexão para monitorar" height="198" />
      </a>
      <br /><strong>Selecionar Conexões</strong>
      <br /><sub>Checkboxes Fluent escuros, suporte a múltiplas interfaces e alternância por duplo clique ou <code>Enter</code>.</sub>
    </td>
    <td align="center" width="50%">
      <a href="./change-icon-showcase.png">
        <img src="./change-icon-showcase.png" alt="MetricsMonitor — Janela Trocar Ícone da bandeja" height="198" />
      </a>
      <br /><strong>Trocar Ícone</strong>
      <br /><sub>Diálogo compacto com prévia atualizada em estilo Windows 11 (7 ícones, incluindo microfone) e opção para exibir ou ocultar o ícone na bandeja.</sub>
    </td>
  </tr>
</table>

---

## 🛡️ Sem falso positivo no Windows Defender

Na **versão completa (`V1.86`) original**, o Windows Defender frequentemente sinalizava o programa como vírus/ameaça por causa do `LibreHardwareMonitorLib.dll` `0.9.4.0`, que embutia os drivers legados `WinRing0` e `InpOut` (`CVE-2020-14979`).

Nesta **V1.1.0**, a biblioteca continua em **`LibreHardwareMonitorLib.dll` `0.9.6.0`** (9 DLLs de runtime + `OpenHardwareMonitorApi.dll`), **removendo completamente drivers `.sys`, `WinRing0` e `InpOut` embutidos**. O pacote passa limpo na verificação do Microsoft Defender:

- **Rede, CPU, RAM, GPU e armazenamento** funcionam normalmente sem o driver legado.
- Para sensores de baixo nível (temperatura de CPU/placa-mãe via MSR/SuperIO), é possível instalar separadamente o driver assinado opcional **PawnIO**.

---

## ✨ Principais melhorias em relação à base `V1.86`

| Área | Base original (`V1.86`) | Esta edição (`V1.1.0`) |
| --- | --- | --- |
| **Segurança / Antivírus** | `LibreHardwareMonitorLib.dll` `0.9.4.0` com `WinRing0`/`InpOut` (`CVE-2020-14979`), detectado pelo Windows Defender | **`LibreHardwareMonitorLib.dll` `0.9.6.0`** + suporte opcional ao driver assinado PawnIO; zero drivers legados embutidos e varredura limpa no Defender |
| **Edição distribuída** | 6 pacotes separados (`x64`, `x64_Lite`, `x86`, `x86_Lite`, `arm64ec`, `arm64ec_Lite`) | **Pacote único: versão completa `x64` portátil** (prioridade em manter uma única arquitetura padrão com máxima qualidade e estabilidade, em vez de dividir manutenção entre `x86`, `arm64ec` e variantes Lite) |
| **Tema exclusivamente escuro e opacidade** | Menus, diálogos de configuração, pop-ups, tooltips e ícone claros | **Interface escura unificada (sem modo claro)**: barra de título (`DWMWA_USE_IMMERSIVE_DARK_MODE`), menus nativos (`ForceDark`), pop-ups (`MessageBox`/`AfxMessageBox`/`SHMessageBoxCheck`) **desbloqueados e centralizados na janela dona**, **sobreposições com atraso de `1 s`**, auto-fechamento em `3,5 s`, bloqueio ao abrir clique direito e **opacidade independente** (Widget e Barra de Tarefas, `10–100%`, padrão **`90%`**), **`Opacidade do fundo` (`0–100%`)** + **`Fundo transparente`** para qualquer cor via **Direct2D**, seletor de fonte escuro (`CDarkFontDlg`), spinners escuros, **`ThinScroll` azul imediato sem costura de `1 px`**, janela **Licença** escura e aba **Sobre** `v1.1.0` com **30 dicas e sugestões** |
| **Visual, divisórias e títulos** | Bordas brancas de groupbox desalinhadas e letras embaçadas em itens desabilitados | **Linhas de separação discretas (`#464646`)** horizontais e verticais entre seções, **títulos de seção diferenciados em azul (`#60CDFF`)**, **checkboxes/rádios vetoriais GDI+ no estilo Fluent**, texto `ClearType` nítido, **negrito mais nítido** e **espaçamento vertical refinado** em **Métricas Barra de Tarefas** |
| **Correção de sobreposições e ergonomia** | Controles sobrepostos ao redimensionar a janela e ao trocar idioma | **Layout totalmente responsivo** (`AFX_DIALOG_LAYOUT` `59/59` + `PostResizeLayout()`), **`Enter` universal** em checkboxes/listas, **`Alt + Seta`** funcional via `WM_SYSKEYDOWN`, **clique direito preciso** na barra de tarefas, **tooltips nas 4 opções de `Inicialização Automática`** (inclusive desabilitadas pelo UAC, nos 21 idiomas), **`Opções Gerais`** na barra de tarefas abrindo diretamente a aba **Configurações Gerais**, e **`Trocar Ícone` compacto** (~30% menor, sem auto-adaptação claro/escuro, com novas prévias **Windows 11** de **7 ícones** escura e clara) |
| **Métricas, cores e paridade** | Ordem fixa, cores com duplo clique, janelas modais travadas e sem destaque cruzado | **Painel unificado `Opções de Métricas`** (**1 clique direto** nos menus de contexto, sem barra de rolagem): **checkboxes Fluent + bolinha azul `#60CDFF`**, **reordenação** (Barra de Tarefas), **alinhamento matemático de colunas**, **edição inline** (`F2`/duplo clique), **`Abreviar`** (padrão `true`), **`Negrito`** independente, **cores separadas de rótulo e valor** em todas as **16 skins** e Barra de Tarefas, **estúdio de cores escuro (`DarkColorDlg`)**, **botão `Escolher Fonte...`** ao lado de `Restaurar Estado Anterior`, **autoexpansão horizontal**, cartão com **4 dicas azuis** e **re-tradução ao vivo nos 21 idiomas** |
| **Histórico de Tráfego completo** | Tabela básica sem ordenação por tamanho, sem ocultar colunas e Calendário vazio | **Aba Lista** com **barra responsiva em 2 linhas**, ordenação sincronizada (`Data`, `Upload`, `Download`, `Tráfego Total`) + botão **`↓ Recente` / `↑ Antiga`** à direita, **`Mais antigas primeiro`**, menu **`Colunas ▸`** (abre à direita e para cima para exibir/ocultar qualquer coluna, persistido em `hidden_columns`), ações de linha (`Detalhes`, `Copiar`, `Excluir` via clique direito / `Enter` / `Ctrl+C` / `Delete`) e **3 dicas azuis**. **Aba Calendário** com cartão **`Resumo do Mês`** (barra Upload/Download `%`, **Dias ativos**, **Média diária**, **Dia de pico**, **Menor dia**, **Mês anterior**), **`Legenda:`** com contagem real de dias e barra de dica azul |
| **Aplicação automática e backup `.zip`** | Botões `OK`, `Cancelar` e `Aplicar`; sem backup completo agendável | **Salvamento e aplicação automáticos em tempo real** (200 ms em **Opções**; instantâneo nas janelas secundárias) e **gerenciador completo de `Backup...`** em **arquivo único `.zip`** (`backup_DD-MM-YYYY_HH.MM.SS.zip`, compatível com `.env` legado) com `global_cfg.ini`, `history_traffic.dat`, `plugins\` e `skins\`, **Selecionar Backup Manual...**, multisseleção (`Ctrl+Click`, `Shift+Click`, `Ctrl+A`, `Delete`), **menu de clique direito**, **watcher automático + `F5`**, confirmação escura e restauração fiel |
| **21 idiomas independentes** | 18 arquivos com chaves ausentes, abreviações, créditos externos e rótulos chineses | **21 idiomas completos** (**`435/435`** chaves com escopo de seção em paridade exata, incluindo **Português de Portugal**, **Holandês** e **Ucraniano**), nomes nativos, **`Widget`/`Widgets`** e termos principais capitalizados, **`Opacidade das Sobreposições`**, abreviação independente entre **Widget** e **Barra de Tarefas**, **30 dicas e sugestões** em `LocalizedExtras.h`, detecção automática do Windows, troca ao vivo sem reiniciar e fallback `en-US` |
| **Configuração atômica e padrões `V1.1.0`** | Risco de truncamento ou reset de `config.ini` e histórico | Leitura binária sem BOM UTF-8; **gravação atômica** (`.tmp` + `flush()` + `MoveFileExW` `MOVEFILE_WRITE_THROUGH`), backups `.bak`, **recuperação automática** na inicialização, e **novos padrões de fábrica**: **`5/13` métricas na barra de tarefas** (`UP`, `DOWN`, `CPU`, `GPU`, `MEM`, temperaturas desativadas), **Widget Área de Trabalho com todas as `9/9` métricas e 4 ícones visíveis**, **fonte padrão `10`**, Widget no **canto inferior direito (`1,5 cm`)**, `backup_auto_enable = true` |
| **Atualizações independentes** | Gitee, links externos antigos e comparação textual de versão | **Somente GitHub (`Emertels/MetricsMonitor`)** via API de Releases (`/releases/latest`), **`Cache-Control: no-cache`** + `?_=<ticks>` ignorando cache da CDN em verificações manuais, **janela escura (`UpdateDlg.h`)** com **`ThinScroll` azul**, botão quadrado **`Baixar e Atualizar`**, progresso azul em tempo real, relayout automático ao reabrir, opções de fechar/abrir automaticamente e **Forçar atualização** |
| **Estabilidade, menus e logs** | Leituras nulas, divisão por zero, pop-ups repetidos e menus assimétricos | Leituras `Nullable<float>` seguras, proteção contra divisão por zero, guarda na barra de tarefas clássica, **`error.log` UTF-8 em tempo real**, **3.408 comentários padronizados em inglês**, **menus de contexto limpos sem submenu `Outras Funções`** (**`Opções de Métricas`** → **`Trocar Skin`** / **`Gerenciar Plugins`** → **`Opções Gerais`**; itens não-negrito, incluindo **`Detalhes da Conexão`**), **reflow modular de métricas e ícones** nas 16 skins (`Skin 00`/`01` em **`236 px`** / **`206 px`**) |

---

## 🌍 21 idiomas suportados

Todos os **21 idiomas** possuem **435/435 chaves em paridade exata**, exibem seus **nomes nativos no seletor de idioma**, mantêm **`Widget`/`Widgets`** e os termos principais capitalizados, foram revisados de forma independente (sem créditos de tradutores na interface), funcionam com **troca em tempo real sem reiniciar** e são **detectados automaticamente pelo idioma do Windows** na primeira abertura (`en-US` como fallback padrão):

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
- Janela flutuante (**Widget**) personalizável com **16 skins** (`.ini` ou `.xml`, PNG transparente) e margem configurável (`0,5–2,5 cm`, padrão **`1,5 cm`** no canto inferior direito).
- Barra de tarefas integrada com **`5/13` métricas padrão** (`Upload`, `Download`, `CPU`, `GPU`, `Memória`), alinhamento matemático de colunas, gráficos de uso e velocidade, modo Windows 11, **`Opacidade do fundo` (`0–100%`)** e **`Fundo transparente`** via Direct2D.
- **Sobreposições escuras** ao passar o mouse com atraso de **`1 s`**, auto-fechamento em **`3,5 s`**, bloqueio no clique direito e **opacidade independente** para Widget e Barra de Tarefas.
- Personalização individual de cores de rótulo e valor em **clique único** (`IDC_HAND`) com padrões brancos, botão **Restaurar padrão**, **Escolher Fonte...** ao lado de **Restaurar Estado Anterior** e destaque piscante azul `#60CDFF`.
- **Histórico de Tráfego** completo com **Lista** (ordenação sincronizada, **`↓ Recente`**, **`Mais antigas primeiro`**, menu **`Colunas ▸`**, detalhes/cópia/exclusão e toolbar responsiva em 2 linhas) e **Calendário** (**`Resumo do Mês`**, barra Upload/Download, **`Legenda:`** com contagem de dias e dica azul).
- Gerenciador completo de **Backup...** em **Opções → Configurações Gerais → Outras Opções** (arquivo único `backup_DD-MM-YYYY_HH.MM.SS.zip` em `config-backup\`, compatível com `.env` legado, **Selecionar Backup Manual...**, multisseleção, menu de clique direito, watcher automático + `F5`, agendamento, escopo por janela, `global_cfg.ini`, `history_traffic.dat`, plugins e skins).
- Seletor compacto **`Trocar Ícone`** com prévias atualizadas **Windows 11** (escura e clara, **7 ícones** incluindo microfone).
- Sistema de plugins (`plugins\*.dll`) e **Outras Opções** em 2 linhas (`Backup`, `Restaurar Padrões de Fábrica` / `Detalhes da Conexão`, `Histórico de Tráfego`, `Trocar Ícone`, `Gerenciar Plugins`).
- Modo portátil ativo por padrão (`global_cfg.ini` criado automaticamente com `portable_mode = true`), com restauração segura de fábrica (backup automático em `config-backup\`).

---

## 🚀 Uso rápido

1. Baixe `MetricsMonitor-V1.1.0-x64-Portable.zip` na página de [Releases](https://github.com/Emertels/MetricsMonitor/releases/latest).
2. Extraia para uma pasta gravável de sua preferência e execute `MetricsMonitor.exe`.
3. O idioma do Windows é reconhecido automaticamente na primeira abertura e pode ser alternado ao vivo em **Opções → Configurações Gerais → Idioma** sem reiniciar.
4. Clique com o botão direito no **Widget**, na **barra de tarefas** ou no ícone da bandeja para acessar **`Opções de Métricas`**, **`Trocar Skin`**, **`Histórico de Tráfego`**, **`Detalhes da Conexão`** ou **`Opções Gerais`**.

> **Nota sobre monitoramento de hardware:** os sensores (**CPU, GPU, Disco e Placa-mãe**) já vêm habilitados em **Monitoramento de Hardware** usando a biblioteca embutida `LibreHardwareMonitor 0.9.6.0` (zero drivers legados bloqueados pelo Defender). Por padrão, o **Widget Área de Trabalho** exibe todas as **`9/9` métricas e ícones de temperatura**, enquanto a **barra de tarefas** inicia com **`5/13` métricas principais** (`UP`, `DOWN`, `CPU`, `GPU`, `MEM`) — ajuste qualquer item quando desejar em **`Opções de Métricas`**.

---

## 📦 Estrutura do pacote portátil (`MetricsMonitor-V1.1.0-x64-Portable.zip`)

Pacote limpo com **85 arquivos** (sem `config.ini`, histórico ou backups de usuário):

```text
MetricsMonitor/
├── MetricsMonitor.exe
├── OpenHardwareMonitorApi.dll
├── LibreHardwareMonitorLib.dll (+ 8 DLLs de runtime)
├── LICENSE                     # Licença Anti 996
├── language/                   # 21 idiomas (.ini, 435/435 chaves em paridade exata)
└── skins/                      # 16 skins padronizadas em inglês (52 arquivos, Skin 00..Skin 15)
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

Em respeito à licença original, este repositório dá **continuidade independente** ao projeto a partir da versão **`V1.86`** do `TrafficMonitor` — agora renomeado para **MetricsMonitor** (por monitorar não apenas rede, mas também CPU, GPU, memória, disco, porcentagens, clocks e temperaturas) e lançado com centenas de melhorias (tema exclusivamente escuro, transparência Direct2D, linhas divisórias e títulos em azul, fim de sobreposições, salvamento automático sem reinício, Histórico de Tráfego completo, eliminação do falso positivo no Windows Defender, 21 idiomas revisados e atualizador exclusivo via GitHub Releases).

*(Aviso: domínios externos de terceiros não têm qualquer relação com este repositório. Baixe sempre apenas pelas [Releases oficiais de Emertels/MetricsMonitor](https://github.com/Emertels/MetricsMonitor/releases/latest).)*
