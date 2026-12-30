**Português (Brasil) | [English](./Help_en-us.md)**

# Perguntas frequentes — MetricsMonitor V1.0.0

Se encontrar um problema que não esteja listado aqui, abra uma issue em [github.com/Emertels/MetricsMonitor/issues](https://github.com/Emertels/MetricsMonitor/issues).

---

### 1. Por que o Windows Defender não bloqueia mais a versão normal?
Versões anteriores da base `V1.86` usavam o `LibreHardwareMonitorLib.dll` `0.9.4.0`, que embutia os drivers legados `WinRing0` e `InpOut` (`CVE-2020-14979`). Na **V1.0.0**, a biblioteca foi atualizada para **`0.9.6.0`**, removendo completamente esses drivers embutidos e eliminando o falso positivo no Windows Defender. GPU e disco funcionam sem driver adicional; para sensores de kernel (CPU/placa-mãe via MSR/SuperIO), instale opcionalmente o driver assinado PawnIO.

### 2. Como exibir uso de CPU, memória, GPU e temperaturas?
- **Janela flutuante:** clique com o botão direito e marque **Mostrar Mais Informações**.
- **Barra de tarefas:** clique com o botão direito na barra de tarefas do MetricsMonitor → **Configurações de Exibição** e marque os itens desejados.
- **Temperaturas / GPU:** abra **Opções → Configurações Gerais → Monitoramento de Hardware** e ative os sensores desejados (CPU, GPU, Disco, Placa-mãe).

### 3. Preciso reiniciar o programa ao trocar o idioma ou salvar opções?
Não. Na **V1.0.0**, todas as opções são **salvas automaticamente** (indicador verde `Configurações salvas automaticamente` no rodapé de **Opções**) e a troca de idioma acontece **em tempo real** em todas as abas, menus de contexto, dica da bandeja e rótulos da janela flutuante.

### 4. Como funciona o idioma automático na primeira abertura?
Com `language = ` vazio (**Seguir o sistema**), o programa lê `GetUserDefaultUILanguage()` do Windows e seleciona automaticamente o `.ini` correspondente em `language\` (**21 idiomas** incluídos com nomes nativos — incluindo **Português (Brasil)**, **Português (Portugal)**, **Holandês** e **Ucraniano** — com fallback por idioma principal e base em `en-US`).

### 5. Como funcionam os botões Minimizar e Fechar (`×`) da janela Opções?
- **Minimizar (`-`):** minimiza a janela **Opções** normalmente para a barra de tarefas do Windows.
- **Fechar (`×`):** configurável em **Opções → Configurações Gerais → Botão fechar (`×`)**. O padrão é **Minimizar para a bandeja do sistema** (fecha **Opções** mantendo o monitoramento ativo no ícone da bandeja), mas você também pode mudar para **Fechar e sair do programa**.

### 5. No Windows 11, a barra de tarefas sobrepõe os Widgets ou o ícone à esquerda fica cinza
- Para evitar sobrepor os Widgets à direita: abra **Opções → Barra de Tarefas → Configurações do Windows 11** e marque **Evitar sobrepor widgets da direita**.
- A opção **Exibir à esquerda da barra de tarefas** só fica disponível quando os ícones da barra de tarefas do Windows 11 estão **centralizados**.

### 6. Como evitar que minhas configurações resetem e como restaurar padrões?
A **V1.0.0** mantém **Salvar na pasta do programa** como opção principal e padrão (acima de **Salvar na pasta AppData**), grava `config.ini` e `history_traffic.dat` de forma atômica (`.tmp` + `flush` + substituição segura), protege backups `.bak` e recupera `config.ini` automaticamente em caso de corrupção. Se desejar começar do zero, clique em **Restaurar padrões de fábrica...** em **Opções → Configurações Gerais** — um backup com data e hora será salvo automaticamente na pasta `config-backup\` antes da restauração.

### 7. Como usar skins e plugins?
- **Skins:** copie a pasta da skin para `skins\` (mesmo nível do `MetricsMonitor.exe`) e selecione em **Outras Funções → Trocar Skin**. Veja detalhes em [TutorialDeSkins.md](./TutorialDeSkins.md).
- **Plugins:** coloque as DLLs do plugin na pasta `plugins\` e gerencie em **Outras Funções → Gerenciar Plugins**.

### 8. O que fazer se o programa travar ou fechar inesperadamente?
1. Reinicie e desative os itens em **Opções → Configurações Gerais → Monitoramento de Hardware**.
2. Se persistir, desative os plugins em **Gerenciar Plugins** (ou remova temporariamente as DLLs da pasta `plugins\`).
3. Caso continue, abra uma issue em [github.com/Emertels/MetricsMonitor/issues](https://github.com/Emertels/MetricsMonitor/issues) anexando o `error.log` (se existir) e os detalhes da mensagem de erro.

### 9. Como verificar atualizações?
O MetricsMonitor consulta diretamente a API de Releases de [Emertels/MetricsMonitor](https://github.com/Emertels/MetricsMonitor/releases) usando comparação numérica semântica (`SemVer`). Clique em **Verificar agora** em **Opções → Configurações Gerais** ou em **Ajuda → Verificar Atualizações**.

### 10. Por que a GPU mostra temperatura, mas CPU/placa-mãe/disco podem exibir `-- °C`?
A GPU pode ser lida em modo usuário (NVAPI/D3DKMT). Já os sensores de baixo nível de CPU e placa-mãe (MSR/SuperIO) exigem o driver assinado opcional **PawnIO** (instalado separadamente), pois o `LibreHardwareMonitorLib.dll 0.9.6.0` removeu os drivers legados `WinRing0`/`InpOut` que causavam falso positivo no Windows Defender. Confira também se a opção **Disco** está marcada em **Opções → Configurações Gerais → Monitoramento de Hardware**.

### 11. Onde consultar o changelog completo?
Consulte [CHANGELOG.md](./CHANGELOG.md) (Português) ou [CHANGELOG_en-us.md](./CHANGELOG_en-us.md) (Inglês) na raiz do repositório.
