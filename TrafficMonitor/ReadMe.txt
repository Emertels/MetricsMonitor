================================================================================
    BIBLIOTECA MICROSOFT FOUNDATION CLASS : visão geral do projeto TrafficMonitor
===============================================================================

O Assistente de Aplicativo criou este aplicativo TrafficMonitor para você. Este aplicativo não só demonstra o uso básico das Microsoft Foundation Classes, como também pode servir de ponto de partida para escrever o seu aplicativo.

Este arquivo resume o conteúdo de cada arquivo que compõe o aplicativo TrafficMonitor.

TrafficMonitor.vcxproj
    Este é o arquivo de projeto principal de um projeto VC++ gerado pelo Assistente de Aplicativo. Ele contém informações sobre a versão do Visual C++ que gerou o arquivo, além de informações sobre as plataformas, configurações e recursos de projeto selecionados no Assistente de Aplicativo.

TrafficMonitor.vcxproj.filters
    Este é o arquivo de filtros de um projeto VC++ gerado pelo Assistente de Aplicativo. Ele contém informações sobre a associação entre os arquivos do projeto e os filtros. No IDE, essa associação é usada para mostrar, agrupados sob um nó específico, os arquivos com extensões semelhantes. Por exemplo, arquivos “.cpp” ficam associados ao filtro “Arquivos de origem”.

TrafficMonitor.h
    Este é o arquivo de cabeçalho principal do aplicativo.
    Ele inclui outros cabeçalhos específicos do projeto (incluindo Resource.h) e declara a classe de aplicativo CTrafficMonitorApp.

TrafficMonitor.cpp
    Este é o arquivo-fonte principal do aplicativo, que contém a classe CTrafficMonitorApp.

TrafficMonitor.rc
    Esta é a lista de todos os recursos do Microsoft Windows usados pelo programa. Inclui ícones, bitmaps e cursores armazenados no subdiretório RES. Este arquivo pode ser editado diretamente no Microsoft Visual C++. Os recursos do projeto estão contidos em 2052.

res\TrafficMonitor.ico
    Este é o arquivo de ícone usado como ícone do aplicativo. O ícone está incluído no arquivo de recursos principal TrafficMonitor.rc.

res\TrafficMonitor.rc2
    Este arquivo contém recursos que não são editados no Microsoft Visual C++. Coloque neste arquivo todos os recursos que não podem ser editados pelo editor de recursos.


/////////////////////////////////////////////////////////////////////////////

O Assistente de Aplicativo cria uma classe de caixa de diálogo:

TrafficMonitorDlg.h, TrafficMonitorDlg.cpp - caixa de diálogo
    Estes arquivos contêm a classe CTrafficMonitorDlg. Essa classe define o comportamento da caixa de diálogo principal do aplicativo. O modelo da caixa de diálogo está em TrafficMonitor.rc, arquivo que pode ser editado no Microsoft Visual C++.

/////////////////////////////////////////////////////////////////////////////

Outros recursos:

Controles ActiveX
    O aplicativo inclui suporte ao uso de controles ActiveX.

/////////////////////////////////////////////////////////////////////////////

Outros arquivos padrão:

StdAfx.h, StdAfx.cpp
    Estes arquivos são usados para gerar o arquivo de cabeçalho pré-compilado (PCH) chamado TrafficMonitor.pch e o arquivo de tipo pré-compilado chamado StdAfx.obj.

Resource.h
    Este é o arquivo de cabeçalho padrão, usado para definir novos IDs de recurso. O Microsoft Visual C++ lê e atualiza este arquivo.

TrafficMonitor.manifest
	O Windows XP usa arquivos de manifesto do aplicativo para descrever as dependências do aplicativo em relação a assemblies lado a lado de versões específicas. O carregador usa essas informações para carregar o assembly correspondente a partir do cache de assemblies e protegê-lo contra acesso pelo aplicativo. O manifesto do aplicativo pode ser incluído para redistribuição como um arquivo .manifest externo instalado na mesma pasta do executável do aplicativo, ou pode ser incluído no executável como um recurso.
/////////////////////////////////////////////////////////////////////////////

Outras observações:

O Assistente de Aplicativo usa “TODO:” para indicar as partes do código-fonte que devem ser adicionadas ou personalizadas.

Se o aplicativo usar MFC de uma DLL compartilhada, será necessário redistribuir as DLLs do MFC. Se o idioma usado pelo aplicativo for diferente da localidade do sistema operacional, também será necessário redistribuir os recursos localizados correspondentes mfc110XXX.DLL.
Para mais informações sobre esses tópicos, consulte a seção sobre redistribuição de aplicativos Visual C++ na documentação do MSDN.

/////////////////////////////////////////////////////////////////////////////
