**Português (Brasil) | [English](./Help_en-us.md)**

# Perguntas frequentes — MetricsMonitor V1.1.0

Se encontrar um problema que não esteja listado aqui, abra uma issue em [github.com/Emertels/MetricsMonitor/issues](https://github.com/Emertels/MetricsMonitor/issues).

---

### 1. Por que o Windows Defender não bloqueia mais a versão normal?
Versões anteriores da base `V1.86` usavam o `LibreHardwareMonitorLib.dll` `0.9.4.0`, que embutia os drivers legados `WinRing0` e `InpOut` (`CVE-2020-14979`). No **MetricsMonitor V1.1.0**, a biblioteca foi atualizada para **`0.9.6.0`**, removendo completamente esses drivers embutidos e eliminando o falso positivo no Windows Defender. Rede, CPU, RAM, GPU e disco funcionam sem driver adicional; para sensores de baixo nível (CPU/placa-mãe via MSR/SuperIO), instale opcionalmente o driver assinado **PawnIO**.

### 2. Como exibir ou ocultar CPU, memória, GPU, disco e temperaturas?
- **Por padrão (`V1.1.0`):** a barra de tarefas exibe **5 métricas principais** (`Upload`, `Download`, `CPU`, `GPU` e `Memória`, temperaturas ocultas por padrão), enquanto o **Widget Área de Trabalho** exibe **todas as `9/9` informações** (incluindo as 4 temperaturas e ícones), com fonte padrão tamanho **`10`** e Widget no canto inferior direito com margem de **`1,5 cm`**.
- **Widget Área de Trabalho e Barra de Tarefas:** clique com o botão direito e abra **`Opções de Métricas`** (acesso direto em **1 clique**, sem submenu intermediário). Marque/desmarque itens com a caixinha, duplo clique na linha ou pressionando **`Enter`** no item selecionado, reordene com **`Alt + Seta`** (ou pelos botões), edite rótulos com duplo clique/`F2` e personalize cores separadas de rótulo e valor.
- **Sensores de hardware:** abra **Opções → Configurações Gerais → Monitoramento de Hardware** e confira se CPU, GPU, Disco e Placa-mãe estão marcados (todos vêm habilitados por padrão para que as temperaturas possam ser ativadas quando desejar).

### 3. Como funcionam o tema escuro e a transparência/opacidade?
- O MetricsMonitor **V1.1.0** adota **tema exclusivamente escuro** em todas as janelas, menus, diálogos e tooltips (não há modo claro nem adaptação automática claro/escuro do ícone da bandeja).
- **Opacidade do fundo (Barra de Tarefas):** em **Opções → Métricas Barra de Tarefas**, o controle **`Opacidade do fundo`** (`0%–100%`) e **`Fundo transparente`** funcionam com **qualquer cor selecionada** via **Direct2D** (as letras preservam exatamente a cor escolhida para cada métrica ou texto).
- **Opacidade das Sobreposições (independente):** há controles separados para **Widget** e **Barra de Tarefas** (`10%–100%`, padrão **`90%`**), ajustáveis nas respectivas abas de **Opções** e nos menus de contexto. As sobreposições ao passar o mouse têm **atraso de `1 s`** (com auto-fechamento em `3,5 s`) e são bloqueadas ao abrir o menu de contexto com o botão direito para evitar sobreposição visual.

### 4. Preciso reiniciar o programa ao trocar o idioma ou salvar opções?
Não. Todas as opções são **salvas automaticamente** (indicador verde `Configurações salvas automaticamente` no rodapé de **Opções**) e a troca de idioma acontece **em tempo real** em todas as abas, menus de contexto, dica da bandeja, janelas secundárias e rótulos do Widget e da barra de tarefas.

### 5. Como funciona o idioma automático na primeira abertura?
Com `language = ` vazio (**Seguir o sistema**), o programa lê `GetUserDefaultUILanguage()` do Windows e seleciona automaticamente o `.ini` correspondente em `language\` (**21 idiomas** incluídos com nomes nativos — incluindo **Português (Brasil)**, **Português (Portugal)**, **Holandês** e **Ucraniano** — todos com **`435/435`** chaves em paridade exata, termos principais capitalizados e fallback em `en-US`).

### 6. Como funcionam os botões Minimizar e Fechar (`×`) da janela Opções?
- **Minimizar (`-`):** minimiza a janela **Opções** normalmente para a barra de tarefas do Windows.
- **Fechar (`×`):** configurável em **Opções → Configurações Gerais → Botão fechar (`×`)**. O padrão é **Minimizar para a bandeja do sistema** (fecha **Opções** mantendo o monitoramento ativo no ícone da bandeja), mas você também pode mudar para **Fechar e sair do programa**.
- **Atalho de menu:** clicar em **Opções Gerais** pelo menu de contexto da barra de tarefas abre diretamente a aba **Configurações Gerais**.

### 7. No Windows 11, a barra de tarefas sobrepõe os Widgets ou o ícone à esquerda fica cinza
- Para evitar sobrepor os Widgets à direita: abra **Opções → Métricas Barra de Tarefas → Configurações do Windows 11** e marque **Evitar sobrepor Widgets da direita**.
- A opção **Exibir à esquerda da barra de tarefas** só fica disponível quando os ícones da barra de tarefas do Windows 11 estão **centralizados**.

### 8. Por que a opção `Registro` fica desabilitada em `Inicialização Automática`?
Na compilação completa com monitoramento de temperatura (sensores de hardware via `LibreHardwareMonitor`), o Windows bloqueia a execução silenciosa elevada através da chave **`Registro`** quando o **UAC (Controle de Conta de Usuário)** está ativo. Por isso, o MetricsMonitor desabilita propositalmente **`Registro`** e força o uso do **`Agendador de Tarefas (requer permissão de administrador)`** para garantir a inicialização confiável com o Windows.
- Passe o mouse sobre qualquer uma das **4 opções** de **Inicialização Automática** (**Iniciar com o Windows**, **Redefinir inicialização**, **Registro** e **Agendador de Tarefas**) para ler a explicação detalhada — as dicas funcionam **inclusive quando o controle estiver desabilitado**.

### 9. Como usar os recursos do Histórico de Tráfego (Lista e Calendário)?
Abra pelo menu de contexto (**Histórico de Tráfego**) ou por **Opções → Configurações Gerais → Outras Opções**.
- **Aba Lista:**
  - **Ordenação clara:** o seletor **`Ordenar por:`** e os títulos das colunas (`Data`, `Upload`, `Download`, `Tráfego Total`) controlam a mesma ordenação; o botão **`↓ Recente` / `↑ Antiga`** à direita inverte rapidamente a direção (`Gráfico` não é ordenável).
  - **Mais antigas primeiro:** a caixa no canto inferior esquerdo define apenas a ordem inicial por data ao abrir a janela (desmarcada = mais recentes no topo).
  - **Exibir/ocultar colunas:** clique em **`Colunas ▸`** (o menu abre à direita e para cima) ou clique com o botão direito no cabeçalho para ocultar/mostrar qualquer coluna (ao menos 1 permanece visível).
  - **Ações por linha:** clique com o botão direito em uma linha (ou use **`Enter`**, **`Ctrl+C`** ou **`Delete`**) para ver detalhes, copiar ou excluir registros.
  - **Layout responsivo:** em janelas mais estreitas, a barra de ferramentas se reorganiza automaticamente em 2 linhas sem cortar a escala logarítmica.
- **Aba Calendário:**
  - Exibe o cartão **`Resumo do Mês`** (barra proporcional de **Upload/Download**, **Dias ativos**, **Média diária**, **Dia de pico**, **Menor dia** e variação em relação ao **Mês anterior**), o cartão **`Legenda:`** com **contagem real de dias por faixa**, e uma barra de dica azul na base. Passe o mouse sobre um dia para ver detalhes e use **`←`/`→`** ou a roda do mouse para trocar de mês.
- **Unidade de cálculo (`TB` / `TiB`):** os valores exibidos usam base binária **`1024`** (`1 GB = 1024 MB`, `1 TB = 1024 GB`), portanto volumes rotulados como `TB` representam tecnicamente `TiB` (padrão herdado do Windows/Explorer).

### 10. Como evitar que minhas configurações resetem, fazer backup `.zip` e restaurar padrões?
O **MetricsMonitor** mantém **Salvar na pasta do programa** como opção principal e padrão (acima de **Salvar na pasta AppData**), grava `config.ini` e `history_traffic.dat` de forma atômica (`.tmp` + `flush` + substituição segura), protege backups `.bak` e recupera `config.ini` automaticamente em caso de corrupção.
- **Backup completo (`.zip`):** em **Opções → Configurações Gerais → Outras Opções → Backup...**, gere backups agendados ou manuais em arquivo único `.zip` (`config.ini`, `global_cfg.ini`, `history_traffic.dat`, `plugins\` e `skins\`).
- **Restaurar padrões de fábrica:** na mesma seção, restaura os padrões da **V1.1.0** (Barra de Tarefas com `5/13`: `UP`, `DOWN`, `CPU`, `GPU`, `MEM`; **Widget com todas as `9/9` informações e ícones visíveis**; fonte **`10`**, Widget no canto inferior direito a **`1,5 cm`**) e salva antes um backup automático com data e hora em `config-backup\`.

### 11. Como usar skins, plugins e trocar o ícone da bandeja?
- **Skins:** copie a pasta da skin para `skins\` (mesmo nível do `MetricsMonitor.exe`) e selecione diretamente em **`Trocar Skin`** no menu de contexto do Widget ou em **Opções → Widget Área de Trabalho**. Veja detalhes em [TutorialDeSkins.md](./TutorialDeSkins.md).
- **Plugins:** coloque as DLLs do plugin na pasta `plugins\` e gerencie diretamente em **`Gerenciar Plugins`** no menu de contexto ou em **Opções → Configurações Gerais → Outras Opções**.
- **Trocar Ícone:** acesse pelo menu de contexto da barra de tarefas ou em **Opções → Configurações Gerais → Outras Opções**. A janela compacta exibe prévias atualizadas em estilo **Windows 11** (escura e clara, com **7 ícones** incluindo microfone) para escolha manual do ícone da bandeja.

### 12. O que fazer se o programa travar ou fechar inesperadamente?
1. Reinicie e desative temporariamente os itens em **Opções → Configurações Gerais → Monitoramento de Hardware**.
2. Se persistir, desative os plugins em **Gerenciar Plugins** (ou remova temporariamente as DLLs da pasta `plugins\`).
3. Caso continue, abra uma issue em [github.com/Emertels/MetricsMonitor/issues](https://github.com/Emertels/MetricsMonitor/issues) anexando o `error.log` (se existir) e os detalhes da mensagem de erro.

### 13. Como verificar atualizações?
O MetricsMonitor consulta diretamente a API de Releases de [Emertels/MetricsMonitor](https://github.com/Emertels/MetricsMonitor/releases) usando comparação numérica semântica (`SemVer`), enviando cabeçalhos `no-cache` e parâmetro único para ignorar o cache da CDN do GitHub em verificações manuais. Clique em **Verificar agora** em **Opções → Configurações Gerais** ou em **Ajuda → Verificar Atualizações**. O atualizador escuro conta com barra de rolagem azul, botão quadrado **`Baixar e Atualizar`** e opção **Forçar atualização**.

### 14. Por que a GPU mostra temperatura, mas CPU/placa-mãe/disco podem exibir `-- °C`?
A GPU pode ser lida em modo usuário (NVAPI/D3DKMT). Já os sensores de baixo nível de CPU e placa-mãe (MSR/SuperIO) exigem o driver assinado opcional **PawnIO** (instalado separadamente), pois o `LibreHardwareMonitorLib.dll 0.9.6.0` removeu os drivers legados `WinRing0`/`InpOut` que causavam falso positivo no Windows Defender. Confira também se a opção **Disco** está marcada em **Opções → Configurações Gerais → Monitoramento de Hardware**.

### 15. Onde consultar o changelog completo?
Consulte [CHANGELOG.md](./CHANGELOG.md) (Português) ou [CHANGELOG_en-us.md](./CHANGELOG_en-us.md) (Inglês) na raiz do repositório.
