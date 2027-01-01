#pragma once
#include <string>
#include <vector>
#include <map>
#include <set>
#include <fstream>
#include <cwctype>
#include <afxstr.h>
#include "MetricsMonitor.h"
#include "DisplayItem.h"

namespace LocalizedExtras
{
    inline std::wstring CurrentBcp47()
    {
        return theApp.m_str_table.GetLanguageInfo().bcp_47;
    }

    inline CString GetCuratorCredit(bool fullForm)
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR")
            return fullForm ? L"Curadoria e melhorias: Emerson Teles (@Emertels)" : L"Curadoria: Emerson Teles (@Emertels)";
        if (bcp == L"pt-PT")
            return fullForm ? L"Curadoria e melhorias: Emerson Teles (@Emertels)" : L"Curadoria: Emerson Teles (@Emertels)";
        if (bcp.rfind(L"es", 0) == 0)
            return fullForm ? L"Curaduría y mejoras: Emerson Teles (@Emertels)" : L"Curaduría: Emerson Teles (@Emertels)";
        if (bcp.rfind(L"fr", 0) == 0)
            return fullForm ? L"Curation et améliorations : Emerson Teles (@Emertels)" : L"Curation : Emerson Teles (@Emertels)";
        if (bcp.rfind(L"de", 0) == 0)
            return fullForm ? L"Kuration und Verbesserungen: Emerson Teles (@Emertels)" : L"Kuration: Emerson Teles (@Emertels)";
        if (bcp.rfind(L"it", 0) == 0)
            return fullForm ? L"Cura e miglioramenti: Emerson Teles (@Emertels)" : L"Cura: Emerson Teles (@Emertels)";
        if (bcp.rfind(L"nl", 0) == 0)
            return fullForm ? L"Curatie en verbeteringen: Emerson Teles (@Emertels)" : L"Curatie: Emerson Teles (@Emertels)";
        if (bcp.rfind(L"ru", 0) == 0)
            return fullForm ? L"Кураторство и улучшения: Emerson Teles (@Emertels)" : L"Кураторство: Emerson Teles (@Emertels)";
        if (bcp.rfind(L"uk", 0) == 0)
            return fullForm ? L"Кураторство та покращення: Emerson Teles (@Emertels)" : L"Кураторство: Emerson Teles (@Emertels)";
        if (bcp.rfind(L"pl", 0) == 0)
            return fullForm ? L"Kuratorstwo i ulepszenia: Emerson Teles (@Emertels)" : L"Kuratorstwo: Emerson Teles (@Emertels)";
        if (bcp.rfind(L"tr", 0) == 0)
            return fullForm ? L"Küratörlük ve iyileştirmeler: Emerson Teles (@Emertels)" : L"Küratörlük: Emerson Teles (@Emertels)";
        if (bcp.rfind(L"hu", 0) == 0)
            return fullForm ? L"Gondozás és fejlesztések: Emerson Teles (@Emertels)" : L"Gondozás: Emerson Teles (@Emertels)";
        if (bcp.rfind(L"sl", 0) == 0)
            return fullForm ? L"Urejanje in izboljšave: Emerson Teles (@Emertels)" : L"Urejanje: Emerson Teles (@Emertels)";
        if (bcp.rfind(L"he", 0) == 0)
            return fullForm ? L"אוצרות ושיפורים: Emerson Teles (@Emertels)" : L"אוצרות: Emerson Teles (@Emertels)";
        if (bcp.rfind(L"vi", 0) == 0)
            return fullForm ? L"Biên tập và cải tiến: Emerson Teles (@Emertels)" : L"Biên tập: Emerson Teles (@Emertels)";
        if (bcp.rfind(L"ja", 0) == 0)
            return fullForm ? L"監修および改善: Emerson Teles (@Emertels)" : L"監修: Emerson Teles (@Emertels)";
        if (bcp.rfind(L"ko", 0) == 0)
            return fullForm ? L"큐레이션 및 개선: Emerson Teles (@Emertels)" : L"큐레이션: Emerson Teles (@Emertels)";
        if (bcp == L"zh-CN")
            return fullForm ? L"维护与改进：Emerson Teles (@Emertels)" : L"维护：Emerson Teles (@Emertels)";
        if (bcp == L"zh-TW")
            return fullForm ? L"維護與改進：Emerson Teles (@Emertels)" : L"維護：Emerson Teles (@Emertels)";
        return fullForm ? L"Curated and enhanced by: Emerson Teles (@Emertels)" : L"Curated by: Emerson Teles (@Emertels)";
    }

    inline CString GetQuickTipsHeader()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR") return L"Dicas e Sugestões";
        if (bcp == L"pt-PT") return L"Dicas e Sugestões";
        if (bcp.rfind(L"es", 0) == 0) return L"Consejos y Sugerencias";
        if (bcp.rfind(L"fr", 0) == 0) return L"Astuces et Suggestions";
        if (bcp.rfind(L"de", 0) == 0) return L"Tipps und Vorschläge";
        if (bcp.rfind(L"it", 0) == 0) return L"Consigli e Suggerimenti";
        if (bcp.rfind(L"nl", 0) == 0) return L"Tips en Suggesties";
        if (bcp.rfind(L"ru", 0) == 0) return L"Советы и Предложения";
        if (bcp.rfind(L"uk", 0) == 0) return L"Поради та Пропозиції";
        if (bcp.rfind(L"pl", 0) == 0) return L"Wskazówki i Sugestie";
        if (bcp.rfind(L"tr", 0) == 0) return L"İpuçları ve Öneriler";
        if (bcp.rfind(L"hu", 0) == 0) return L"Tippek és Javaslatok";
        if (bcp.rfind(L"sl", 0) == 0) return L"Nasveti in Predlogi";
        if (bcp.rfind(L"he", 0) == 0) return L"טיפים והצעות";
        if (bcp.rfind(L"vi", 0) == 0) return L"Mẹo và Gợi Ý";
        if (bcp.rfind(L"ja", 0) == 0) return L"ヒントと提案";
        if (bcp.rfind(L"ko", 0) == 0) return L"팁 및 제안";
        if (bcp == L"zh-CN") return L"提示与建议";
        if (bcp == L"zh-TW") return L"提示與建議";
        return L"Tips and Suggestions";
    }

    inline CString GetQuickTipsBody()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR")
            return L"\u2022 Clique com o botão direito no Widget ou na bandeja para abrir Opções, Skins, Histórico e Detalhes.\r\n"
                   L"\u2022 Todas as alterações e os 21 idiomas são salvos e aplicados em tempo real, sem reiniciar.\r\n"
                   L"\u2022 Arraste o Widget livremente ou use Travar posição do Widget e Ignorar cliques do mouse.\r\n"
                   L"\u2022 Ajuste a Opacidade do Widget (10%–100%) e restaure a posição no canto em Widget Área de Trabalho.\r\n"
                   L"\u2022 Ative Mostrar mais informações e Abreviar nomes das métricas direto na aba Widget Área de Trabalho.\r\n"
                   L"\u2022 Escolha Canto padrão e Margem (0,5–2,5 cm; padrão 1,5 cm) em Widget Área de Trabalho → Outras Funções.\r\n"
                   L"\u2022 Use o seletor de fonte escuro nativo: até 50 no Widget (escala automática) e até 15 na Barra de Tarefas.\r\n"
                   L"\u2022 Em Opções de Métricas, clique na caixa, dê dois cliques no nome ou pressione Enter no nome para marcar.\r\n"
                   L"\u2022 Dê dois cliques no valor (ou F2) para renomear; use Abreviar, Negrito, Mover para Cima/Baixo ou Alt+Seta.\r\n"
                   L"\u2022 Clique em uma cor para editar com prévia em tempo real e 3 piscadas da cor vizinha.\r\n"
                   L"\u2022 Restaurar Padrão recupera as cores originais da skin; Restaurar Estado Anterior desfaz a restauração.\r\n"
                   L"\u2022 Passe o mouse sobre opções, Widget ou ícone da bandeja para ver tooltips escuros em tempo real.\r\n"
                   L"\u2022 Em Trocar Skin, alterne automaticamente pelo tema do Windows ou pelo horário desejado.\r\n"
                   L"\u2022 Crie ou adicione temas personalizados (.ini / .xml) dentro da pasta skins\\.\r\n"
                   L"\u2022 O seletor Idiomas: fica no topo de Configurações Gerais → Configurações do Aplicativo.\r\n"
                   L"\u2022 Minimizar (-) envia Opções para a barra de tarefas; o botão Fechar (×) é configurável em Outras Opções.\r\n"
                   L"\u2022 As abas e listas usam barras de rolagem finas azuis para aproveitar melhor o espaço visual.\r\n"
                   L"\u2022 Mensagens de Notificação ficam acima de Outras Opções em Configurações Gerais (com alertas por limite).\r\n"
                   L"\u2022 Salvar na pasta do programa é o padrão portátil, com gravação atômica e recuperação automática (.bak).\r\n"
                   L"\u2022 Backup (padrão: 7 dias, 12:00, máx. 10) salva tudo em .zip (backup.env + skins/plugins/ordem) com restauração seletiva.\r\n"
                   L"\u2022 O atualizador baixa direto do GitHub com barra azul %, valida SHA-256 e fecha/substitui os arquivos sozinho.\r\n"
                   L"\u2022 Mesmo atualizado, você pode marcar Forçar atualização para reinstalar o programa preservando seus dados.\r\n"
                   L"\u2022 Use Selecionar Conexões de Rede para monitorar apenas o adaptador ativo (Wi-Fi ou cabo).\r\n"
                   L"\u2022 Configure o clique duplo no Widget ou barra (Detalhes, Histórico, Gerenciador ou app próprio).\r\n"
                   L"\u2022 Em Métricas Barra de Tarefas, ative Organização horizontal, Alinhar valores ou Gráfico de uso.\r\n"
                   L"\u2022 A renderização Direct2D exige Fundo transparente ativo e cor automática de fundo desmarcada.\r\n"
                   L"\u2022 Consulte consumo diário/mensal em Histórico de Tráfego e IPs/taxas em Detalhes da Conexão.\r\n"
                   L"\u2022 Alterne entre Byte/bit, Modo compacto e espaço entre valor/unidade em Configurações de Unidade.\r\n"
                   L"\u2022 Adicione plugins (.dll) em plugins\\; suas configurações entram automaticamente no backup.\r\n"
                   L"\u2022 Sensores usam LibreHardwareMonitor 0.9.6.0; o driver assinado opcional PawnIO amplia leitura de CPU/placa-mãe.";
        if (bcp == L"pt-PT")
            return L"\u2022 Clique com o botão direito no Widget ou na área de notificação para abrir Opções, Temas, Histórico e Detalhes.\r\n"
                   L"\u2022 Todas as definições e os 21 idiomas são guardados e aplicados em tempo real, sem reiniciar.\r\n"
                   L"\u2022 Arraste o Widget livremente ou ative Travar posição do Widget e Ignorar cliques do rato.\r\n"
                   L"\u2022 Ajuste a Opacidade do Widget (10%–100%) e reponha a posição no canto em Widget Ambiente de Trabalho.\r\n"
                   L"\u2022 Ative Mostrar mais informações e Abreviar nomes das métricas no separador Widget Ambiente de Trabalho.\r\n"
                   L"\u2022 Escolha Canto padrão e Margem (0,5–2,5 cm; predefinição 1,5 cm) em Outras Funções do Widget.\r\n"
                   L"\u2022 Utilize o seletor de tipo de letra escuro nativo: até 50 no Widget (escala automática) e até 15 na Barra.\r\n"
                   L"\u2022 Em Opções de Métricas, clique na caixa, dê dois cliques no nome ou prima Enter no nome para marcar.\r\n"
                   L"\u2022 Dê dois cliques no valor (ou F2) para renomear; use Abreviar, Negrito, Mover para Cima/Baixo ou Alt+Seta.\r\n"
                   L"\u2022 Clique numa cor para editar com pré-visualização em tempo real e 3 piscadas da cor vizinha.\r\n"
                   L"\u2022 Repor Predefinição recupera as cores originais do tema; Repor Estado Anterior desfaz a reposição.\r\n"
                   L"\u2022 Passe o rato sobre opções, Widget ou ícone da bandeja para ver dicas escuras em tempo real.\r\n"
                   L"\u2022 Em Mudar Tema, alterne automaticamente pelo tema do Windows ou pelo horário desejado.\r\n"
                   L"\u2022 Adicione ou crie temas personalizados (.ini / .xml) dentro da pasta skins\\.\r\n"
                   L"\u2022 O seletor Idiomas: está no topo de Definições Gerais → Definições da Aplicação.\r\n"
                   L"\u2022 Minimizar (-) envia Opções para a barra de tarefas; o botão Fechar (×) é configurável em Outras Opções.\r\n"
                   L"\u2022 Separadores e listas utilizam barras de deslocamento finas azuis para melhor aproveitamento visual.\r\n"
                   L"\u2022 Mensagens de Notificação ficam acima de Outras Opções em Definições Gerais.\r\n"
                   L"\u2022 Guardar na pasta do programa é a predefinição portátil, com gravação atómica e recuperação (.bak).\r\n"
                   L"\u2022 Cópia de segurança (7 dias, 12:00, máx. 10) guarda tudo em .zip (backup.env + temas/plugins/ordem).\r\n"
                   L"\u2022 O atualizador transfere direto do GitHub com barra azul %, valida SHA-256 e substitui os ficheiros.\r\n"
                   L"\u2022 Mesmo atualizado, pode marcar Forçar atualização para reinstalar preservando os seus dados.\r\n"
                   L"\u2022 Use Selecionar Ligações de Rede para monitorizar apenas o adaptador ativo (Wi-Fi ou cabo).\r\n"
                   L"\u2022 Configure o duplo clique no Widget ou barra (Detalhes, Histórico ou aplicação própria).\r\n"
                   L"\u2022 Em Métricas Barra de Tarefas, ative Organização horizontal, Alinhar valores ou Gráfico de uso.\r\n"
                   L"\u2022 A renderização Direct2D exige Fundo transparente ativo e cor automática de fundo desmarcada.\r\n"
                   L"\u2022 Consulte o consumo em Histórico de Tráfego e IPs/velocidades em Detalhes da Ligação.\r\n"
                   L"\u2022 Alterne entre Byte/bit, Modo compacto e espaço entre valor/unidade em Definições de Unidade.\r\n"
                   L"\u2022 Adicione plugins (.dll) em plugins\\; as configurações entram automaticamente na cópia de segurança.\r\n"
                   L"\u2022 Sensores usam LibreHardwareMonitor 0.9.6.0; o controlador assinado opcional PawnIO amplia a leitura.";
        if (bcp.rfind(L"es", 0) == 0)
            return L"\u2022 Clic derecho en el Widget o la bandeja para abrir Opciones, Temas, Historial y Detalles.\r\n"
                   L"\u2022 Todos los ajustes y 21 idiomas se guardan y aplican en tiempo real, sin reiniciar.\r\n"
                   L"\u2022 Arrastra el Widget libremente o activa Bloquear posición e Ignorar clics del ratón.\r\n"
                   L"\u2022 Ajusta la opacidad (10%–100%) y restaura la esquina desde la pestaña Widget.\r\n"
                   L"\u2022 Activa Mostrar más información y Abreviar nombres directamente en la pestaña Widget.\r\n"
                   L"\u2022 Elige Esquina predeterminada y Margen (0,5–2,5 cm; 1,5 cm por defecto) en Otras funciones del Widget.\r\n"
                   L"\u2022 Selector de fuentes oscuro nativo: hasta 50 en Widget (escala auto) y hasta 15 en Barra de tareas.\r\n"
                   L"\u2022 En Opciones de métricas, pulsa la casilla, haz doble clic en el nombre o pulsa Enter en el nombre para marcar.\r\n"
                   L"\u2022 Doble clic en el valor (o F2) para renombrar; usa Abreviar, Negrita, Subir/Bajar o Alt+Flecha.\r\n"
                   L"\u2022 Haz clic en un color para editarlo con vista previa en vivo y 3 parpadeos del color vecino.\r\n"
                   L"\u2022 Restaurar recupera los colores originales del tema; Restaurar estado anterior deshace el cambio.\r\n"
                   L"\u2022 Pasa el cursor por controles, Widget o icono de bandeja para ver tooltips oscuros en vivo.\r\n"
                   L"\u2022 En Cambiar tema, alterna automáticamente según el tema de Windows o el horario elegido.\r\n"
                   L"\u2022 Añade temas personalizados (.ini / .xml) dentro de la carpeta skins\\.\r\n"
                   L"\u2022 El selector Idiomas: está arriba en Configuración general → Configuración de la aplicación.\r\n"
                   L"\u2022 Minimizar (-) envía Opciones a la barra; el botón Cerrar (×) se configura en Otras opciones.\r\n"
                   L"\u2022 Pestañas y listas usan barras de desplazamiento finas azules para mayor claridad.\r\n"
                   L"\u2022 Mensajes de notificación están justo encima de Otras opciones en Configuración general.\r\n"
                   L"\u2022 Modo portátil predeterminado con escritura atómica y recuperación automática (.bak).\r\n"
                   L"\u2022 Copia de seguridad (7 días, 12:00, máx. 10) en .zip (backup.env + temas/plugins/orden) selectivo.\r\n"
                   L"\u2022 El actualizador descarga desde GitHub con barra azul %, verifica SHA-256 y reemplaza los archivos.\r\n"
                   L"\u2022 Incluso actualizado, marca Forzar actualización para reinstalar conservando tus datos.\r\n"
                   L"\u2022 Usa Seleccionar conexiones de red para vigilar solo el adaptador activo (Wi-Fi o cable).\r\n"
                   L"\u2022 Configura el doble clic en Widget o barra (Detalles, Historial o aplicación propia).\r\n"
                   L"\u2022 En Métricas de barra activa Disposición horizontal, Alinear valores o Gráfico de uso.\r\n"
                   L"\u2022 Direct2D requiere Fondo transparente activo y color automático de fondo desactivado.\r\n"
                   L"\u2022 Consulta consumo diario/mensual en Historial e IPs/tasas en Detalles de conexión.\r\n"
                   L"\u2022 Alterna Byte/bit, Modo compacto y espacio valor/unidad en Configuración de unidad.\r\n"
                   L"\u2022 Añade plugins (.dll) en plugins\\; sus ajustes se incluyen automáticamente en el respaldo.\r\n"
                   L"\u2022 Sensores con LibreHardwareMonitor 0.9.6.0; controlador firmado opcional PawnIO para CPU/placa base.";
        if (bcp.rfind(L"fr", 0) == 0)
            return L"\u2022 Clic droit sur le Widget ou la zone de notification pour Options, Thèmes, Historique et Détails.\r\n"
                   L"\u2022 Tous les réglages et 21 langues s'appliquent en temps réel sans redémarrage.\r\n"
                   L"\u2022 Déplacez librement le Widget ou activez Verrouiller la position et Ignorer les clics.\r\n"
                   L"\u2022 Réglez l'opacité (10%–100%) et replacez le Widget dans le coin depuis l'onglet Widget.\r\n"
                   L"\u2022 Activez Plus d'infos et Abréger les noms directement dans l'onglet Widget.\r\n"
                   L"\u2022 Choisissez Coin par défaut et Marge (0,5–2,5 cm ; 1,5 cm par défaut) dans Autres fonctions du Widget.\r\n"
                   L"\u2022 Sélecteur de polices sombre natif : jusqu'à 50 (Widget, échelle auto) et 15 (Barre des tâches).\r\n"
                   L"\u2022 Dans Options des mesures, cliquez la case, double-cliquez le nom ou appuyez sur Entrée sur le nom.\r\n"
                   L"\u2022 Double-cliquez la valeur (ou F2) pour renommer ; utilisez Abréger, Gras, Monter/Descendre ou Alt+Flèche.\r\n"
                   L"\u2022 Cliquez une couleur pour l'éditer avec aperçu en direct et 3 clignotements de la couleur voisine.\r\n"
                   L"\u2022 Réinitialiser restaure les couleurs du thème ; État précédent annule la réinitialisation.\r\n"
                   L"\u2022 Survolez options, Widget ou icône système pour des infobulles sombres en direct.\r\n"
                   L"\u2022 Dans Changer de thème, basculez selon le thème Windows ou l'horaire souhaité.\r\n"
                   L"\u2022 Ajoutez vos thèmes personnalisés (.ini / .xml) dans le dossier skins\\.\r\n"
                   L"\u2022 Le sélecteur Langues : est en haut de Paramètres généraux → Paramètres de l'application.\r\n"
                   L"\u2022 Réduire (-) place Options dans la barre ; Fermer (×) se règle dans Autres options.\r\n"
                   L"\u2022 Onglets et listes utilisent des barres de défilement fines bleues.\r\n"
                   L"\u2022 Messages de notification placés au-dessus d'Autres options dans Paramètres généraux.\r\n"
                   L"\u2022 Mode portable par défaut avec écriture atomique et récupération (.bak).\r\n"
                   L"\u2022 Sauvegarde (7 j, 12:00, max. 10) en .zip (backup.env + thèmes/plugins/ordre) sélectif.\r\n"
                   L"\u2022 Mise à jour directe GitHub avec barre bleue %, SHA-256 et remplacement automatique.\r\n"
                   L"\u2022 Même à jour, cochez Forcer la mise à jour pour réinstaller en gardant vos données.\r\n"
                   L"\u2022 Utilisez Sélectionner les connexions pour suivre uniquement la carte réseau active.\r\n"
                   L"\u2022 Réglez le double-clic (Détails, Historique, Gestionnaire ou application dédiée).\r\n"
                   L"\u2022 Barre des tâches : activez Disposition horizontale, Aligner à droite ou Graphique d'usage.\r\n"
                   L"\u2022 Direct2D exige Fond transparent activé et couleur de fond automatique désactivée.\r\n"
                   L"\u2022 Consultez la conso dans Historique du trafic et les IP dans Détails de connexion.\r\n"
                   L"\u2022 Alternez Octet/bit, Mode compact et espace valeur/unité dans Paramètres d'unité.\r\n"
                   L"\u2022 Placez vos plugins (.dll) dans plugins\\ ; leurs réglages sont sauvegardés automatiquement.\r\n"
                   L"\u2022 Capteurs LibreHardwareMonitor 0.9.6.0 ; pilote signé PawnIO optionnel pour CPU/carte mère.";
        if (bcp.rfind(L"de", 0) == 0)
            return L"\u2022 Rechtsklick auf Widget oder Tray-Symbol für Optionen, Designs, Verlauf und Details.\r\n"
                   L"\u2022 Alle Einstellungen und 21 Sprachen wirken sofort ohne Neustart.\r\n"
                   L"\u2022 Widget frei verschieben oder Position sperren und Mausklicks durchlassen nutzen.\r\n"
                   L"\u2022 Deckkraft (10%–100%) regeln und Eckposition im Reiter Widget wiederherstellen.\r\n"
                   L"\u2022 Mehr Infos und Namen abkürzen direkt im Reiter Widget umschalten.\r\n"
                   L"\u2022 Standardecke und Abstand (0,5–2,5 cm; Standard 1,5 cm) unter Widget → Weitere Funktionen wählen.\r\n"
                   L"\u2022 Dunkler Schriftwähler: bis 50 im Widget (Autoskalierung) und bis 15 in der Taskleiste.\r\n"
                   L"\u2022 In Metrikoptionen per Kontrollkästchen, Doppelklick auf den Namen oder Eingabe umschalten.\r\n"
                   L"\u2022 Wert doppelklicken (oder F2) zum Umbenennen; Abkürzen, Fett, Nach oben/unten oder Alt+Pfeil nutzen.\r\n"
                   L"\u2022 Ein Klick auf eine Farbe zeigt Live-Vorschau und lässt die Nachbarfarbe 3-mal blinken.\r\n"
                   L"\u2022 Standard stellt Originalfarben des Designs wieder her; Vorheriger Zustand macht dies rückgängig.\r\n"
                   L"\u2022 Dunkle Live-Tooltips erscheinen über Optionen, Widget und Tray-Symbol.\r\n"
                   L"\u2022 Unter Design wechseln nach Windows-Theme oder gewünschter Uhrzeit umschalten.\r\n"
                   L"\u2022 Eigene Designs (.ini / .xml) einfach in den Ordner skins\\ legen.\r\n"
                   L"\u2022 Die Auswahl Sprachen: steht ganz oben unter Allgemeine Einstellungen.\r\n"
                   L"\u2022 Minimieren (-) legt Optionen in der Taskleiste ab; Schließen (×) unter Weitere Optionen.\r\n"
                   L"\u2022 Reiter und Listen nutzen schmale blaue Bildlaufleisten.\r\n"
                   L"\u2022 Benachrichtigungen stehen über Weitere Optionen in Allgemeine Einstellungen.\r\n"
                   L"\u2022 Portabler Standard mit atomarem Schreiben und automatischer .bak-Wiederherstellung.\r\n"
                   L"\u2022 Sicherung (7 Tage, 12:00, max. 10) als .zip (backup.env + Designs/Plugins/Reihenfolge).\r\n"
                   L"\u2022 Direkter GitHub-Updater mit blauem %-Balken, SHA-256 und automatischem Austausch.\r\n"
                   L"\u2022 Auch aktuell per Aktualisierung erzwingen inkl. Datenerhalt neu installierbar.\r\n"
                   L"\u2022 Über Netzwerkverbindungen wählen nur den aktiven Adapter (WLAN/LAN) überwachen.\r\n"
                   L"\u2022 Doppelklick-Aktion festlegen (Details, Verlauf, Task-Manager oder eigene App).\r\n"
                   L"\u2022 Taskleiste: Horizontale Anordnung, Rechtsbündig oder Auslastungsdiagramm nutzen.\r\n"
                   L"\u2022 Direct2D benötigt Transparenter Hintergrund ohne automatische Hintergrundfarbe.\r\n"
                   L"\u2022 Tages-/Monatsverbrauch im Verlauf und IP-Daten in Verbindungsdetails prüfen.\r\n"
                   L"\u2022 Byte/bit, Kompaktmodus und Leerzeichen zwischen Wert/Einheit frei umschalten.\r\n"
                   L"\u2022 Plugins (.dll) in plugins\\ ablegen; Konfigurationen werden automatisch mitgesichert.\r\n"
                   L"\u2022 Sensoren über LibreHardwareMonitor 0.9.6.0; optionales signiertes PawnIO verfügbar.";
        if (bcp.rfind(L"it", 0) == 0)
            return L"\u2022 Clic destro sul Widget o nell'area di notifica per Opzioni, Temi, Cronologia e Dettagli.\r\n"
                   L"\u2022 Tutte le impostazioni e le 21 lingue si applicano in tempo reale senza riavviare.\r\n"
                   L"\u2022 Trascina liberamente il Widget o attiva Blocca posizione e Ignora clic del mouse.\r\n"
                   L"\u2022 Regola opacità (10%–100%) e ripristina l'angolo predefinito nella scheda Widget.\r\n"
                   L"\u2022 Attiva Mostra più info e Abbrevia nomi direttamente nella scheda Widget.\r\n"
                   L"\u2022 Scegli Angolo predefinito e Margine (0,5–2,5 cm; 1,5 cm predefinito) nel Widget.\r\n"
                   L"\u2022 Selettore caratteri scuro nativo: fino a 50 (Widget auto-scala) e 15 (Barra).\r\n"
                   L"\u2022 In Opzioni metriche usa la casella, doppio clic sul nome o Invio sul nome per attivare/disattivare.\r\n"
                   L"\u2022 Doppio clic sul valore (o F2) per rinominare; usa Abbrevia, Grassetto, Su/Giù o Alt+Freccia.\r\n"
                   L"\u2022 Clic su un colore per anteprima in tempo reale e 3 lampeggi del colore vicino.\r\n"
                   L"\u2022 Ripristina recupera i colori originali della skin; Stato precedente annulla il ripristino.\r\n"
                   L"\u2022 Passa il mouse su controlli, Widget o icona di notifica per tooltip scuri live.\r\n"
                   L"\u2022 In Cambia tema passa automaticamente per tema Windows o orario scelto.\r\n"
                   L"\u2022 Aggiungi temi personalizzati (.ini / .xml) nella cartella skins\\.\r\n"
                   L"\u2022 Il menu Lingue: si trova in cima a Impostazioni generali → Applicazione.\r\n"
                   L"\u2022 Riduci (-) manda Opzioni nella barra; Chiudi (×) si regola in Altre opzioni.\r\n"
                   L"\u2022 Schede ed elenchi usano barre di scorrimento sottili blu.\r\n"
                   L"\u2022 Messaggi di notifica si trovano sopra Altre opzioni in Impostazioni generali.\r\n"
                   L"\u2022 Modalità portatile predefinita con scrittura atomica e recupero (.bak).\r\n"
                   L"\u2022 Backup (7 giorni, 12:00, max 10) in .zip (backup.env + temi/plugin/ordine) selettivo.\r\n"
                   L"\u2022 Aggiornamento diretto GitHub con barra blu %, SHA-256 e sostituzione file.\r\n"
                   L"\u2022 Anche aggiornato, attiva Forza aggiornamento per reinstallare salvando i dati.\r\n"
                   L"\u2022 Usa Seleziona connessioni di rete per monitorare solo la scheda attiva.\r\n"
                   L"\u2022 Personalizza il doppio clic (Dettagli, Cronologia o app specifica).\r\n"
                   L"\u2022 Barra delle applicazioni: attiva Disposizione orizzontale, Allinea valori o Grafico.\r\n"
                   L"\u2022 Direct2D richiede Sfondo trasparente attivo e colore automatico disattivato.\r\n"
                   L"\u2022 Controlla il traffico in Cronologia e gli IP in Dettagli connessione.\r\n"
                   L"\u2022 Cambia Byte/bit, Modalità compatta e spazio valore/unità nelle impostazioni unità.\r\n"
                   L"\u2022 Aggiungi plugin (.dll) in plugins\\; le relative impostazioni entrano nel backup.\r\n"
                   L"\u2022 Sensori LibreHardwareMonitor 0.9.6.0; driver firmato opzionale PawnIO per CPU/mobo.";
        if (bcp.rfind(L"nl", 0) == 0)
            return L"\u2022 Rechtsklik op de Widget of het systeemvak voor Opties, Thema's, Geschiedenis en Details.\r\n"
                   L"\u2022 Alle instellingen en 21 talen gelden direct zonder herstart.\r\n"
                   L"\u2022 Sleep de Widget vrij of gebruik Positie vergrendelen en Muisklikken negeren.\r\n"
                   L"\u2022 Stel dekking (10%–100%) in en herstel de hoekpositie op het tabblad Widget.\r\n"
                   L"\u2022 Schakel Meer info tonen en Namen afkorten direct op het tabblad Widget in.\r\n"
                   L"\u2022 Kies Standaardhoek en Marge (0,5–2,5 cm; standaard 1,5 cm) bij Widget → Overige functies.\r\n"
                   L"\u2022 Donkere lettertypekiezer: tot 50 (Widget autoschaal) en tot 15 (Taakbalk).\r\n"
                   L"\u2022 In Metriekopties schakel je via vakje, dubbelklik op naam of Enter op de naam.\r\n"
                   L"\u2022 Dubbelklik op waarde (of F2) om te hernoemen; gebruik Afkorten, Vet, Omhoog/Omlaag of Alt+Pijl.\r\n"
                   L"\u2022 Klik op een kleur voor live voorbeeld en 3x knipperen van de buurkleur.\r\n"
                   L"\u2022 Standaard herstelt skinkleuren; Vorige staat maakt het herstel ongedaan.\r\n"
                   L"\u2022 Donkere live tooltips verschijnen boven opties, Widget en systeemvak.\r\n"
                   L"\u2022 In Thema wijzigen schakel je via Windows-thema of gekozen tijdstip.\r\n"
                   L"\u2022 Plaats eigen thema's (.ini / .xml) in de map skins\\.\r\n"
                   L"\u2022 Het keuzemenu Talen: staat bovenaan in Algemene instellingen.\r\n"
                   L"\u2022 Minimaliseren (-) zet Opties op de taakbalk; Sluiten (×) staat bij Overige opties.\r\n"
                   L"\u2022 Tabbladen en lijsten gebruiken slanke blauwe schuifbalken.\r\n"
                   L"\u2022 Meldingsberichten staan boven Overige opties bij Algemene instellingen.\r\n"
                   L"\u2022 Draagbaar standaard met atomaire opslag en automatisch (.bak)-herstel.\r\n"
                   L"\u2022 Back-up (7 dagen, 12:00, max. 10) in .zip (backup.env + thema's/plug-ins/volgorde).\r\n"
                   L"\u2022 Directe GitHub-updater met blauwe %-balk, SHA-256 en automatisch vervangen.\r\n"
                   L"\u2022 Ook up-to-date forceerbaar om met behoud van gegevens opnieuw te installeren.\r\n"
                   L"\u2022 Kies Netwerkverbindingen selecteren om alleen de actieve adapter te volgen.\r\n"
                   L"\u2022 Stel dubbelklikken in (Details, Geschiedenis, Taakbeheer of eigen app).\r\n"
                   L"\u2022 Taakbalk: schakel Horizontale indeling, Rechts uitlijnen of Gebruiksgrafiek in.\r\n"
                   L"\u2022 Direct2D vereist Transparante achtergrond aan en automatische achtergrond uit.\r\n"
                   L"\u2022 Bekijk dag-/maandverbruik in Geschiedenis en IP's in Verbindingsdetails.\r\n"
                   L"\u2022 Wissel tussen Byte/bit, Compacte modus en spatie bij waarde/eenheid.\r\n"
                   L"\u2022 Plaats plug-ins (.dll) in plugins\\; instellingen worden automatisch geback-upt.\r\n"
                   L"\u2022 Sensoren via LibreHardwareMonitor 0.9.6.0; optionele PawnIO voor CPU/moederbord.";
        if (bcp.rfind(L"ru", 0) == 0)
            return L"\u2022 ПКМ по виджету или трею: Параметры, Скины, История и Детали.\r\n"
                   L"\u2022 Все настройки и 21 язык сохраняются и применяются без перезапуска.\r\n"
                   L"\u2022 Перетаскивайте виджет или включите Закрепить положение и Пропускать клики.\r\n"
                   L"\u2022 Регулируйте непрозрачность (10%–100%) и возвращайте виджет в угол на вкладке Виджет.\r\n"
                   L"\u2022 Включайте Подробнее и Сокращать имена прямо на вкладке Виджет.\r\n"
                   L"\u2022 Выбирайте Угол по умолчанию и Отступ (0,5–2,5 см; по умолчанию 1,5 см) на вкладке Виджет.\r\n"
                   L"\u2022 Тёмный выбор шрифта: до 50 (Виджет с автомасштабом) и до 15 (Панель задач).\r\n"
                   L"\u2022 В Параметрах метрик переключайте флажком, двойным кликом или Enter по имени.\r\n"
                   L"\u2022 Двойной клик по значению (или F2) меняет подпись; Alt+Стрелка и кнопки меняют порядок.\r\n"
                   L"\u2022 Нажатие на цвет показывает предпросмотр и 3 раза мигает соседним цветом.\r\n"
                   L"\u2022 По умолчанию возвращает цвета скина; Предыдущее состояние отменяет сброс.\r\n"
                   L"\u2022 Тёмные подсказки появляются при наведении на опции, виджет и значок в трее.\r\n"
                   L"\u2022 В Смене скина доступно автопереключение по теме Windows или по расписанию.\r\n"
                   L"\u2022 Добавляйте свои темы (.ini / .xml) в папку skins\\.\r\n"
                   L"\u2022 Список Языки: находится вверху раздела Общие настройки → Приложение.\r\n"
                   L"\u2022 Свернуть (-) убирает окно на панель задач; Закрыть (×) — в Другие параметры.\r\n"
                   L"\u2022 Вкладки и списки оснащены тонкими синими полосами прокрутки.\r\n"
                   L"\u2022 Уведомления расположены над разделом Другие параметры в Общих настройках.\r\n"
                   L"\u2022 Портативный режим по умолчанию с атомарной записью и защитой .bak.\r\n"
                   L"\u2022 Резервные копии (7 дн., 12:00, макс. 10) в .zip (backup.env + скины/плагины/порядок).\r\n"
                   L"\u2022 Обновление с GitHub: синяя полоса %, проверка SHA-256 и автозамена файлов.\r\n"
                   L"\u2022 Доступно Принудительное обновление поверх текущей папки с сохранением настроек.\r\n"
                   L"\u2022 В Выборе подключений можно следить только за активным адаптером (Wi-Fi/LAN).\r\n"
                   L"\u2022 Настройте двойной клик (Детали, История, Диспетчер задач или своё приложение).\r\n"
                   L"\u2022 На панели задач доступны горизонтальный режим, выравнивание и график нагрузки.\r\n"
                   L"\u2022 Direct2D требует включённого прозрачного фона и отключённого автоцвета.\r\n"
                   L"\u2022 Смотрите расход трафика в Истории и IP-адреса в Деталях подключения.\r\n"
                   L"\u2022 Переключайте байты/биты, компактный режим и пробел между значением и единицей.\r\n"
                   L"\u2022 Плагины (.dll) кладутся в plugins\\; их конфиги автоматически входят в бэкап.\r\n"
                   L"\u2022 Датчики LibreHardwareMonitor 0.9.6.0; опциональный PawnIO для CPU/платы.";
        if (bcp.rfind(L"uk", 0) == 0)
            return L"\u2022 ПКМ по віджету або трею: Параметри, Скіни, Історія та Деталі.\r\n"
                   L"\u2022 Усі налаштування та 21 мова застосовуються миттєво без перезапуску.\r\n"
                   L"\u2022 Перетягуйте віджет або увімкніть Зафіксувати позицію та Ігнорувати кліки.\r\n"
                   L"\u2022 Регулюйте непрозорість (10%–100%) і скидайте позицію у кут на вкладці Віджет.\r\n"
                   L"\u2022 Вмикайте Більше даних і Скорочувати назви прямо на вкладці Віджет.\r\n"
                   L"\u2022 Обирайте Кут і Відступ (0,5–2,5 см; за замовч. 1,5 см) у Віджет → Інші функції.\r\n"
                   L"\u2022 Темний вибір шрифту: до 50 (Віджет із масштабом) і до 15 (Панель завдань).\r\n"
                   L"\u2022 У Параметрах метрик перемикайте прапорцем, подвійним кліком або Enter по назві.\r\n"
                   L"\u2022 Подвійний клік по значенню (або F2) змінює підпис; Alt+Стрілка і кнопки — порядок.\r\n"
                   L"\u2022 Натискання на колір показує передперегляд і 3 рази блимає сусіднім кольором.\r\n"
                   L"\u2022 Типово повертає кольори скіна; Попередній стан скасовує скидання.\r\n"
                   L"\u2022 Темні підказки показуються над опціями, віджетом та значком у треї.\r\n"
                   L"\u2022 У Зміні скіна є автоперемикання за темою Windows або за розкладом.\r\n"
                   L"\u2022 Додавайте власні теми (.ini / .xml) у теку skins\\.\r\n"
                   L"\u2022 Список Мови: розташовано вгорі Загальних налаштувань → Додаток.\r\n"
                   L"\u2022 Згорнути (-) ховає вікно на панель завдань; Закрити (×) — в Інші параметри.\r\n"
                   L"\u2022 Вкладки та списки мають тонкі сині смуги прокручування.\r\n"
                   L"\u2022 Сповіщення розміщено над Іншими параметрами у Загальних налаштуваннях.\r\n"
                   L"\u2022 Портативний режим з атомарним записом і відновленням (.bak).\r\n"
                   L"\u2022 Резервні копії (7 дн., 12:00, макс. 10) у .zip (backup.env + скіни/плагіни/порядок).\r\n"
                   L"\u2022 Оновлення з GitHub: синя смуга %, перевірка SHA-256 і автозаміна файлів.\r\n"
                   L"\u2022 Можна увімкнути Примусове оновлення поверх поточної теки зі збереженням даних.\r\n"
                   L"\u2022 У Виборі мереж можна відстежувати лише активний адаптер (Wi-Fi чи кабель).\r\n"
                   L"\u2022 Налаштуйте подвійний клік (Деталі, Історія або власна програма).\r\n"
                   L"\u2022 Панель завдань: горизонтальний режим, вирівнювання значень і графік.\r\n"
                   L"\u2022 Direct2D потребує прозорого фону без автоматичного кольору фону.\r\n"
                   L"\u2022 Переглядайте витрати трафіку в Історії та IP у Деталях з'єднання.\r\n"
                   L"\u2022 Перемикайте байти/біти, компактний режим і пробіл між значенням і одиницею.\r\n"
                   L"\u2022 Додавайте плагіни (.dll) у plugins\\; їх конфіги копіюються в бекап автоматично.\r\n"
                   L"\u2022 Датчики LibreHardwareMonitor 0.9.6.0; опційний підписаний драйвер PawnIO.";
        if (bcp.rfind(L"pl", 0) == 0)
            return L"\u2022 Prawy klik na widżet lub zasobnik: Opcje, Motywy, Historia i Szczegóły.\r\n"
                   L"\u2022 Wszystkie ustawienia i 21 języków działają od razu bez restartu.\r\n"
                   L"\u2022 Przeciągaj widżet lub włącz Zablokuj pozycję i Przenikanie myszy.\r\n"
                   L"\u2022 Ustaw krycie (10%–100%) i przywróć narożnik w zakładce Widżet.\r\n"
                   L"\u2022 Przełączaj Więcej informacji i Skracanie nazw w zakładce Widżet.\r\n"
                   L"\u2022 Wybierz Domyślny róg i Margines (0,5–2,5 cm; domyślnie 1,5 cm) w zakładce Widżet.\r\n"
                   L"\u2022 Ciemny wybór czcionki: do 50 (Widżet autoskala) i do 15 (Pasek zadań).\r\n"
                   L"\u2022 W Opcjach metryk przełączaj polem wyboru, dwuklikiem nazwy lub Enter na nazwie.\r\n"
                   L"\u2022 Dwuklik wartości (lub F2) zmienia nazwę; Alt+Strzałka i przyciski zmieniają kolejność.\r\n"
                   L"\u2022 Kliknięcie koloru daje podgląd na żywo i 3 mignięcia sąsiedniego koloru.\r\n"
                   L"\u2022 Domyślny przywraca kolory skórki; Poprzedni stan cofa resetowanie.\r\n"
                   L"\u2022 Ciemne podpowiedzi pojawiają się nad opcjami, widżetem i zasobnikiem.\r\n"
                   L"\u2022 W Zmień motyw przełączaj według motywu Windows lub harmonogramu.\r\n"
                   L"\u2022 Dodawaj własne motywy (.ini / .xml) w folderze skins\\.\r\n"
                   L"\u2022 Lista Języki: znajduje się u góry Ustawień ogólnych → Aplikacja.\r\n"
                   L"\u2022 Minimalizuj (-) chowa Opcje; przycisk Zamknij (×) jest w Inne opcje.\r\n"
                   L"\u2022 Zakładki i listy mają cienkie niebieskie paski przewijania.\r\n"
                   L"\u2022 Powiadomienia znajdują się nad Innymi opcjami w Ustawieniach ogólnych.\r\n"
                   L"\u2022 Tryb przenośny z atomowym zapisem i automatycznym odzyskiwaniem (.bak).\r\n"
                   L"\u2022 Kopia zapasowa (7 dni, 12:00, maks. 10) w .zip (backup.env + skórki/wtyczki/kolejność).\r\n"
                   L"\u2022 Aktualizator pobiera z GitHub z niebieskim paskiem %, SHA-256 i podmianą plików.\r\n"
                   L"\u2022 Nawet po aktualizacji możesz użyć Wymuś aktualizację z zachowaniem danych.\r\n"
                   L"\u2022 W Wybierz połączenia sieciowe monitorujesz tylko aktywny adapter (Wi-Fi/LAN).\r\n"
                   L"\u2022 Ustaw podwójne kliknięcie (Szczegóły, Historia lub własna aplikacja).\r\n"
                   L"\u2022 Pasek zadań: włącz układ poziomy, wyrównanie wartości lub wykres użycia.\r\n"
                   L"\u2022 Direct2D wymaga przezroczystego tła i wyłączonego autokoloru tła.\r\n"
                   L"\u2022 Sprawdzaj zużycie w Historii ruchu i IP w Szczegółach połączenia.\r\n"
                   L"\u2022 Przełączaj Bajty/bity, tryb kompaktowy i odstęp między wartością a jednostką.\r\n"
                   L"\u2022 Wtyczki (.dll) umieść w plugins\\; ich konfiguracja trafia do kopii zapasowej.\r\n"
                   L"\u2022 Czujniki LibreHardwareMonitor 0.9.6.0; opcjonalny podpisany sterownik PawnIO.";
        if (bcp.rfind(L"tr", 0) == 0)
            return L"\u2022 Seçenekler, Temalar, Geçmiş ve Ayrıntılar için Widget'a veya tepsiye sağ tıklayın.\r\n"
                   L"\u2022 Tüm ayarlar ve 21 dil yeniden başlatmadan anında uygulanır.\r\n"
                   L"\u2022 Widget'ı serbestçe sürükleyin veya Konumu Kilitle ve Fare Geçirgenliği kullanın.\r\n"
                   L"\u2022 Widget sekmesinden opaklığı (%10–%100) ayarlayın ve köşe konumunu sıfırlayın.\r\n"
                   L"\u2022 Widget sekmesinde Daha Fazla Bilgi ve Kısa İsimler seçeneklerini kullanın.\r\n"
                   L"\u2022 Widget sekmesinde Varsayılan Köşe ve Boşluk (0,5–2,5 cm; varsayılan 1,5 cm) seçin.\r\n"
                   L"\u2022 Koyu yazı tipi seçici: Widget için en fazla 50 (oto ölçek), Görev Çubuğu için 15.\r\n"
                   L"\u2022 Metrik Seçenekleri'nde kutu, ada çift tık veya adda Enter ile açıp kapatın.\r\n"
                   L"\u2022 Değere çift tık (veya F2) ad değiştirir; Alt+Ok ve düğmeler sırayı değiştirir.\r\n"
                   L"\u2022 Renge tıklamak canlı önizleme ve komşu rengi 3 kez yanıp söndürme sağlar.\r\n"
                   L"\u2022 Varsayılan tema renklerini yükler; Önceki Durum sıfırlamayı geri alır.\r\n"
                   L"\u2022 Seçenekler, Widget ve tepsi üzerinde koyu canlı ipuçları gösterilir.\r\n"
                   L"\u2022 Tema Değiştir'de Windows temasına veya zamanlamaya göre geçiş yapın.\r\n"
                   L"\u2022 Özel temalarınızı (.ini / .xml) skins\\ klasörüne ekleyin.\r\n"
                   L"\u2022 Diller: seçicisi Genel Ayarlar → Uygulama bölümünün en üstündedir.\r\n"
                   L"\u2022 Küçült (-) görev çubuğuna indirir; Kapat (×) Diğer Seçenekler'de ayarlanır.\r\n"
                   L"\u2022 Sekmeler ve listeler ince mavi kaydırma çubukları kullanır.\r\n"
                   L"\u2022 Bildirim Mesajları Genel Ayarlar'da Diğer Seçenekler'in hemen üstündedir.\r\n"
                   L"\u2022 Atomik kayıt ve otomatik (.bak) kurtarma ile taşınabilir mod varsayılandır.\r\n"
                   L"\u2022 Yedekleme (7 gün, 12:00, maks. 10) .zip (backup.env + tema/eklenti/sıra) saklar.\r\n"
                   L"\u2022 GitHub güncelleyici mavi % çubuğu, SHA-256 doğrulama ve otomatik dosya değişimi içerir.\r\n"
                   L"\u2022 Güncelken bile verileri koruyarak Zorla Güncelle ile yeniden kurulum yapabilirsiniz.\r\n"
                   L"\u2022 Ağ Bağlantılarını Seç ile yalnızca etkin bağdaştırıcıyı (Wi-Fi/kablo) izleyin.\r\n"
                   L"\u2022 Çift tıklama eylemini özelleştirin (Ayrıntılar, Geçmiş veya özel uygulama).\r\n"
                   L"\u2022 Görev Çubuğu'nda yatay düzen, değer hizalama ve kullanım grafiği vardır.\r\n"
                   L"\u2022 Direct2D için Şeffaf Arka Plan açık ve otomatik arka plan kapalı olmalıdır.\r\n"
                   L"\u2022 Trafik Geçmişi'nde günlük tüketimi, Ayrıntılar'da IP ve hızları inceleyin.\r\n"
                   L"\u2022 Bayt/bit, kısa mod ve değer/birim boşluğunu Birim Ayarları'ndan değiştirin.\r\n"
                   L"\u2022 Eklentileri (.dll) plugins\\ içine koyun; ayarları otomatik yedeklenir.\r\n"
                   L"\u2022 Sensörler LibreHardwareMonitor 0.9.6.0 kullanır; isteğe bağlı PawnIO desteklenir.";
        if (bcp.rfind(L"hu", 0) == 0)
            return L"\u2022 Jobb kattintás a widgeten vagy tálcaikonon: Beállítások, Témák, Előzmények, Részletek.\r\n"
                   L"\u2022 Minden beállítás és 21 nyelv újraindítás nélkül azonnal érvényesül.\r\n"
                   L"\u2022 Húzza szabadon a widgetet, vagy használja a Pozíció zárolását és Átkattinthatóságot.\r\n"
                   L"\u2022 Állítsa az áttetszőséget (10%–100%) és a sarokpozíciót a Widget fülön.\r\n"
                   L"\u2022 A Több adat és Nevek rövidítése opciók közvetlenül a Widget fülön elérhetők.\r\n"
                   L"\u2022 Alap sarok és Margó (0,5–2,5 cm; alap 1,5 cm) a Widget → Egyéb funkciók alatt.\r\n"
                   L"\u2022 Sötét betűválasztó: Widget legfeljebb 50 (automéretezés), Tálca legfeljebb 15.\r\n"
                   L"\u2022 A Metrikabeállításokban jelölővel, dupla kattintással vagy Enterrel kapcsolhat.\r\n"
                   L"\u2022 Érték dupla kattintása (vagy F2) átnevez; Alt+Nyíl és a gombok átrendeznek.\r\n"
                   L"\u2022 Színre kattintva élő előnézet és 3 szomszédos színfelvillanás látható.\r\n"
                   L"\u2022 Az Alapértelmezett témiszíneket ad; az Előző állapot visszavonja a visszaállítást.\r\n"
                   L"\u2022 Sötét tippek jelennek meg a vezérlők, Widget és tálcaikon felett.\r\n"
                   L"\u2022 Témaváltáskor Windows-téma vagy időzítés szerint is válthat.\r\n"
                   L"\u2022 Saját témákat (.ini / .xml) a skins\\ mappába másolhat.\r\n"
                   L"\u2022 A Nyelvek: lista az Általános beállítások tetején található.\r\n"
                   L"\u2022 Kis méret (-) a tálcára tesz; Bezárás (×) az Egyéb beállítások alatt.\r\n"
                   L"\u2022 A fülek és listák vékony kék görgetősávokat használnak.\r\n"
                   L"\u2022 Az Értesítések az Egyéb beállítások felett találhatók az Általános fülön.\r\n"
                   L"\u2022 Hordozható alapértelmezés atomi mentéssel és (.bak) helyreállítással.\r\n"
                   L"\u2022 Mentés (7 nap, 12:00, max. 10): .zip (backup.env + témák/bővítmények/sorrend).\r\n"
                   L"\u2022 GitHub frissítő kék %-sávval, SHA-256 ellenőrzéssel és automatikus cserével.\r\n"
                   L"\u2022 Naprakészen is választható a Kényszerített frissítés az adatok megtartásával.\r\n"
                   L"\u2022 Hálózati kapcsolatok kiválasztásával csak az aktív adapter figyelhető.\r\n"
                   L"\u2022 Dupla kattintás testreszabható (Részletek, Előzmények vagy saját program).\r\n"
                   L"\u2022 Tálca: vízszintes elrendezés, jobbra igazítás és kihasználtsági grafikon.\r\n"
                   L"\u2022 A Direct2D átlátszó hátteret igényel automatikus háttérszín nélkül.\r\n"
                   L"\u2022 Forgalmi előzmények a napi/havi adatokhoz, Részletek az IP-címekhez.\r\n"
                   L"\u2022 Bájt/bit, rövid mód és szóköz az érték/egység között az Egységbeállításoknál.\r\n"
                   L"\u2022 Bővítmények (.dll) a plugins\\ mappába; beállításaik automatikusan mentődnek.\r\n"
                   L"\u2022 Szenzorok: LibreHardwareMonitor 0.9.6.0; opcionális aláírt PawnIO driver.";
        if (bcp.rfind(L"sl", 0) == 0)
            return L"\u2022 Desni klik na gradnik ali ikono: Možnosti, Preobleke, Zgodovina in Podrobnosti.\r\n"
                   L"\u2022 Vse nastavitve in 21 jezikov se uporabijo takoj brez ponovnega zagona.\r\n"
                   L"\u2022 Prost premik gradnika ali Zakleni položaj in Prepusti klike miške.\r\n"
                   L"\u2022 Prilagodite prosojnost (10%–100%) in ponastavite kot v zavihku Gradnik.\r\n"
                   L"\u2022 Več informacij in Krajšanje imen sta na voljo v zavihku Gradnik.\r\n"
                   L"\u2022 Izberite Privzeti kot in Odmik (0,5–2,5 cm; privzeto 1,5 cm) v zavihku Gradnik.\r\n"
                   L"\u2022 Temni izbirnik pisav: do 50 (Gradnik samodejno) in do 15 (Opravilna vrstica).\r\n"
                   L"\u2022 V Možnostih meritev preklapljajte s poljem, dvoklikom imena ali Enter na imenu.\r\n"
                   L"\u2022 Dvoklik vrednosti (ali F2) preimenuje; Alt+Puščica in gumbi spremenijo vrstni red.\r\n"
                   L"\u2022 Klik barve ponuja predogled v živo in 3 utripe sosednje barve.\r\n"
                   L"\u2022 Privzeto obnovi barve preobleke; Prejšnje stanje razveljavi ponastavitev.\r\n"
                   L"\u2022 Temni namigi se prikažejo nad možnostmi, gradnikom in ikono.\r\n"
                   L"\u2022 V Spremeni preobleko preklapljajte po temi Windows ali po urniku.\r\n"
                   L"\u2022 Lastne teme (.ini / .xml) dodajte v mapo skins\\.\r\n"
                   L"\u2022 Seznam Jeziki: je na vrhu Splošnih nastavitev → Aplikacija.\r\n"
                   L"\u2022 Minimiraj (-) pošlje v vrstico; Zapri (×) nastavite v Druge možnosti.\r\n"
                   L"\u2022 Zavihki in seznami uporabljajo tanke modre drsnike.\r\n"
                   L"\u2022 Obvestila so nad Drugimi možnostmi v Splošnih nastavitvah.\r\n"
                   L"\u2022 Prenosni način z atomskim pisanjem in samodejnim (.bak) obnavljanjem.\r\n"
                   L"\u2022 Kopije (7 dni, 12:00, maks. 10) shranijo .zip (backup.env + teme/vtičniki/vrstni red).\r\n"
                   L"\u2022 Posodobilnik prenaša z GitHuba z modro %-vrstico in SHA-256 preverjanjem.\r\n"
                   L"\u2022 Tudi ob zadnji različici je možna Prisilna posodobitev z ohranitvijo podatkov.\r\n"
                   L"\u2022 Z Izberi omrežne povezave spremljate samo dejavni vmesnik.\r\n"
                   L"\u2022 Nastavite dvoklik (Podrobnosti, Zgodovina ali lasten program).\r\n"
                   L"\u2022 Opravilna vrstica: vodoravna postavitev, poravnava vrednosti in graf.\r\n"
                   L"\u2022 Direct2D zahteva prozorno ozadje brez samodejne barve ozadja.\r\n"
                   L"\u2022 Porabo preverite v Zgodovini, IP-naslove pa v Podrobnostih povezave.\r\n"
                   L"\u2022 Preklapljajte Bajt/bit, kompaktni način in presledek med vrednostjo/enoto.\r\n"
                   L"\u2022 Vtičnike (.dll) dodajte v plugins\\; njihove nastavitve se varnostno kopirajo.\r\n"
                   L"\u2022 Senzorji LibreHardwareMonitor 0.9.6.0; izbirni podpisani PawnIO.";
        if (bcp.rfind(L"he", 0) == 0)
            return L"\u2022 לחיצה ימנית על הווידג'ט או המגש: אפשרויות, עיצובים, היסטוריה ופרטים.\r\n"
                   L"\u2022 כל ההגדרות ו-21 השפות מוחלות מיד ללא הפעלה מחדש.\r\n"
                   L"\u2022 גרור את הווידג'ט או הפעל נעילת מיקום ומעבר לחיצות עכבר.\r\n"
                   L"\u2022 התאם שקיפות (10%–100%) ואפס מיקום לפינה בלשונית ווידג'ט.\r\n"
                   L"\u2022 הפעל הצגת מידע נוסף וקיצור שמות ישירות בלשונית ווידג'ט.\r\n"
                   L"\u2022 בחר פינה ברירת מחדל ושוליים (0.5–2.5 ס\"מ; ברירת מחדל 1.5 ס\"מ) בלשונית ווידג'ט.\r\n"
                   L"\u2022 בורר גופנים כהה: עד 50 (ווידג'ט עם שינוי גודל) ועד 15 (שורת המשימות).\r\n"
                   L"\u2022 באפשרויות מדדים סמן בתיבה, לחץ פעמיים על השם או הקש Enter על השם.\r\n"
                   L"\u2022 לחיצה כפולה על ערך (או F2) משנה שם; Alt+חץ וכפתורים משנים סדר.\r\n"
                   L"\u2022 לחיצה על צבע מציגה תצוגה מקדימה ו-3 הבהובים של הצבע השכן.\r\n"
                   L"\u2022 ברירת מחדל משחזרת צבעי עיצוב; מצב קודם מבטל את האיפוס.\r\n"
                   L"\u2022 חלוניות הסבר כהות מוצגות מעל אפשרויות, הווידג'ט והמגש.\r\n"
                   L"\u2022 בהחלפת עיצוב החלף אוטומטית לפי ערכת Windows או לפי שעה.\r\n"
                   L"\u2022 הוסף עיצובים מותאמים (.ini / .xml) לתיקיית skins\\.\r\n"
                   L"\u2022 בורר שפות: ממוקם בראש הגדרות כלליות ← הגדרות יישום.\r\n"
                   L"\u2022 מזער (-) מעביר לשורת המשימות; סגירה (×) באפשרויות נוספות.\r\n"
                   L"\u2022 לשוניות ורשימות משתמשות בפסי גלילה כחולים ודקים.\r\n"
                   L"\u2022 הודעות התראה נמצאות מעל אפשרויות נוספות בהגדרות כלליות.\r\n"
                   L"\u2022 מצב נייד כברירת מחדל עם כתיבה אטומית ושחזור (.bak).\r\n"
                   L"\u2022 גיבוי (7 ימים, 12:00, עד 10) ב-.zip (backup.env + עיצובים/תוספים/סדר).\r\n"
                   L"\u2022 מעדכן ישיר מ-GitHub עם פס כחול %, SHA-256 והחלפה אוטומטית.\r\n"
                   L"\u2022 ניתן לסמן כפיית עדכון כדי להתקין מחדש בלי לאבד הגדרות.\r\n"
                   L"\u2022 בחירת חיבורי רשת מאפשרת לנטר רק את המתאם הפעיל.\r\n"
                   L"\u2022 התאם לחיצה כפולה (פרטים, היסטוריה או יישום מותאם).\r\n"
                   L"\u2022 בשורת המשימות: פריסה אופקית, יישור ערכים וגרף שימוש.\r\n"
                   L"\u2022 Direct2D דורש רקע שקוף פעיל ללא צבע רקע אוטומטי.\r\n"
                   L"\u2022 עקוב אחר צריכת תעבורה בהיסטוריה וכתובות IP בפרטי החיבור.\r\n"
                   L"\u2022 החלף Byte/bit, מצב קומפקטי ורווח בין ערך ליחידה.\r\n"
                   L"\u2022 תוספים (.dll) בתיקיית plugins\\ נכללים אוטומטית בגיבוי.\r\n"
                   L"\u2022 חיישנים מבוססי LibreHardwareMonitor 0.9.6.0; PawnIO אופציונלי.";
        if (bcp.rfind(L"vi", 0) == 0)
            return L"\u2022 Nhấp phải vào Widget hoặc khay: Cài đặt, Giao diện, Lịch sử và Chi tiết.\r\n"
                   L"\u2022 Mọi cài đặt và 21 ngôn ngữ áp dụng ngay không cần khởi động lại.\r\n"
                   L"\u2022 Kéo thả tự do hoặc bật Khóa vị trí và Xuyên chuột.\r\n"
                   L"\u2022 Chỉnh độ mờ (10%–100%) và đặt lại góc trong thẻ Widget.\r\n"
                   L"\u2022 Bật Hiện thêm thông tin và Viết tắt tên ngay trong thẻ Widget.\r\n"
                   L"\u2022 Chọn Góc mặc định và Lề (0,5–2,5 cm; mặc định 1,5 cm) trong thẻ Widget.\r\n"
                   L"\u2022 Bộ chọn phông tối: tối đa 50 (Widget tự giãn) và 15 (Thanh tác vụ).\r\n"
                   L"\u2022 Trong Tùy chọn chỉ số, bật/tắt bằng ô chọn, nhấp đúp tên hoặc Enter trên tên.\r\n"
                   L"\u2022 Nhấp đúp giá trị (hoặc F2) để đổi tên; Alt+Mũi tên và nút để sắp xếp lại.\r\n"
                   L"\u2022 Nhấp màu để xem trước trực tiếp và nháy 3 lần màu kế bên.\r\n"
                   L"\u2022 Mặc định khôi phục màu giao diện gốc; Trạng thái trước hoàn tác đặt lại.\r\n"
                   L"\u2022 Chú thích tối hiển thị trực tiếp trên tùy chọn, Widget và khay.\r\n"
                   L"\u2022 Trong Đổi giao diện, đổi tự động theo chủ đề Windows hoặc lịch giờ.\r\n"
                   L"\u2022 Thêm giao diện tùy chỉnh (.ini / .xml) vào thư mục skins\\.\r\n"
                   L"\u2022 Mục Ngôn ngữ: nằm trên cùng trong Cài đặt chung → Ứng dụng.\r\n"
                   L"\u2022 Thu nhỏ (-) đưa xuống thanh tác vụ; Đóng (×) trong Tùy chọn khác.\r\n"
                   L"\u2022 Thẻ và danh sách dùng thanh cuộn xanh mảnh gọn gàng.\r\n"
                   L"\u2022 Thông báo nằm ngay trên Tùy chọn khác ở Cài đặt chung.\r\n"
                   L"\u2022 Chế độ di động mặc định với ghi nguyên tử và khôi phục (.bak).\r\n"
                   L"\u2022 Sao lưu (7 ngày, 12:00, tối đa 10) lưu .zip (backup.env + giao diện/plugin/thứ tự).\r\n"
                   L"\u2022 Trình cập nhật tải từ GitHub với thanh xanh %, SHA-256 và tự thay tệp.\r\n"
                   L"\u2022 Vẫn có thể chọn Bắt buộc cập nhật để cài lại mà giữ nguyên dữ liệu.\r\n"
                   L"\u2022 Dùng Chọn kết nối mạng để chỉ theo dõi bộ điều hợp đang hoạt động.\r\n"
                   L"\u2022 Tùy chỉnh nhấp đúp (Chi tiết, Lịch sử hoặc ứng dụng riêng).\r\n"
                   L"\u2022 Thanh tác vụ hỗ trợ sắp xếp ngang, căn phải giá trị và biểu đồ sử dụng.\r\n"
                   L"\u2022 Direct2D yêu cầu bật nền trong suốt và tắt màu nền tự động.\r\n"
                   L"\u2022 Xem lưu lượng ở Lịch sử và địa chỉ IP trong Chi tiết kết nối.\r\n"
                   L"\u2022 Chuyển Byte/bit, chế độ rút gọn và khoảng cách giữa giá trị/đơn vị.\r\n"
                   L"\u2022 Thêm plugin (.dll) vào plugins\\; cấu hình sẽ tự động được sao lưu.\r\n"
                   L"\u2022 Cảm biến LibreHardwareMonitor 0.9.6.0; hỗ trợ PawnIO tùy chọn.";
        if (bcp.rfind(L"ja", 0) == 0)
            return L"\u2022 右クリック（ウィジェット／トレイ）で設定・スキン・履歴・詳細を開けます。\r\n"
                   L"\u2022 全設定と21言語の切り替えは再起動なしで即時反映されます。\r\n"
                   L"\u2022 自由ドラッグに加え、位置ロックとマウス透過が利用できます。\r\n"
                   L"\u2022 ウィジェットタブで不透明度（10%–100%）と角位置リセットを行えます。\r\n"
                   L"\u2022 詳細表示と項目名の略称切替もウィジェットタブから操作できます。\r\n"
                   L"\u2022 既定の隅と余白（0.5〜2.5 cm・既定 1.5 cm）をウィジェットタブで指定できます。\r\n"
                   L"\u2022 ダークフォント選択：ウィジェット最大50（自動拡大）・タスクバー最大15。\r\n"
                   L"\u2022 項目オプションではチェック、名前ダブルクリック、名前選択+Enter で切替。\r\n"
                   L"\u2022 値ダブルクリック（F2）で改名、Alt+矢印キーやボタンで並べ替えできます。\r\n"
                   L"\u2022 色クリックでライブプレビューし、隣の項目の色がパネルで3回点滅します。\r\n"
                   L"\u2022 初期値でスキン標準色に戻り、「前の状態に戻す」で取り消せます。\r\n"
                   L"\u2022 設定項目・ウィジェット・トレイでダークツールチップが表示されます。\r\n"
                   L"\u2022 スキン変更は Windows テーマまたは時刻スケジュール自動切替に対応。\r\n"
                   L"\u2022 カスタムスキン（.ini / .xml）は skins\\ フォルダに配置します。\r\n"
                   L"\u2022 言語選択は一般設定 → アプリ設定の最上部に配置されています。\r\n"
                   L"\u2022 最小化 (-) はタスクバーへ、閉じる (×) はその他のオプションで設定。\r\n"
                   L"\u2022 タブと一覧には細い青色のスクロールバーを採用しています。\r\n"
                   L"\u2022 通知メッセージは一般設定のその他のオプション上に配置されています。\r\n"
                   L"\u2022 ポータブル保存が標準で、アトミック書込と .bak 復旧に対応。\r\n"
                   L"\u2022 バックアップ（7日・12:00・最大10件）は .zip（backup.env・スキン・順序等）。\r\n"
                   L"\u2022 GitHub直接更新：青色%バー・SHA-256検証・自動置換・再起動。\r\n"
                   L"\u2022 最新版でも「強制更新」で設定を保ったまま上書き再インストール可能。\r\n"
                   L"\u2022 ネットワーク接続選択で監視対象アダプタを絞り込めます。\r\n"
                   L"\u2022 ダブルクリック動作（詳細・履歴・指定アプリ）を設定できます。\r\n"
                   L"\u2022 タスクバーでは横並び配置・数値右揃え・使用率グラフが使えます。\r\n"
                   L"\u2022 Direct2D は背景透過を有効にし、背景色の自動設定をオフにします。\r\n"
                   L"\u2022 通信量はトラフィック履歴、IP等は接続詳細で確認できます。\r\n"
                   L"\u2022 単位設定で Byte/bit・短縮表示・値と単位の空白を切替できます。\r\n"
                   L"\u2022 plugins\\ 内のプラグイン設定も自動でバックアップ対象になります。\r\n"
                   L"\u2022 センサーは LibreHardwareMonitor 0.9.6.0（任意で PawnIO 対応）。";
        if (bcp.rfind(L"ko", 0) == 0)
            return L"\u2022 위젯/트레이 우클릭으로 옵션, 스킨, 기록, 연결 정보를 열 수 있습니다.\r\n"
                   L"\u2022 모든 설정과 21개 언어가 재시작 없이 즉시 저장·적용됩니다.\r\n"
                   L"\u2022 위젯을 자유 이동하거나 위치 잠금·마우스 통과를 켜세요.\r\n"
                   L"\u2022 위젯 탭에서 투명도(10%–100%)와 모서리 위치 복원을 조절할 수 있습니다.\r\n"
                   L"\u2022 위젯 탭에서 추가 정보 표시와 이름 약어 옵션을 바로 전환하세요.\r\n"
                   L"\u2022 위젯 탭에서 기본 모서리와 여백(0.5–2.5 cm, 기본 1.5 cm)을 고를 수 있습니다.\r\n"
                   L"\u2022 다크 글꼴 선택기: 위젯 최대 50(자동 확대), 작업 표시줄 최대 15.\r\n"
                   L"\u2022 지표 옵션에서 체크박스, 이름 더블 클릭 또는 이름 선택+Enter로 전환하세요.\r\n"
                   L"\u2022 값 더블 클릭(F2)으로 이름 변경, Alt+화살표 키와 버튼으로 순서를 바꾸세요.\r\n"
                   L"\u2022 색상 클릭 시 실시간 미리보기와 이웃 색상 3회 깜박임을 제공합니다.\r\n"
                   L"\u2022 기본값은 스킨 기본 색상을 복원하며 이전 상태 복원으로 되돌릴 수 있습니다.\r\n"
                   L"\u2022 옵션, 위젯, 트레이 아이콘에서 다크 툴팁이 표시됩니다.\r\n"
                   L"\u2022 스킨 변경에서 Windows 테마 또는 지정 시간 자동 전환을 설정하세요.\r\n"
                   L"\u2022 사용자 스킨(.ini / .xml)은 skins\\ 폴더에 추가하세요.\r\n"
                   L"\u2022 언어 선택 메뉴는 일반 설정 → 앱 설정 맨 위에 있습니다.\r\n"
                   L"\u2022 최소화(-)는 작업 표시줄, 닫기(×)는 기타 옵션에서 설정합니다.\r\n"
                   L"\u2022 탭과 목록에 얇은 파란색 스크롤바가 적용되었습니다.\r\n"
                   L"\u2022 알림 메시지는 일반 설정의 기타 옵션 바로 위에 있습니다.\r\n"
                   L"\u2022 포터블 저장이 기본이며 원자적 기록과 .bak 복구를 지원합니다.\r\n"
                   L"\u2022 백업(7일, 12:00, 최대 10개)은 .zip(backup.env + 스킨/플러그인/순서)로 저장합니다.\r\n"
                   L"\u2022 GitHub 직접 업데이트: 파란 % 바, SHA-256 검증, 자동 파일 교체.\r\n"
                   L"\u2022 최신 상태에서도 강제 업데이트로 데이터를 유지하며 재설치 가능합니다.\r\n"
                   L"\u2022 네트워크 연결 선택으로 활성 어댑터만 모니터링하세요.\r\n"
                   L"\u2022 더블 클릭 동작(상세, 기록, 지정 앱 등)을 자유롭게 지정하세요.\r\n"
                   L"\u2022 작업 표시줄에서 가로 배치, 값 오른쪽 정렬, 그래프를 켤 수 있습니다.\r\n"
                   L"\u2022 Direct2D는 투명 배경 켜기 및 자동 배경색 끄기가 필요합니다.\r\n"
                   L"\u2022 일일/월간 사용량은 트래픽 기록, IP는 연결 정보에서 확인하세요.\r\n"
                   L"\u2022 단위 설정에서 Byte/bit, 축약 모드, 값/단위 공백을 전환하세요.\r\n"
                   L"\u2022 plugins\\ 폴더의 플러그인 설정도 백업에 자동 포함됩니다.\r\n"
                   L"\u2022 센서는 LibreHardwareMonitor 0.9.6.0(선택적 PawnIO 지원)을 사용합니다.";
        if (bcp == L"zh-CN")
            return L"\u2022 右键点击小组件或托盘图标即可打开选项、皮肤、历史记录与详情。\r\n"
                   L"\u2022 所有设置与 21 种语言均实时保存生效，无需重启。\r\n"
                   L"\u2022 可自由拖动小组件，或启用锁定位置与鼠标穿透。\r\n"
                   L"\u2022 在小组件标签页直接调整不透明度（10%–100%）与还原角落位置。\r\n"
                   L"\u2022 在小组件标签页切换显示更多信息与缩写指标名称。\r\n"
                   L"\u2022 在小组件其他功能中选择默认角落与边距（0.5–2.5 cm，默认 1.5 cm）。\r\n"
                   L"\u2022 内置深色字体选择器：小组件最大 50（自动缩放），任务栏最大 15。\r\n"
                   L"\u2022 在指标选项中可通过复选框、双击名称或选中名称按 Enter 勾选/取消。\r\n"
                   L"\u2022 双击数值（或按 F2）可重命名；使用 Alt+方向键或上下按钮可调整顺序。\r\n"
                   L"\u2022 点击颜色可实时悬停预览，并在面板中闪烁 3 次相邻颜色作参考。\r\n"
                   L"\u2022 恢复默认可还原皮肤原始颜色；“恢复上一状态”可撤销重置。\r\n"
                   L"\u2022 悬停于选项、小组件或托盘图标均可查看深色实时提示。\r\n"
                   L"\u2022 在更换皮肤中支持随 Windows 主题或自定义时间段自动切换。\r\n"
                   L"\u2022 将自定义皮肤（.ini / .xml）放入 skins\\ 文件夹即可使用。\r\n"
                   L"\u2022 语言下拉框位于常规设置 → 应用程序设置顶部。\r\n"
                   L"\u2022 最小化 (-) 收至任务栏；关闭按钮 (×) 在其他选项中设置。\r\n"
                   L"\u2022 主标签页与列表均使用纤细的蓝色滚动条。\r\n"
                   L"\u2022 通知消息位于常规设置中的其他选项上方。\r\n"
                   L"\u2022 默认便携模式保存到程序目录，支持原子写入与 .bak 自动恢复。\r\n"
                   L"\u2022 备份（默认 7 天、12:00、最多 10 份）打包为 .zip（backup.env + 皮肤/插件/顺序）。\r\n"
                   L"\u2022 更新器直连 GitHub，带蓝色 % 进度条、SHA-256 校验与自动替换。\r\n"
                   L"\u2022 即使已是最新也可勾选强制更新，保留数据覆盖重装。\r\n"
                   L"\u2022 通过“选择网络连接”仅监控当前活跃网卡。\r\n"
                   L"\u2022 可自定义双击动作（连接详情、流量历史或指定程序）。\r\n"
                   L"\u2022 任务栏支持横向排列、数值右对齐与资源占用图。\r\n"
                   L"\u2022 Direct2D 需开启透明背景并关闭自动匹配任务栏背景色。\r\n"
                   L"\u2022 在流量历史查看日/月统计，在连接详情查看 IP 与速率。\r\n"
                   L"\u2022 在单位设置中切换 Byte/bit、短模式及数值/单位空格。\r\n"
                   L"\u2022 plugins\\ 中的插件配置也会递归纳入备份与还原。\r\n"
                   L"\u2022 传感器采用 LibreHardwareMonitor 0.9.6.0，可选安装签名版 PawnIO。";
        if (bcp == L"zh-TW")
            return L"\u2022 右鍵點擊小工具或系統匣圖示即可開啟選項、面板、歷史與詳細資料。\r\n"
                   L"\u2022 所有設定與 21 種語言皆即時儲存套用，無需重新啟動。\r\n"
                   L"\u2022 可自由拖曳小工具，或啟用鎖定位置與滑鼠穿透。\r\n"
                   L"\u2022 在小工具分頁直接調整不透明度（10%–100%）與還原角落位置。\r\n"
                   L"\u2022 在小工具分頁切換顯示更多資訊與縮寫指標名稱。\r\n"
                   L"\u2022 在小工具其他功能中選擇預設角落與邊距（0.5–2.5 cm，預設 1.5 cm）。\r\n"
                   L"\u2022 內建深色字型選擇器：小工具最大 50（自動縮放），工作列最大 15。\r\n"
                   L"\u2022 在指標選項中可透過核取方塊、雙擊名稱或選取名稱按 Enter 勾選/取消。\r\n"
                   L"\u2022 雙擊數值（或按 F2）可重新命名；使用 Alt+方向鍵或上下按鈕可調整順序。\r\n"
                   L"\u2022 點擊色彩可即時懸停預覽，並在面板中閃爍 3 次相鄰色彩供參考。\r\n"
                   L"\u2022 還原預設可恢復面板原始色彩；「還原上一狀態」可復原重設。\r\n"
                   L"\u2022 滑鼠懸停於選項、小工具或系統匣圖示皆顯示深色即時提示。\r\n"
                   L"\u2022 在更換面板中支援隨 Windows 主題或自訂時段自動切換。\r\n"
                   L"\u2022 將自訂面板（.ini / .xml）放入 skins\\ 資料夾即可使用。\r\n"
                   L"\u2022 語言下拉選單位於一般設定 → 應用程式設定頂端。\r\n"
                   L"\u2022 最小化 (-) 收至工作列；關閉按鈕 (×) 在其他選項中設定。\r\n"
                   L"\u2022 主分頁與清單皆採用纖細的藍色捲動條。\r\n"
                   L"\u2022 通知訊息位於一般設定中的其他選項上方。\r\n"
                   L"\u2022 預設可攜模式儲存至程式資料夾，支援原子寫入與 .bak 自動復原。\r\n"
                   L"\u2022 備份（預設 7 天、12:00、最多 10 份）封裝為 .zip（backup.env + 面板/外掛/順序）。\r\n"
                   L"\u2022 更新器直連 GitHub，含藍色 % 進度列、SHA-256 驗證與自動取代。\r\n"
                   L"\u2022 即使已是最新也可勾選強制更新，保留資料覆蓋重裝。\r\n"
                   L"\u2022 透過「選擇網路連線」僅監控目前作用中的網卡。\r\n"
                   L"\u2022 可自訂連按兩下動作（連線詳細資料、流量歷史或指定程式）。\r\n"
                   L"\u2022 工作列支援橫向排列、數值靠右對齊與資源使用圖。\r\n"
                   L"\u2022 Direct2D 需開啟透明背景並關閉自動符合工作列背景色。\r\n"
                   L"\u2022 在流量歷史檢視日／月統計，在連線詳細資料檢視 IP 與速率。\r\n"
                   L"\u2022 在單位設定中切換 Byte/bit、精簡模式及數值／單位空格。\r\n"
                   L"\u2022 plugins\\ 中的外掛設定亦會遞迴納入備份與還原。\r\n"
                   L"\u2022 感測器採用 LibreHardwareMonitor 0.9.6.0，可選裝簽章版 PawnIO。";
        return L"\u2022 Right-click the Widget or tray icon to open Options, Skins, Traffic History, and Details.\r\n"
               L"\u2022 All settings and switches across 21 languages save and apply live without restarting.\r\n"
               L"\u2022 Drag the Widget freely or enable Lock Widget Position and Mouse Penetrate.\r\n"
               L"\u2022 Adjust opacity (10%–100%) and reset corner position in the Desktop Widget tab.\r\n"
               L"\u2022 Toggle Show more info and Abbreviate metric names right in the Desktop Widget tab.\r\n"
               L"\u2022 Pick Default corner and Margin (0.5–2.5 cm; default 1.5 cm) under Widget → Other Functions.\r\n"
               L"\u2022 Built-in dark font picker: up to 50 on Widget (auto-scaling) and up to 15 on Taskbar.\r\n"
               L"\u2022 In Metric Options, click the checkbox, double-click the item name, or press Enter on the name to toggle.\r\n"
               L"\u2022 Double-click a value (or press F2) to rename; use Abbreviate, Bold, Move Up/Down, or Alt+Arrow.\r\n"
               L"\u2022 Click a color for live hover preview and a 3x neighbor-color reference flash.\r\n"
               L"\u2022 Restore Default restores native skin colors; Restore Previous State undoes the reset.\r\n"
               L"\u2022 Dark hover tooltips appear live over options, the Widget, and the system tray icon.\r\n"
               L"\u2022 In Change Skin, switch automatically by Windows theme or a custom time schedule.\r\n"
               L"\u2022 Place custom themes (.ini / .xml) inside the skins\\ folder to load them.\r\n"
               L"\u2022 The Languages: selector sits at the top of General Settings → Application Settings.\r\n"
               L"\u2022 Minimize (-) sends Options to the taskbar; configure Close (×) under Other Options.\r\n"
               L"\u2022 Main tabs and lists use slim blue scrollbars for a cleaner workspace.\r\n"
               L"\u2022 Notification Messages sit directly above Other Options in General Settings.\r\n"
               L"\u2022 Save to program folder is the portable default with atomic (.bak) auto-recovery.\r\n"
               L"\u2022 Backups (7 days, 12:00, max 10) save .zip archives (backup.env + skins/plugins/order) selectively.\r\n"
               L"\u2022 Direct GitHub updater features a blue % bar, SHA-256 check, and auto file replacement.\r\n"
               L"\u2022 Even when up to date, Force update reinstalls cleanly while preserving your settings.\r\n"
               L"\u2022 Use Select Network Connections to monitor only your active adapter (Wi-Fi or Ethernet).\r\n"
               L"\u2022 Customize double-click actions (Details, History, Task Manager, or a specific app).\r\n"
               L"\u2022 Enable horizontal layout, right-aligned values, or usage graphs in Taskbar Metrics.\r\n"
               L"\u2022 Direct2D rendering requires Transparent background on and auto taskbar color off.\r\n"
               L"\u2022 Check daily/monthly usage in Traffic History and IPs/rates in Connection Details.\r\n"
               L"\u2022 Switch Byte/bit, compact speed mode, and value/unit spacing in Unit Settings.\r\n"
               L"\u2022 Drop plugins (.dll) into plugins\\; nested plugin configs are backed up automatically.\r\n"
               L"\u2022 Sensors use LibreHardwareMonitor 0.9.6.0; optional signed PawnIO extends CPU/mobo readings.";
    }

    inline void GetResetFactoryTexts(CString& btnText, CString& confirmText, CString& doneText)
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR") {
            btnText = L"Restaurar padrões de fábrica...";
            confirmText = L"Deseja restaurar todas as configurações do programa para os padrões originais?\r\n\r\nUm backup completo será salvo automaticamente na pasta \"config-backup\" antes da restauração.";
            doneText = L"Configurações restauradas para os padrões originais!\r\nBackup salvo em:\r\n";
        } else if (bcp == L"pt-PT") {
            btnText = L"Repor predefinições de fábrica...";
            confirmText = L"Pretende repor todas as definições da aplicação para os valores originais?\r\n\r\nSerá guardada automaticamente uma cópia de segurança na pasta \"config-backup\" antes de repor.";
            doneText = L"Definições repostas para os valores originais!\r\nCópia de segurança guardada em:\r\n";
        } else if (bcp.rfind(L"es", 0) == 0) {
            btnText = L"Restablecer valores de fábrica...";
            confirmText = L"¿Desea restablecer toda la configuración a los valores originales?\r\n\r\nSe creará una copia de seguridad en la carpeta \"config-backup\".";
            doneText = L"Configuración restablecida.\r\nCopia guardada en:\r\n";
        } else if (bcp.rfind(L"fr", 0) == 0) {
            btnText = L"Réinitialiser par défaut...";
            confirmText = L"Réinitialiser tous les paramètres aux valeurs d'origine ?\r\n\r\nUne sauvegarde sera enregistrée dans le dossier \"config-backup\".";
            doneText = L"Paramètres réinitialisés.\r\nSauvegarde enregistrée dans :\r\n";
        } else if (bcp.rfind(L"de", 0) == 0) {
            btnText = L"Auf Standard zurücksetzen...";
            confirmText = L"Alle Einstellungen auf Standardwerte zurücksetzen?\r\n\r\nEine Sicherung wird im Ordner \"config-backup\" gespeichert.";
            doneText = L"Einstellungen zurückgesetzt.\r\nSicherung gespeichert in:\r\n";
        } else if (bcp.rfind(L"it", 0) == 0) {
            btnText = L"Ripristina predefiniti...";
            confirmText = L"Ripristinare tutte le impostazioni ai valori originali?\r\n\r\nUn backup verrà salvato nella cartella \"config-backup\".";
            doneText = L"Impostazioni ripristinate.\r\nBackup salvato in:\r\n";
        } else if (bcp.rfind(L"nl", 0) == 0) {
            btnText = L"Standaardwaarden herstellen...";
            confirmText = L"Alle instellingen herstellen naar de originele waarden?\r\n\r\nEr wordt een back-up opgeslagen in de map \"config-backup\".";
            doneText = L"Instellingen hersteld.\r\nBack-up opgeslagen in:\r\n";
        } else if (bcp.rfind(L"ru", 0) == 0) {
            btnText = L"Сбросить настройки...";
            confirmText = L"Сбросить все настройки к исходным значениям?\r\n\r\nРезервная копия будет сохранена в папку \"config-backup\".";
            doneText = L"Настройки сброшены.\r\nРезервная копия сохранена в:\r\n";
        } else if (bcp.rfind(L"uk", 0) == 0) {
            btnText = L"Скинути налаштування...";
            confirmText = L"Скинути всі налаштування до початкових?\r\n\r\nРезервну копію буде збережено в папку \"config-backup\".";
            doneText = L"Налаштування скинуто.\r\nРезервну копію збережено в:\r\n";
        } else if (bcp.rfind(L"pl", 0) == 0) {
            btnText = L"Przywróć ustawienia fabryczne...";
            confirmText = L"Czy przywrócić wszystkie ustawienia do wartości domyślnych?\r\n\r\nKopia zapasowa zostanie zapisana w folderze \"config-backup\".";
            doneText = L"Przywrócono ustawienia fabryczne.\r\nKopia zapisana w:\r\n";
        } else if (bcp.rfind(L"tr", 0) == 0) {
            btnText = L"Fabrika ayarlarına sıfırla...";
            confirmText = L"Tüm ayarlar varsayılan değerlere sıfırlansın mı?\r\n\r\nMevcut yapılandırmanın yedeği önce \"config-backup\" klasörüne kaydedilecektir.";
            doneText = L"Ayarlar fabrika değerlerine sıfırlandı.\r\nYedek konumu:\r\n";
        } else if (bcp.rfind(L"hu", 0) == 0) {
            btnText = L"Gyári beállítások visszaállítása...";
            confirmText = L"Minden beállítást visszaállít az eredeti értékekre?\r\n\r\nA biztonsági mentés először a \"config-backup\" mappába kerül.";
            doneText = L"Beállítások visszaállítva.\r\nBiztonsági mentés helye:\r\n";
        } else if (bcp.rfind(L"sl", 0) == 0) {
            btnText = L"Ponastavi na tovarniške nastavitve...";
            confirmText = L"Želite ponastaviti vse nastavitve na privzete vrednosti?\r\n\r\nVarnostna kopija bo najprej shranjena v mapo \"config-backup\".";
            doneText = L"Nastavitve so bile ponastavljene.\r\nVarnostna kopija shranjena v:\r\n";
        } else if (bcp.rfind(L"he", 0) == 0) {
            btnText = L"אפס להגדרות יצרן...";
            confirmText = L"האם לאפס את כל ההגדרות לברירות המחדל המקוריות?\r\n\r\nגיבוי מלא יישמר תחילה בתיקייה \"config-backup\".";
            doneText = L"ההגדרות אופסו להגדרות היצרן.\r\nהגיבוי נשמר ב:\r\n";
        } else if (bcp.rfind(L"vi", 0) == 0) {
            btnText = L"Khôi phục mặc định gốc...";
            confirmText = L"Bạn có muốn khôi phục toàn bộ cài đặt về mặc định ban đầu không?\r\n\r\nBản sao lưu sẽ được tự động lưu vào thư mục \"config-backup\" trước khi khôi phục.";
            doneText = L"Đã khôi phục cài đặt mặc định!\r\nBản sao lưu được lưu tại:\r\n";
        } else if (bcp.rfind(L"ja", 0) == 0) {
            btnText = L"初期設定にリセット...";
            confirmText = L"すべての設定を初期値に戻しますか？\r\n\r\nリセット前に現在の設定のバックアップが \"config-backup\" フォルダに保存されます。";
            doneText = L"初期設定にリセットしました。\r\nバックアップの保存先:\r\n";
        } else if (bcp.rfind(L"ko", 0) == 0) {
            btnText = L"공장 초기값으로 복원...";
            confirmText = L"모든 설정을 기본값으로 초기화하시겠습니까?\r\n\r\n초기화 전에 현재 설정이 \"config-backup\" 폴더에 자동 백업됩니다.";
            doneText = L"설정이 초기값으로 복원되었습니다.\r\n백업 위치:\r\n";
        } else if (bcp == L"zh-CN") {
            btnText = L"恢复出厂默认设置...";
            confirmText = L"确定要将所有设置恢复为初始默认值吗？\r\n\r\n恢复前当前配置将自动备份到 \"config-backup\" 文件夹。";
            doneText = L"已恢复为出厂默认设置！\r\n备份已保存至：\r\n";
        } else if (bcp == L"zh-TW") {
            btnText = L"還原出廠預設值...";
            confirmText = L"確定要將所有設定還原為初始預設值嗎？\r\n\r\n還原前目前的設定會自動備份至 \"config-backup\" 資料夾。";
            doneText = L"已還原為出廠預設值！\r\n備份已儲存至：\r\n";
        } else {
            btnText = L"Reset to factory defaults...";
            confirmText = L"Reset all settings back to factory defaults?\r\n\r\nA backup of your current configuration will be saved in the \"config-backup\" folder first.";
            doneText = L"Settings reset to factory defaults!\r\nBackup saved to:\r\n";
        }
    }

    inline void GetYesNoTexts(const wchar_t*& yesText, const wchar_t*& noText)
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR" || bcp == L"pt-PT") { yesText = L"Sim"; noText = L"Não"; }
        else if (bcp.rfind(L"es", 0) == 0) { yesText = L"Sí"; noText = L"No"; }
        else if (bcp.rfind(L"fr", 0) == 0) { yesText = L"Oui"; noText = L"Non"; }
        else if (bcp.rfind(L"de", 0) == 0) { yesText = L"Ja"; noText = L"Nein"; }
        else if (bcp.rfind(L"it", 0) == 0) { yesText = L"Sì"; noText = L"No"; }
        else if (bcp.rfind(L"nl", 0) == 0) { yesText = L"Ja"; noText = L"Nee"; }
        else if (bcp.rfind(L"ru", 0) == 0) { yesText = L"Да"; noText = L"Нет"; }
        else if (bcp.rfind(L"uk", 0) == 0) { yesText = L"Так"; noText = L"Ні"; }
        else if (bcp.rfind(L"pl", 0) == 0) { yesText = L"Tak"; noText = L"Nie"; }
        else if (bcp.rfind(L"tr", 0) == 0) { yesText = L"Evet"; noText = L"Hayır"; }
        else if (bcp.rfind(L"hu", 0) == 0) { yesText = L"Igen"; noText = L"Nem"; }
        else if (bcp.rfind(L"sl", 0) == 0) { yesText = L"Da"; noText = L"Ne"; }
        else if (bcp.rfind(L"he", 0) == 0) { yesText = L"כן"; noText = L"לא"; }
        else if (bcp.rfind(L"vi", 0) == 0) { yesText = L"Có"; noText = L"Không"; }
        else if (bcp.rfind(L"ja", 0) == 0) { yesText = L"はい"; noText = L"いいえ"; }
        else if (bcp.rfind(L"ko", 0) == 0) { yesText = L"예"; noText = L"아니오"; }
        else if (bcp == L"zh-CN" || bcp == L"zh-TW") { yesText = L"是"; noText = L"否"; }
        else { yesText = L"Yes"; noText = L"No"; }
    }

    inline const wchar_t* GetDontShowAgainText()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR" || bcp == L"pt-PT") return L"Não mostrar novamente";
        if (bcp.rfind(L"es", 0) == 0) return L"No volver a mostrar";
        if (bcp.rfind(L"fr", 0) == 0) return L"Ne plus afficher";
        if (bcp.rfind(L"de", 0) == 0) return L"Nicht mehr anzeigen";
        if (bcp.rfind(L"it", 0) == 0) return L"Non mostrare più";
        if (bcp.rfind(L"nl", 0) == 0) return L"Dit niet opnieuw tonen";
        if (bcp.rfind(L"ru", 0) == 0) return L"Больше не показывать";
        if (bcp.rfind(L"uk", 0) == 0) return L"Більше не показувати";
        if (bcp.rfind(L"pl", 0) == 0) return L"Nie pokazuj ponownie";
        if (bcp.rfind(L"tr", 0) == 0) return L"Bir daha gösterme";
        if (bcp.rfind(L"hu", 0) == 0) return L"Ne jelenjen meg újra";
        if (bcp.rfind(L"sl", 0) == 0) return L"Ne prikazuj več";
        if (bcp.rfind(L"he", 0) == 0) return L"אל תציג שוב";
        if (bcp.rfind(L"vi", 0) == 0) return L"Không hiển thị lại";
        if (bcp.rfind(L"ja", 0) == 0) return L"次回から表示しない";
        if (bcp.rfind(L"ko", 0) == 0) return L"다시 표시하지 않음";
        if (bcp == L"zh-CN") return L"以后不再显示";
        if (bcp == L"zh-TW") return L"以後不再顯示";
        return L"Don't show this again";
    }

    inline void GetCloseActionTexts(CString& labelText, CString& toTrayText, CString& exitAppText)
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR") {
            labelText = L"Botão Fechar";
            toTrayText = L"Minimizar para a bandeja do sistema";
            exitAppText = L"Fechar e sair do programa";
        } else if (bcp == L"pt-PT") {
            labelText = L"Botão Fechar";
            toTrayText = L"Minimizar para a área de notificação";
            exitAppText = L"Fechar e sair da aplicação";
        } else if (bcp.rfind(L"es", 0) == 0) {
            labelText = L"Botón Cerrar";
            toTrayText = L"Minimizar a la bandeja del sistema";
            exitAppText = L"Cerrar y salir del programa";
        } else if (bcp.rfind(L"fr", 0) == 0) {
            labelText = L"Bouton Fermer";
            toTrayText = L"Réduire dans la zone de notification";
            exitAppText = L"Fermer et quitter le programme";
        } else if (bcp.rfind(L"de", 0) == 0) {
            labelText = L"Schließen-Schaltfläche";
            toTrayText = L"In den Infobereich minimieren";
            exitAppText = L"Programm beenden";
        } else if (bcp.rfind(L"it", 0) == 0) {
            labelText = L"Pulsante Chiudi";
            toTrayText = L"Riduci nell'area di notifica";
            exitAppText = L"Chiudi ed esci dal programma";
        } else if (bcp.rfind(L"nl", 0) == 0) {
            labelText = L"Sluitknop";
            toTrayText = L"Minimaliseren naar systeemvak";
            exitAppText = L"Programma afsluiten";
        } else if (bcp.rfind(L"ru", 0) == 0) {
            labelText = L"Кнопка Закрытия";
            toTrayText = L"Сворачивать в системный трей";
            exitAppText = L"Закрывать и выходить из программы";
        } else if (bcp.rfind(L"uk", 0) == 0) {
            labelText = L"Кнопка Закриття";
            toTrayText = L"Згортати в системний трей";
            exitAppText = L"Закривати й виходити з програми";
        } else if (bcp.rfind(L"pl", 0) == 0) {
            labelText = L"Przycisk Zamknij";
            toTrayText = L"Minimalizuj do zasobnika systemowego";
            exitAppText = L"Zamknij i wyjdź z programu";
        } else if (bcp.rfind(L"tr", 0) == 0) {
            labelText = L"Kapat Düğmesi";
            toTrayText = L"Sistem tepsisine küçült";
            exitAppText = L"Programdan çık";
        } else if (bcp.rfind(L"hu", 0) == 0) {
            labelText = L"Bezárás Gomb";
            toTrayText = L"Kicsinyítés a tálca értesítési területére";
            exitAppText = L"Kilépés a programból";
        } else if (bcp.rfind(L"sl", 0) == 0) {
            labelText = L"Gumb za Zapiranje";
            toTrayText = L"Minimiraj v sistemsko vrstico";
            exitAppText = L"Zapri in končaj program";
        } else if (bcp.rfind(L"he", 0) == 0) {
            labelText = L"לחצן סגירה";
            toTrayText = L"מזער למגש המערכת";
            exitAppText = L"סגור וצא מהתוכנית";
        } else if (bcp.rfind(L"vi", 0) == 0) {
            labelText = L"Nút Đóng";
            toTrayText = L"Thu nhỏ xuống khay hệ thống";
            exitAppText = L"Đóng và thoát chương trình";
        } else if (bcp.rfind(L"ja", 0) == 0) {
            labelText = L"閉じるボタン";
            toTrayText = L"システムトレイに最小化";
            exitAppText = L"終了してプログラムを閉じる";
        } else if (bcp.rfind(L"ko", 0) == 0) {
            labelText = L"닫기 버튼";
            toTrayText = L"시스템 트레이로 최소화";
            exitAppText = L"프로그램 종료";
        } else if (bcp == L"zh-CN") {
            labelText = L"关闭按钮";
            toTrayText = L"最小化到系统托盘";
            exitAppText = L"关闭并退出程序";
        } else if (bcp == L"zh-TW") {
            labelText = L"關閉按鈕";
            toTrayText = L"最小化至系統匣";
            exitAppText = L"關閉並結束程式";
        } else {
            labelText = L"Close Button";
            toTrayText = L"Minimize to system tray";
            exitAppText = L"Exit application";
        }
    }

    inline CString GetAllDisksText()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR" || bcp == L"pt-PT") return L"Todos";
        if (bcp.rfind(L"es", 0) == 0) return L"Todos";
        if (bcp.rfind(L"fr", 0) == 0) return L"Tous";
        if (bcp.rfind(L"de", 0) == 0) return L"Alle";
        if (bcp.rfind(L"it", 0) == 0) return L"Tutti";
        if (bcp.rfind(L"nl", 0) == 0) return L"Alle";
        if (bcp.rfind(L"ru", 0) == 0) return L"Все";
        if (bcp.rfind(L"uk", 0) == 0) return L"Усі";
        if (bcp.rfind(L"pl", 0) == 0) return L"Wszystkie";
        if (bcp.rfind(L"tr", 0) == 0) return L"Tümü";
        if (bcp.rfind(L"hu", 0) == 0) return L"Összes";
        if (bcp.rfind(L"sl", 0) == 0) return L"Vsi";
        if (bcp.rfind(L"he", 0) == 0) return L"הכול";
        if (bcp.rfind(L"vi", 0) == 0) return L"Tất cả";
        if (bcp.rfind(L"ja", 0) == 0) return L"すべて";
        if (bcp.rfind(L"ko", 0) == 0) return L"전체";
        if (bcp == L"zh-CN" || bcp == L"zh-TW") return L"全部";
        return L"All";
    }

    inline void GetCompactTextToggleLabels(const wchar_t*& showCompact, const wchar_t*& showExpanded, const wchar_t*& checkboxLabel)
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR" || bcp == L"pt-PT") { showCompact = L"Mostrar Texto Compacto"; showExpanded = L"Mostrar Texto Completo"; checkboxLabel = L"Abreviar nomes das métricas no Widget"; }
        else if (bcp.rfind(L"es", 0) == 0) { showCompact = L"Mostrar Texto Compacto"; showExpanded = L"Mostrar Texto Completo"; checkboxLabel = L"Abreviar nombres de métricas en el Widget"; }
        else if (bcp.rfind(L"fr", 0) == 0) { showCompact = L"Afficher Le Texte Compact"; showExpanded = L"Afficher Le Texte Complet"; checkboxLabel = L"Abréger les noms des métriques sur le Widget"; }
        else if (bcp.rfind(L"de", 0) == 0) { showCompact = L"Kompakten Text Anzeigen"; showExpanded = L"Vollständigen Text Anzeigen"; checkboxLabel = L"Messwertnamen im Widget abkürzen"; }
        else if (bcp.rfind(L"it", 0) == 0) { showCompact = L"Mostra Testo Compatto"; showExpanded = L"Mostra Testo Completo"; checkboxLabel = L"Abbrevia nomi delle metriche nel Widget"; }
        else if (bcp.rfind(L"nl", 0) == 0) { showCompact = L"Compacte Tekst Tonen"; showExpanded = L"Volledige Tekst Tonen"; checkboxLabel = L"Metrieknamen in Widget afkorten"; }
        else if (bcp.rfind(L"ru", 0) == 0) { showCompact = L"Компактный Текст"; showExpanded = L"Полный Текст"; checkboxLabel = L"Сокращать названия метрик в виджете"; }
        else if (bcp.rfind(L"uk", 0) == 0) { showCompact = L"Компактний Текст"; showExpanded = L"Повний Текст"; checkboxLabel = L"Скорочувати назви метрик у віджеті"; }
        else if (bcp.rfind(L"pl", 0) == 0) { showCompact = L"Pokaż Krótki Tekst"; showExpanded = L"Pokaż Pełny Tekst"; checkboxLabel = L"Skracaj nazwy metryk w widżecie"; }
        else if (bcp.rfind(L"tr", 0) == 0) { showCompact = L"Kısa Metin Göster"; showExpanded = L"Tam Metin Göster"; checkboxLabel = L"Widget'ta ölçüm adlarını kısalt"; }
        else if (bcp.rfind(L"hu", 0) == 0) { showCompact = L"Tömör Szöveg Megjelenítése"; showExpanded = L"Teljes Szöveg Megjelenítése"; checkboxLabel = L"Mérőszámnevek rövidítése a widgeten"; }
        else if (bcp.rfind(L"sl", 0) == 0) { showCompact = L"Prikaži Kratko Besedilo"; showExpanded = L"Prikaži Polno Besedilo"; checkboxLabel = L"Skrajšaj imena meritev v pripomočku"; }
        else if (bcp.rfind(L"he", 0) == 0) { showCompact = L"הצג טקסט קצר"; showExpanded = L"הצג טקסט מלא"; checkboxLabel = L"קצר שמות מדדים בווידג'ט"; }
        else if (bcp.rfind(L"vi", 0) == 0) { showCompact = L"Hiện Chữ Rút Gọn"; showExpanded = L"Hiện Chữ Đầy Đủ"; checkboxLabel = L"Viết tắt tên chỉ số trên Widget"; }
        else if (bcp.rfind(L"ja", 0) == 0) { showCompact = L"短縮テキストを表示"; showExpanded = L"完全テキストを表示"; checkboxLabel = L"ウィジェットの指標名を短縮表示"; }
        else if (bcp.rfind(L"ko", 0) == 0) { showCompact = L"짧은 텍스트 표시"; showExpanded = L"전체 텍스트 표시"; checkboxLabel = L"위젯의 지표 이름 줄이기"; }
        else if (bcp == L"zh-CN") { showCompact = L"显示简短文本"; showExpanded = L"显示完整文本"; checkboxLabel = L"在小组件中缩写指标名称"; }
        else if (bcp == L"zh-TW") { showCompact = L"顯示簡短文字"; showExpanded = L"顯示完整文字"; checkboxLabel = L"在小工具中縮寫指標名稱"; }
        else { showCompact = L"Show Compact Text"; showExpanded = L"Show Full Text"; checkboxLabel = L"Abbreviate metric names on Widget"; }
    }

    inline std::wstring GetShortMetricLabelForBcp(DisplayItem item, const std::wstring& bcp)
    {
        if (item == TDI_MEMORY)
        {
            if (bcp.rfind(L"nl", 0) == 0) return L"GEH: ";
            if (bcp.rfind(L"de", 0) == 0) return L"RAM: ";
            if (bcp.rfind(L"fr", 0) == 0) return L"MÉM: ";
            if (bcp.rfind(L"pl", 0) == 0) return L"PAM: ";
            if (bcp.rfind(L"tr", 0) == 0) return L"BEL: ";
            if (bcp.rfind(L"ru", 0) == 0) return L"ОЗУ: ";
            if (bcp.rfind(L"uk", 0) == 0) return L"ОЗП: ";
            if (bcp.rfind(L"sl", 0) == 0) return L"POM: ";
            if (bcp.rfind(L"vi", 0) == 0) return L"RAM: ";
            if (bcp.rfind(L"he", 0) == 0) return L"זיכרון: ";
            if (bcp.rfind(L"ja", 0) == 0) return L"メモリ: ";
            if (bcp.rfind(L"ko", 0) == 0) return L"메모리: ";
            if (bcp == L"zh-CN") return L"内存: ";
            if (bcp == L"zh-TW") return L"記憶體: ";
            return L"MEM: ";
        }
        if (item == TDI_HDD_TEMP || item == TDI_HDD_USAGE)
        {
            if (bcp == L"pt-BR" || bcp == L"pt-PT") return L"HD: ";
            if (bcp.rfind(L"nl", 0) == 0) return L"SCH: ";
            if (bcp.rfind(L"ru", 0) == 0 || bcp.rfind(L"uk", 0) == 0) return L"ДСК: ";
            if (bcp.rfind(L"sl", 0) == 0) return L"TD: ";
            if (bcp.rfind(L"he", 0) == 0) return L"דיסק: ";
            if (bcp.rfind(L"ja", 0) == 0) return L"ディスク: ";
            if (bcp.rfind(L"ko", 0) == 0) return L"디스크: ";
            if (bcp == L"zh-CN") return L"硬盘: ";
            if (bcp == L"zh-TW") return L"硬碟: ";
            return L"HDD: ";
        }
        if (item == TDI_MAIN_BOARD_TEMP)
        {
            if (bcp == L"pt-BR" || bcp == L"pt-PT") return L"PL.M: ";
            if (bcp.rfind(L"es", 0) == 0) return L"PB: ";
            if (bcp.rfind(L"fr", 0) == 0) return L"CM: ";
            if (bcp.rfind(L"de", 0) == 0) return L"MB: ";
            if (bcp.rfind(L"it", 0) == 0) return L"SM: ";
            if (bcp.rfind(L"nl", 0) == 0) return L"MB: ";
            if (bcp.rfind(L"pl", 0) == 0) return L"PG: ";
            if (bcp.rfind(L"tr", 0) == 0) return L"ANAK: ";
            if (bcp.rfind(L"hu", 0) == 0) return L"ALPL: ";
            if (bcp.rfind(L"ru", 0) == 0 || bcp.rfind(L"uk", 0) == 0) return L"МП: ";
            if (bcp.rfind(L"sl", 0) == 0) return L"MP: ";
            if (bcp.rfind(L"vi", 0) == 0 || bcp.rfind(L"ja", 0) == 0 || bcp.rfind(L"ko", 0) == 0) return L"MB: ";
            if (bcp.rfind(L"he", 0) == 0) return L"לוח אם: ";
            if (bcp == L"zh-CN") return L"主板: ";
            if (bcp == L"zh-TW") return L"主機板: ";
            return L"MBD: ";
        }
        if (item == TDI_TODAY_TRAFFIC)
        {
            if (bcp == L"pt-BR" || bcp == L"pt-PT" || bcp.rfind(L"es", 0) == 0) return L"TRÁF: ";
            if (bcp.rfind(L"fr", 0) == 0 || bcp.rfind(L"it", 0) == 0) return L"TRAF: ";
            if (bcp.rfind(L"de", 0) == 0 || bcp.rfind(L"nl", 0) == 0) return L"VERK: ";
            if (bcp.rfind(L"ru", 0) == 0 || bcp.rfind(L"uk", 0) == 0) return L"ТРАФ: ";
            if (bcp.rfind(L"pl", 0) == 0) return L"RUCH: ";
            if (bcp.rfind(L"tr", 0) == 0) return L"TRF: ";
            if (bcp.rfind(L"hu", 0) == 0) return L"FORG: ";
            if (bcp.rfind(L"sl", 0) == 0) return L"PROM: ";
            if (bcp.rfind(L"he", 0) == 0) return L"תעבורה: ";
            if (bcp.rfind(L"vi", 0) == 0) return L"L.LƯỢNG: ";
            if (bcp.rfind(L"ja", 0) == 0) return L"通信量: ";
            if (bcp.rfind(L"ko", 0) == 0) return L"트래픽: ";
            if (bcp == L"zh-CN" || bcp == L"zh-TW") return L"流量: ";
            return L"TRAF: ";
        }
        if (item == TDI_CPU_FREQ)
        {
            if (bcp == L"pt-BR" || bcp == L"pt-PT" || bcp.rfind(L"it", 0) == 0) return L"FREQ. CPU: ";
            if (bcp.rfind(L"es", 0) == 0) return L"FREC. CPU: ";
            if (bcp.rfind(L"fr", 0) == 0) return L"FRÉQ. CPU: ";
            if (bcp.rfind(L"de", 0) == 0) return L"CPU-TAKT: ";
            if (bcp.rfind(L"nl", 0) == 0) return L"CPU-FRQ: ";
            if (bcp.rfind(L"ru", 0) == 0 || bcp.rfind(L"uk", 0) == 0) return L"CPU ЧАСТ: ";
            if (bcp.rfind(L"pl", 0) == 0) return L"CZĘST. CPU: ";
            if (bcp.rfind(L"tr", 0) == 0) return L"CPU FREK: ";
            if (bcp.rfind(L"hu", 0) == 0) return L"CPU ÓRA: ";
            if (bcp.rfind(L"sl", 0) == 0) return L"FREK. CPU: ";
            if (bcp.rfind(L"he", 0) == 0) return L"תדר CPU: ";
            if (bcp.rfind(L"vi", 0) == 0) return L"XUNG CPU: ";
            if (bcp.rfind(L"ja", 0) == 0) return L"CPU周波数: ";
            if (bcp.rfind(L"ko", 0) == 0) return L"CPU 클럭: ";
            if (bcp == L"zh-CN") return L"CPU频率: ";
            if (bcp == L"zh-TW") return L"CPU頻率: ";
            return L"CPU FRQ: ";
        }
        return CommonDisplayItem(item).DefaultString(true);
    }

    inline std::wstring GetShortMetricLabel(DisplayItem item)
    {
        return GetShortMetricLabelForBcp(item, CurrentBcp47());
    }

    inline std::wstring NormalizeMetricLabelKey(const std::wstring& raw)
    {
        size_t a = 0;
        size_t b = raw.size();
        auto isTrim = [](wchar_t ch) {
            return ch == L' ' || ch == L'\t' || ch == L'\r' || ch == L'\n' || ch == L':' || ch == L'\uFF1A';
        };
        while (a < b && isTrim(raw[a])) ++a;
        while (b > a && isTrim(raw[b - 1])) --b;
        std::wstring out;
        out.reserve(b - a);
        for (size_t i = a; i < b; ++i)
            out.push_back(static_cast<wchar_t>(::towlower(raw[i])));
        return out;
    }

    inline std::map<DisplayItem, std::pair<std::wstring, std::wstring>>& PrevDefaultLabels()
    {
        static std::map<DisplayItem, std::pair<std::wstring, std::wstring>> s_prev;
        return s_prev;
    }

    inline void CachePrevDefaults(const std::map<DisplayItem, std::pair<std::wstring, std::wstring>>& snapshot)
    {
        PrevDefaultLabels() = snapshot;
    }

    inline void LoadAllIniDefaultLabelKeys(std::map<DisplayItem, std::set<std::wstring>>& out)
    {
        static bool s_loaded = false;
        static std::map<DisplayItem, std::set<std::wstring>> s_cache;
        if (s_loaded)
        {
            out = s_cache;
            return;
        }
        s_loaded = true;

        auto addKey = [&](DisplayItem di, const std::wstring& val) {
            std::wstring k = NormalizeMetricLabelKey(val);
            if (!k.empty()) s_cache[di].insert(k);
        };

        // Always include standard cross-language short labels across all 20 BCP-47 tags
        static const wchar_t* kBcps[] = {
            L"pt-BR", L"pt-PT", L"es-ES", L"fr-FR", L"de-DE", L"it-IT", L"nl-NL",
            L"ru-RU", L"uk-UA", L"pl-PL", L"tr-TR", L"hu-HU", L"sl-SI", L"he-IL",
            L"vi-VN", L"ja-JP", L"ko-KR", L"zh-CN", L"zh-TW", L"en-US"
        };
        static const DisplayItem kShortItems[] = {
            TDI_MEMORY, TDI_HDD_TEMP, TDI_HDD_USAGE, TDI_MAIN_BOARD_TEMP, TDI_TODAY_TRAFFIC, TDI_CPU_FREQ
        };
        for (DisplayItem di : kShortItems)
        {
            for (const wchar_t* b : kBcps)
                addKey(di, GetShortMetricLabelForBcp(di, b));
        }

        // Standard universal metric tokens
        addKey(TDI_UP, L"↑");
        addKey(TDI_UP, L"UP");
        addKey(TDI_DOWN, L"↓");
        addKey(TDI_DOWN, L"DN");
        addKey(TDI_DOWN, L"DOWN");
        addKey(TDI_TOTAL_SPEED, L"↑↓");
        addKey(TDI_CPU, L"CPU");
        addKey(TDI_CPU_TEMP, L"CPU");
        addKey(TDI_GPU_USAGE, L"GPU");
        addKey(TDI_GPU_TEMP, L"GPU");
        addKey(TDI_HDD_USAGE, L"HD");
        addKey(TDI_HDD_USAGE, L"HDD");
        addKey(TDI_HDD_TEMP, L"HD");
        addKey(TDI_HDD_TEMP, L"HDD");
        addKey(TDI_MEMORY, L"MEM");
        addKey(TDI_MEMORY, L"RAM");

        // Parse the 8 display-label keys from every language/*.ini file once so even pre-existing
        // config.ini files written in another language auto-heal on startup without touching custom names
        std::wstring langDir = theApp.m_module_dir;
        if (!langDir.empty() && langDir.back() != L'\\' && langDir.back() != L'/')
            langDir.push_back(L'\\');
        langDir += L"language\\";
        WIN32_FIND_DATAW fd{};
        HANDLE hFind = ::FindFirstFileW((langDir + L"*.ini").c_str(), &fd);
        if (hFind != INVALID_HANDLE_VALUE)
        {
            do
            {
                if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
                    continue;
                std::ifstream ifs(langDir + fd.cFileName, std::ios::binary);
                if (!ifs) continue;
                std::string bytes((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
                size_t start = 0;
                if (bytes.size() >= 3 && static_cast<unsigned char>(bytes[0]) == 0xEF &&
                    static_cast<unsigned char>(bytes[1]) == 0xBB && static_cast<unsigned char>(bytes[2]) == 0xBF)
                    start = 3;
                int wlen = ::MultiByteToWideChar(CP_UTF8, 0, bytes.data() + start, static_cast<int>(bytes.size() - start), nullptr, 0);
                if (wlen <= 0) continue;
                std::wstring text(static_cast<size_t>(wlen), L'\0');
                ::MultiByteToWideChar(CP_UTF8, 0, bytes.data() + start, static_cast<int>(bytes.size() - start), &text[0], wlen);

                size_t pos = 0;
                while (pos < text.size())
                {
                    size_t eol = text.find(L'\n', pos);
                    std::wstring line = (eol == std::wstring::npos) ? text.substr(pos) : text.substr(pos, eol - pos);
                    pos = (eol == std::wstring::npos) ? text.size() : eol + 1;
                    if (!line.empty() && line.back() == L'\r') line.pop_back();
                    size_t eq = line.find(L'=');
                    if (eq == std::wstring::npos) continue;
                    std::wstring key = line.substr(0, eq);
                    while (!key.empty() && (key.back() == L' ' || key.back() == L'\t')) key.pop_back();
                    while (!key.empty() && (key.front() == L' ' || key.front() == L'\t')) key.erase(key.begin());
                    if (key.empty() || key[0] == L';') continue;
                    std::wstring val = line.substr(eq + 1);
                    size_t q1 = val.find(L'"');
                    size_t q2 = val.rfind(L'"');
                    if (q1 != std::wstring::npos && q2 != std::wstring::npos && q2 > q1)
                        val = val.substr(q1 + 1, q2 - q1 - 1);
                    if (key == L"IDS_UPLOAD_DISP") addKey(TDI_UP, val);
                    else if (key == L"IDS_DOWNLOAD_DISP") addKey(TDI_DOWN, val);
                    else if (key == L"IDS_TRAFFIC_USED") addKey(TDI_TODAY_TRAFFIC, val);
                    else if (key == L"IDS_CPU_FREQ") addKey(TDI_CPU_FREQ, val);
                    else if (key == L"IDS_MEMORY_DISP") addKey(TDI_MEMORY, val);
                    else if (key == L"IDS_GPU_DISP") { addKey(TDI_GPU_USAGE, val); addKey(TDI_GPU_TEMP, val); }
                    else if (key == L"IDS_HDD_DISP") { addKey(TDI_HDD_USAGE, val); addKey(TDI_HDD_TEMP, val); }
                    else if (key == L"IDS_MAINBOARD_DISP") addKey(TDI_MAIN_BOARD_TEMP, val);
                }
            } while (::FindNextFileW(hFind, &fd));
            ::FindClose(hFind);
        }
        out = s_cache;
    }

    inline bool IsKnownDefaultOrShortLabel(DisplayItem item, bool isMain, const std::wstring& curVal)
    {
        std::wstring key = NormalizeMetricLabelKey(curVal);
        if (key.empty())
            return true;
        CommonDisplayItem ci(item);
        if (key == NormalizeMetricLabelKey(ci.DefaultString(isMain)) ||
            key == NormalizeMetricLabelKey(ci.DefaultString(!isMain)))
            return true;
        const auto& prev = PrevDefaultLabels();
        auto pit = prev.find(item);
        if (pit != prev.end())
        {
            if (key == NormalizeMetricLabelKey(pit->second.first) ||
                key == NormalizeMetricLabelKey(pit->second.second))
                return true;
        }
        std::map<DisplayItem, std::set<std::wstring>> allKeys;
        LoadAllIniDefaultLabelKeys(allKeys);
        auto it = allKeys.find(item);
        if (it != allKeys.end() && it->second.find(key) != it->second.end())
            return true;
        return false;
    }

    inline const wchar_t* GetAbbreviateShortLabel()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR" || bcp == L"pt-PT") return L"Abreviar";
        if (bcp.rfind(L"es", 0) == 0) return L"Abreviar";
        if (bcp.rfind(L"fr", 0) == 0) return L"Abréger";
        if (bcp.rfind(L"de", 0) == 0) return L"Abkürzen";
        if (bcp.rfind(L"it", 0) == 0) return L"Abbrevia";
        if (bcp.rfind(L"nl", 0) == 0) return L"Afkorten";
        if (bcp.rfind(L"ru", 0) == 0) return L"Сократить";
        if (bcp.rfind(L"uk", 0) == 0) return L"Скоротити";
        if (bcp.rfind(L"pl", 0) == 0) return L"Skróć";
        if (bcp.rfind(L"tr", 0) == 0) return L"Kısalt";
        if (bcp.rfind(L"hu", 0) == 0) return L"Rövidítés";
        if (bcp.rfind(L"sl", 0) == 0) return L"Skrajšaj";
        if (bcp.rfind(L"he", 0) == 0) return L"קצר";
        if (bcp.rfind(L"vi", 0) == 0) return L"Viết tắt";
        if (bcp.rfind(L"ja", 0) == 0) return L"略称";
        if (bcp.rfind(L"ko", 0) == 0) return L"약어";
        if (bcp == L"zh-CN") return L"缩写";
        if (bcp == L"zh-TW") return L"縮寫";
        return L"Abbreviate";
    }

    inline const wchar_t* GetBoldShortLabel()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR" || bcp == L"pt-PT") return L"Negrito";
        if (bcp.rfind(L"es", 0) == 0) return L"Negrita";
        if (bcp.rfind(L"fr", 0) == 0) return L"Gras";
        if (bcp.rfind(L"de", 0) == 0) return L"Fett";
        if (bcp.rfind(L"it", 0) == 0) return L"Grassetto";
        if (bcp.rfind(L"nl", 0) == 0) return L"Vet";
        if (bcp.rfind(L"ru", 0) == 0) return L"Жирный";
        if (bcp.rfind(L"uk", 0) == 0) return L"Жирний";
        if (bcp.rfind(L"pl", 0) == 0) return L"Pogrubienie";
        if (bcp.rfind(L"tr", 0) == 0) return L"Kalın";
        if (bcp.rfind(L"hu", 0) == 0) return L"Félkövér";
        if (bcp.rfind(L"sl", 0) == 0) return L"Krepko";
        if (bcp.rfind(L"he", 0) == 0) return L"מודגש";
        if (bcp.rfind(L"vi", 0) == 0) return L"In đậm";
        if (bcp.rfind(L"ja", 0) == 0) return L"太字";
        if (bcp.rfind(L"ko", 0) == 0) return L"굵게";
        if (bcp == L"zh-CN") return L"粗体";
        if (bcp == L"zh-TW") return L"粗體";
        return L"Bold";
    }

    inline CString GetDisplayedMetricsTitle(bool is_desktop)
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR" || bcp == L"pt-PT")
            return is_desktop ? L"Métricas Exibidas \"Área de Trabalho\"" : L"Métricas Exibidas \"Barra de Tarefas\"";
        if (bcp.rfind(L"es", 0) == 0)
            return is_desktop ? L"Métricas Mostradas \"Escritorio\"" : L"Métricas Mostradas \"Barra de Tareas\"";
        if (bcp.rfind(L"fr", 0) == 0)
            return is_desktop ? L"Métriques Affichées \"Bureau\"" : L"Métriques Affichées \"Barre des Tâches\"";
        if (bcp.rfind(L"de", 0) == 0)
            return is_desktop ? L"Angezeigte Metriken \"Desktop\"" : L"Angezeigte Metriken \"Taskleiste\"";
        if (bcp.rfind(L"it", 0) == 0)
            return is_desktop ? L"Metriche Visualizzate \"Desktop\"" : L"Metriche Visualizzate \"Barra Applicazioni\"";
        if (bcp.rfind(L"nl", 0) == 0)
            return is_desktop ? L"Weergegeven Metrieken \"Bureaublad\"" : L"Weergegeven Metrieken \"Taakbalk\"";
        if (bcp.rfind(L"ru", 0) == 0)
            return is_desktop ? L"Отображаемые Метрики \"Рабочий Стол\"" : L"Отображаемые Метрики \"Панель Задач\"";
        if (bcp.rfind(L"uk", 0) == 0)
            return is_desktop ? L"Відображувані Метрики \"Робочий Стіл\"" : L"Відображувані Метрики \"Панель Завдань\"";
        if (bcp.rfind(L"pl", 0) == 0)
            return is_desktop ? L"Wyświetlane Metryki \"Pulpit\"" : L"Wyświetlane Metryki \"Pasek Zadań\"";
        if (bcp.rfind(L"tr", 0) == 0)
            return is_desktop ? L"Gösterilen Metrikler \"Masaüstü\"" : L"Gösterilen Metrikler \"Görev Çubuğu\"";
        if (bcp.rfind(L"hu", 0) == 0)
            return is_desktop ? L"Megjelenített Metrikák \"Asztal\"" : L"Megjelenített Metrikák \"Tálca\"";
        if (bcp.rfind(L"sl", 0) == 0)
            return is_desktop ? L"Prikazane Meritve \"Namizje\"" : L"Prikazane Meritve \"Opravilna Vrstica\"";
        if (bcp.rfind(L"he", 0) == 0)
            return is_desktop ? L"מדדים מוצגים \"שולחן עבודה\"" : L"מדדים מוצגים \"שורת המשימות\"";
        if (bcp.rfind(L"vi", 0) == 0)
            return is_desktop ? L"Chỉ Số Hiển Thị \"Màn Hình Nền\"" : L"Chỉ Số Hiển Thị \"Thanh Tác Vụ\"";
        if (bcp.rfind(L"ja", 0) == 0)
            return is_desktop ? L"表示項目 \"デスクトップ\"" : L"表示項目 \"タスクバー\"";
        if (bcp.rfind(L"ko", 0) == 0)
            return is_desktop ? L"표시할 지표 \"바탕 화면\"" : L"표시할 지표 \"작업 표시줄\"";
        if (bcp == L"zh-CN")
            return is_desktop ? L"显示项目 \"桌面\"" : L"显示项目 \"任务栏\"";
        if (bcp == L"zh-TW")
            return is_desktop ? L"顯示項目 \"桌面\"" : L"顯示項目 \"工作列\"";
        return is_desktop ? L"Displayed Metrics \"Desktop\"" : L"Displayed Metrics \"Taskbar\"";
    }

    inline CString GetMetricTextsTitle(bool is_desktop)
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR" || bcp == L"pt-PT")
            return is_desktop ? L"Textos das Métricas \"Área de Trabalho\"" : L"Textos das Métricas \"Barra de Tarefas\"";
        if (bcp.rfind(L"es", 0) == 0)
            return is_desktop ? L"Textos de Métricas \"Escritorio\"" : L"Textos de Métricas \"Barra de Tareas\"";
        if (bcp.rfind(L"fr", 0) == 0)
            return is_desktop ? L"Textes des Métriques \"Bureau\"" : L"Textes des Métriques \"Barre des Tâches\"";
        if (bcp.rfind(L"de", 0) == 0)
            return is_desktop ? L"Messwerttexte \"Desktop\"" : L"Messwerttexte \"Taskleiste\"";
        if (bcp.rfind(L"it", 0) == 0)
            return is_desktop ? L"Testi delle Metriche \"Desktop\"" : L"Testi delle Metriche \"Barra Applicazioni\"";
        if (bcp.rfind(L"nl", 0) == 0)
            return is_desktop ? L"Metriekteksten \"Bureaublad\"" : L"Metriekteksten \"Taakbalk\"";
        if (bcp.rfind(L"ru", 0) == 0)
            return is_desktop ? L"Тексты Метрик \"Рабочий Стол\"" : L"Тексты Метрик \"Панель Задач\"";
        if (bcp.rfind(L"uk", 0) == 0)
            return is_desktop ? L"Тексти Метрик \"Робочий Стіл\"" : L"Тексти Метрик \"Панель Завдань\"";
        if (bcp.rfind(L"pl", 0) == 0)
            return is_desktop ? L"Teksty Metryk \"Pulpit\"" : L"Teksty Metryk \"Pasek Zadań\"";
        if (bcp.rfind(L"tr", 0) == 0)
            return is_desktop ? L"Metrik Metinleri \"Masaüstü\"" : L"Metrik Metinleri \"Görev Çubuğu\"";
        if (bcp.rfind(L"hu", 0) == 0)
            return is_desktop ? L"Metrikaszövegek \"Asztal\"" : L"Metrikaszövegek \"Tálca\"";
        if (bcp.rfind(L"sl", 0) == 0)
            return is_desktop ? L"Besedila Meritev \"Namizje\"" : L"Besedila Meritev \"Opravilna Vrstica\"";
        if (bcp.rfind(L"he", 0) == 0)
            return is_desktop ? L"טקסטי מדדים \"שולחן עבודה\"" : L"טקסטי מדדים \"שורת המשימות\"";
        if (bcp.rfind(L"vi", 0) == 0)
            return is_desktop ? L"Văn Bản Chỉ Số \"Màn Hình Nền\"" : L"Văn Bản Chỉ Số \"Thanh Tác Vụ\"";
        if (bcp.rfind(L"ja", 0) == 0)
            return is_desktop ? L"指標テキスト \"デスクトップ\"" : L"指標テキスト \"タスクバー\"";
        if (bcp.rfind(L"ko", 0) == 0)
            return is_desktop ? L"지표 텍스트 \"바탕 화면\"" : L"지표 텍스트 \"작업 표시줄\"";
        if (bcp == L"zh-CN")
            return is_desktop ? L"指标文本 \"桌面\"" : L"指标文本 \"任务栏\"";
        if (bcp == L"zh-TW")
            return is_desktop ? L"指標文字 \"桌面\"" : L"指標文字 \"工作列\"";
        return is_desktop ? L"Metric Texts \"Desktop\"" : L"Metric Texts \"Taskbar\"";
    }

    inline CString GetMetricColorsTitle(bool is_desktop)
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR")
            return is_desktop ? L"Configurações de Cor das Métricas \"Área de Trabalho\"" : L"Configurações de Cor das Métricas \"Barra de Tarefas\"";
        if (bcp == L"pt-PT")
            return is_desktop ? L"Definições de Cor das Métricas \"Área de Trabalho\"" : L"Definições de Cor das Métricas \"Barra de Tarefas\"";
        if (bcp.rfind(L"es", 0) == 0)
            return is_desktop ? L"Configuración de Color de Métricas \"Escritorio\"" : L"Configuración de Color de Métricas \"Barra de Tareas\"";
        if (bcp.rfind(L"fr", 0) == 0)
            return is_desktop ? L"Couleurs des Métriques \"Bureau\"" : L"Couleurs des Métriques \"Barre des Tâches\"";
        if (bcp.rfind(L"de", 0) == 0)
            return is_desktop ? L"Metrik-Farbeinstellungen \"Desktop\"" : L"Metrik-Farbeinstellungen \"Taskleiste\"";
        if (bcp.rfind(L"it", 0) == 0)
            return is_desktop ? L"Impostazioni Colore Metriche \"Desktop\"" : L"Impostazioni Colore Metriche \"Barra Applicazioni\"";
        if (bcp.rfind(L"nl", 0) == 0)
            return is_desktop ? L"Metriekkleurinstellingen \"Bureaublad\"" : L"Metriekkleurinstellingen \"Taakbalk\"";
        if (bcp.rfind(L"ru", 0) == 0)
            return is_desktop ? L"Настройки Цвета Метрик \"Рабочий Стол\"" : L"Настройки Цвета Метрик \"Панель Задач\"";
        if (bcp.rfind(L"uk", 0) == 0)
            return is_desktop ? L"Налаштування Кольору Метрик \"Робочий Стіл\"" : L"Налаштування Кольору Метрик \"Панель Завдань\"";
        if (bcp.rfind(L"pl", 0) == 0)
            return is_desktop ? L"Ustawienia Koloru Metryk \"Pulpit\"" : L"Ustawienia Koloru Metryk \"Pasek Zadań\"";
        if (bcp.rfind(L"tr", 0) == 0)
            return is_desktop ? L"Metrik Renk Ayarları \"Masaüstü\"" : L"Metrik Renk Ayarları \"Görev Çubuğu\"";
        if (bcp.rfind(L"hu", 0) == 0)
            return is_desktop ? L"Metrika Színbeállításai \"Asztal\"" : L"Metrika Színbeállításai \"Tálca\"";
        if (bcp.rfind(L"sl", 0) == 0)
            return is_desktop ? L"Nastavitve Barve Meritev \"Namizje\"" : L"Nastavitve Barve Meritev \"Opravilna Vrstica\"";
        if (bcp.rfind(L"he", 0) == 0)
            return is_desktop ? L"הגדרות צבע מדדים \"שולחן עבודה\"" : L"הגדרות צבע מדדים \"שורת המשימות\"";
        if (bcp.rfind(L"vi", 0) == 0)
            return is_desktop ? L"Cài Đặt Màu Chỉ Số \"Màn Hình Nền\"" : L"Cài Đặt Màu Chỉ Số \"Thanh Tác Vụ\"";
        if (bcp == L"zh-CN")
            return is_desktop ? L"指标颜色设置 \"桌面\"" : L"指标颜色设置 \"任务栏\"";
        if (bcp == L"zh-TW")
            return is_desktop ? L"指標色彩設定 \"桌面\"" : L"指標色彩設定 \"工作列\"";
        if (bcp.rfind(L"ja", 0) == 0)
            return is_desktop ? L"項目色の設定 \"デスクトップ\"" : L"項目色の設定 \"タスクバー\"";
        if (bcp.rfind(L"ko", 0) == 0)
            return is_desktop ? L"지표 색상 설정 \"바탕 화면\"" : L"지표 색상 설정 \"작업 표시줄\"";
        return is_desktop ? L"Metric Color Settings \"Desktop\"" : L"Metric Color Settings \"Taskbar\"";
    }

    inline CString GetMetricOptionsMenuLabel(bool is_desktop)
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR" || bcp == L"pt-PT")
            return is_desktop ? L"Opções de Métricas \"Área de Trabalho\"" : L"Opções de Métricas \"Barra de Tarefas\"";
        if (bcp.rfind(L"es", 0) == 0)
            return is_desktop ? L"Opciones de Métricas \"Escritorio\"" : L"Opciones de Métricas \"Barra de Tareas\"";
        if (bcp.rfind(L"fr", 0) == 0)
            return is_desktop ? L"Options de Métriques \"Bureau\"" : L"Options de Métriques \"Barre des Tâches\"";
        if (bcp.rfind(L"de", 0) == 0)
            return is_desktop ? L"Metrik-Optionen \"Desktop\"" : L"Metrik-Optionen \"Taskleiste\"";
        if (bcp.rfind(L"it", 0) == 0)
            return is_desktop ? L"Opzioni Metriche \"Desktop\"" : L"Opzioni Metriche \"Barra Applicazioni\"";
        if (bcp.rfind(L"nl", 0) == 0)
            return is_desktop ? L"Metriekopties \"Bureaublad\"" : L"Metriekopties \"Taakbalk\"";
        if (bcp.rfind(L"ru", 0) == 0)
            return is_desktop ? L"Параметры Метрик \"Рабочий Стол\"" : L"Параметры Метрик \"Панель Задач\"";
        if (bcp.rfind(L"uk", 0) == 0)
            return is_desktop ? L"Параметри Метрик \"Робочий Стіл\"" : L"Параметри Метрик \"Панель Завдань\"";
        if (bcp.rfind(L"pl", 0) == 0)
            return is_desktop ? L"Opcje Metryk \"Pulpit\"" : L"Opcje Metryk \"Pasek Zadań\"";
        if (bcp.rfind(L"tr", 0) == 0)
            return is_desktop ? L"Metrik Seçenekleri \"Masaüstü\"" : L"Metrik Seçenekleri \"Görev Çubuğu\"";
        if (bcp.rfind(L"hu", 0) == 0)
            return is_desktop ? L"Metrikabeállítások \"Asztal\"" : L"Metrikabeállítások \"Tálca\"";
        if (bcp.rfind(L"sl", 0) == 0)
            return is_desktop ? L"Možnosti Meritev \"Namizje\"" : L"Možnosti Meritev \"Opravilna Vrstica\"";
        if (bcp.rfind(L"he", 0) == 0)
            return is_desktop ? L"אפשרויות מדדים \"שולחן עבודה\"" : L"אפשרויות מדדים \"שורת המשימות\"";
        if (bcp.rfind(L"vi", 0) == 0)
            return is_desktop ? L"Tùy Chọn Chỉ Số \"Màn Hình Nền\"" : L"Tùy Chọn Chỉ Số \"Thanh Tác Vụ\"";
        if (bcp == L"zh-CN")
            return is_desktop ? L"指标选项 \"桌面\"" : L"指标选项 \"任务栏\"";
        if (bcp == L"zh-TW")
            return is_desktop ? L"指標選項 \"桌面\"" : L"指標選項 \"工作列\"";
        if (bcp.rfind(L"ja", 0) == 0)
            return is_desktop ? L"項目オプション \"デスクトップ\"" : L"項目オプション \"タスクバー\"";
        if (bcp.rfind(L"ko", 0) == 0)
            return is_desktop ? L"지표 옵션 \"바탕 화면\"" : L"지표 옵션 \"작업 표시줄\"";
        return is_desktop ? L"Metric Options \"Desktop\"" : L"Metric Options \"Taskbar\"";
    }

    inline CString StripQuotedScope(const CString& s)
    {
        int q = s.Find(L'"');
        if (q > 0)
        {
            CString out = s.Left(q);
            out.TrimRight();
            return out;
        }
        return s;
    }

    inline std::wstring GetScopeName(bool is_desktop)
    {
        CString lbl = GetMetricOptionsMenuLabel(is_desktop);
        int q1 = lbl.Find(L'"');
        if (q1 >= 0)
        {
            int q2 = lbl.Find(L'"', q1 + 1);
            if (q2 > q1)
                return std::wstring(lbl.Mid(q1 + 1, q2 - q1 - 1).GetString());
        }
        return is_desktop ? L"Desktop" : L"Taskbar";
    }

    inline const wchar_t* GetWindowColorMenuLabel()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR") return L"Configurações de Cor das Métricas...";
        if (bcp == L"pt-PT") return L"Definições de Cor das Métricas...";
        if (bcp.rfind(L"es", 0) == 0) return L"Configuración de Color de Métricas...";
        if (bcp.rfind(L"fr", 0) == 0) return L"Couleurs des Métriques...";
        if (bcp.rfind(L"de", 0) == 0) return L"Metrik-Farbeinstellungen...";
        if (bcp.rfind(L"it", 0) == 0) return L"Impostazioni Colore Metriche...";
        if (bcp.rfind(L"nl", 0) == 0) return L"Metriekkleurinstellingen...";
        if (bcp.rfind(L"ru", 0) == 0) return L"Настройки Цвета Метрик...";
        if (bcp.rfind(L"uk", 0) == 0) return L"Налаштування Кольору Метрик...";
        if (bcp.rfind(L"pl", 0) == 0) return L"Ustawienia Koloru Metryk...";
        if (bcp.rfind(L"tr", 0) == 0) return L"Metrik Renk Ayarları...";
        if (bcp.rfind(L"hu", 0) == 0) return L"Metrika Színbeállításai...";
        if (bcp.rfind(L"sl", 0) == 0) return L"Nastavitve Barve Meritev...";
        if (bcp.rfind(L"he", 0) == 0) return L"הגדרות צבע מדדים...";
        if (bcp.rfind(L"vi", 0) == 0) return L"Cài Đặt Màu Chỉ Số...";
        if (bcp == L"zh-CN") return L"指标颜色设置...";
        if (bcp == L"zh-TW") return L"指標色彩設定...";
        if (bcp.rfind(L"ja", 0) == 0) return L"項目色の設定...";
        if (bcp.rfind(L"ko", 0) == 0) return L"지표 색상 설정...";
        return L"Metric Color Settings...";
    }

    inline const wchar_t* GetOpenAppFolderMenuLabel()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR" || bcp == L"pt-PT") return L"Abrir Pasta do MetricsMonitor";
        if (bcp.rfind(L"es", 0) == 0) return L"Abrir Carpeta de MetricsMonitor";
        if (bcp.rfind(L"fr", 0) == 0) return L"Ouvrir le Dossier MetricsMonitor";
        if (bcp.rfind(L"de", 0) == 0) return L"MetricsMonitor-Ordner Öffnen";
        if (bcp.rfind(L"it", 0) == 0) return L"Apri Cartella MetricsMonitor";
        if (bcp.rfind(L"nl", 0) == 0) return L"MetricsMonitor-Map Openen";
        if (bcp.rfind(L"ru", 0) == 0) return L"Открыть Папку MetricsMonitor";
        if (bcp.rfind(L"uk", 0) == 0) return L"Відкрити Папку MetricsMonitor";
        if (bcp.rfind(L"pl", 0) == 0) return L"Otwórz Folder MetricsMonitor";
        if (bcp.rfind(L"tr", 0) == 0) return L"MetricsMonitor Klasörünü Aç";
        if (bcp.rfind(L"hu", 0) == 0) return L"MetricsMonitor Mappa Megnyitása";
        if (bcp.rfind(L"sl", 0) == 0) return L"Odpri Mapo MetricsMonitor";
        if (bcp.rfind(L"he", 0) == 0) return L"פתח תיקיית MetricsMonitor";
        if (bcp.rfind(L"vi", 0) == 0) return L"Mở Thư Mục MetricsMonitor";
        if (bcp == L"zh-CN") return L"打开 MetricsMonitor 文件夹";
        if (bcp == L"zh-TW") return L"開啟 MetricsMonitor 資料夾";
        if (bcp.rfind(L"ja", 0) == 0) return L"MetricsMonitor フォルダを開く";
        if (bcp.rfind(L"ko", 0) == 0) return L"MetricsMonitor 폴더 열기";
        return L"Open MetricsMonitor Folder";
    }

    struct BackupTexts
    {
        const wchar_t* btn_label;
        const wchar_t* dlg_title;
        const wchar_t* grp_schedule;
        const wchar_t* chk_auto;
        const wchar_t* lbl_interval_days;
        const wchar_t* lbl_time;
        const wchar_t* lbl_max_count;
        const wchar_t* grp_scope;
        const wchar_t* chk_main;
        const wchar_t* chk_taskbar;
        const wchar_t* chk_general;
        const wchar_t* chk_history;
        const wchar_t* col_date;
        const wchar_t* col_scope;
        const wchar_t* col_size;
        const wchar_t* btn_create_now;
        const wchar_t* btn_restore;
        const wchar_t* btn_open_folder;
        const wchar_t* btn_delete;
        const wchar_t* btn_close;
        const wchar_t* msg_created;
        const wchar_t* msg_restore_confirm;
        const wchar_t* msg_restored;
        const wchar_t* msg_error;
        const wchar_t* msg_select_item;
        const wchar_t* msg_no_scope;
        const wchar_t* lbl_last_backup;
        const wchar_t* lbl_never;
        const wchar_t* lbl_sort;
        const wchar_t* sort_newest;
        const wchar_t* sort_oldest;
        const wchar_t* scope_general_short;
    };

    inline BackupTexts GetBackupTexts()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR") return {
            L"Backup...", L"Configurações de Backup", L"Agendamento Automático",
            L"Ativar backup automático", L"Frequência (dias):", L"Horário (HH:MM):", L"Máximo de backups:",
            L"Escopo do Backup (janelas e dados)", L"Widget Área de Trabalho", L"Métricas Barra de Tarefas",
            L"Configurações Gerais e Idioma", L"Histórico de Tráfego",
            L"Data / Hora", L"Escopo", L"Tamanho",
            L"Criar Backup Agora", L"Restaurar Selecionado", L"Abrir Pasta", L"Excluir", L"Fechar",
            L"Backup criado com sucesso: backup.env",
            L"Restaurar o backup selecionado para os escopos marcados?",
            L"Backup restaurado com sucesso.",
            L"Falha ao processar backup.",
            L"Selecione um backup na lista.",
            L"Marque pelo menos uma opção de escopo.",
            L"Último backup:", L"Nenhum",
            L"Ordenar:", L"Mais recentes primeiro", L"Mais antigos primeiro", L"Geral"
        };
        if (bcp == L"pt-PT") return {
            L"Cópia de segurança...", L"Definições de Cópia de Segurança", L"Agendamento Automático",
            L"Ativar cópia de segurança automática", L"Frequência (dias):", L"Hora (HH:MM):", L"Máximo de cópias:",
            L"Âmbito da Cópia (janelas e dados)", L"Widget Ambiente de Trabalho", L"Métricas Barra de Tarefas",
            L"Definições Gerais e Idioma", L"Histórico de Tráfego",
            L"Data / Hora", L"Âmbito", L"Tamanho",
            L"Criar Cópia Agora", L"Restaurar Selecionada", L"Abrir Pasta", L"Eliminar", L"Fechar",
            L"Cópia de segurança criada: backup.env",
            L"Restaurar a cópia selecionada para os âmbitos marcados?",
            L"Cópia de segurança restaurada com sucesso.",
            L"Falha ao processar cópia de segurança.",
            L"Selecione uma cópia na lista.",
            L"Marque pelo menos um âmbito.",
            L"Última cópia:", L"Nenhuma",
            L"Ordenar:", L"Mais recentes primeiro", L"Mais antigas primeiro", L"Geral"
        };
        if (bcp.rfind(L"es", 0) == 0) return {
            L"Copia de seguridad...", L"Configuración de Copias de Seguridad", L"Programación Automática",
            L"Activar copia automática", L"Frecuencia (días):", L"Hora (HH:MM):", L"Máximo de copias:",
            L"Alcance de la copia (ventanas y datos)", L"Ventana Principal", L"Barra de Tareas",
            L"Configuración General e Idioma", L"Historial de Tráfico",
            L"Fecha / Hora", L"Alcance", L"Tamaño",
            L"Crear Copia Ahora", L"Restaurar Seleccionada", L"Abrir Carpeta", L"Eliminar", L"Cerrar",
            L"Copia creada correctamente: backup.env",
            L"¿Restaurar la copia seleccionada para los elementos marcados?",
            L"Copia restaurada correctamente.",
            L"Error al procesar la copia.",
            L"Seleccione una copia de la lista.",
            L"Marque al menos un elemento de alcance.",
            L"Última copia:", L"Ninguna",
            L"Ordenar:", L"Más recientes primero", L"Más antiguas primero", L"General"
        };
        if (bcp.rfind(L"fr", 0) == 0) return {
            L"Sauvegarde...", L"Paramètres de Sauvegarde", L"Planification Automatique",
            L"Activer la sauvegarde automatique", L"Fréquence (jours) :", L"Heure (HH:MM) :", L"Nombre max. :",
            L"Contenu à sauvegarder", L"Fenêtre Principale", L"Barre des Tâches",
            L"Paramètres Généraux et Langue", L"Historique du Trafic",
            L"Date / Heure", L"Contenu", L"Taille",
            L"Sauvegarder Maintenant", L"Restaurer", L"Ouvrir le Dossier", L"Supprimer", L"Fermer",
            L"Sauvegarde créée : backup.env",
            L"Restaurer la sauvegarde sélectionnée pour les éléments cochés ?",
            L"Sauvegarde restaurée avec succès.",
            L"Échec de l'opération de sauvegarde.",
            L"Sélectionnez une sauvegarde dans la liste.",
            L"Cochez au moins un élément.",
            L"Dernière sauvegarde :", L"Aucune",
            L"Trier :", L"Plus récentes d'abord", L"Plus anciennes d'abord", L"Général"
        };
        if (bcp.rfind(L"de", 0) == 0) return {
            L"Sicherung...", L"Sicherungseinstellungen", L"Automatische Planung",
            L"Automatische Sicherung aktivieren", L"Intervall (Tage):", L"Uhrzeit (HH:MM):", L"Max. Sicherungen:",
            L"Umfang (Fenster und Daten)", L"Hauptfenster", L"Taskleiste",
            L"Allgemeine Einstellungen & Sprache", L"Datenverkehrsverlauf",
            L"Datum / Uhrzeit", L"Umfang", L"Größe",
            L"Jetzt sichern", L"Auswahl wiederherstellen", L"Ordner öffnen", L"Löschen", L"Schließen",
            L"Sicherung erstellt: backup.env",
            L"Ausgewählte Sicherung für die markierten Bereiche wiederherstellen?",
            L"Sicherung erfolgreich wiederhergestellt.",
            L"Sicherungsfehler.",
            L"Bitte eine Sicherung auswählen.",
            L"Mindestens einen Bereich auswählen.",
            L"Letzte Sicherung:", L"Keine",
            L"Sortieren:", L"Neueste zuerst", L"Älteste zuerst", L"Allgemein"
        };
        if (bcp.rfind(L"it", 0) == 0) return {
            L"Backup...", L"Impostazioni Backup", L"Pianificazione Automatica",
            L"Attiva backup automatico", L"Frequenza (giorni):", L"Orario (HH:MM):", L"Max backup:",
            L"Ambito (finestre e dati)", L"Finestra Principale", L"Barra delle Applicazioni",
            L"Impostazioni Generali e Lingua", L"Cronologia Traffico",
            L"Data / Ora", L"Ambito", L"Dimensione",
            L"Crea Backup Ora", L"Ripristina Selezionato", L"Apri Cartella", L"Elimina", L"Chiudi",
            L"Backup creato: backup.env",
            L"Ripristinare il backup selezionato per le voci scelte?",
            L"Backup ripristinato correttamente.",
            L"Errore durante l'operazione di backup.",
            L"Selezionare un backup dalla lista.",
            L"Selezionare almeno un ambito.",
            L"Ultimo backup:", L"Nessuno",
            L"Ordina:", L"Più recenti prima", L"Più vecchi prima", L"Generale"
        };
        if (bcp.rfind(L"nl", 0) == 0) return {
            L"Back-up...", L"Back-upinstellingen", L"Automatisch Schema",
            L"Automatische back-up inschakelen", L"Interval (dagen):", L"Tijd (UU:MM):", L"Max. back-ups:",
            L"Bereik (vensters en gegevens)", L"Hoofdvenster", L"Taakbalk",
            L"Algemene Instellingen & Taal", L"Verkeersgeschiedenis",
            L"Datum / Tijd", L"Bereik", L"Grootte",
            L"Nu Back-uppen", L"Selectie Herstellen", L"Map Openen", L"Verwijderen", L"Sluiten",
            L"Back-up gemaakt: backup.env",
            L"Geselecteerde back-up herstellen voor aangevinkte onderdelen?",
            L"Back-up hersteld.",
            L"Back-upbewerking mislukt.",
            L"Selecteer eerst een back-up.",
            L"Vink minimaal één onderdeel aan.",
            L"Laatste back-up:", L"Geen",
            L"Sorteren:", L"Nieuwste eerst", L"Oudste eerst", L"Algemeen"
        };
        if (bcp.rfind(L"ru", 0) == 0) return {
            L"Резервная копия...", L"Настройки Резервного Копирования", L"Автоматическое Расписание",
            L"Включить автокопирование", L"Интервал (дней):", L"Время (ЧЧ:ММ):", L"Макс. копий:",
            L"Состав копии (окна и данные)", L"Главное окно", L"Панель задач",
            L"Общие настройки и язык", L"История трафика",
            L"Дата / Время", L"Состав", L"Размер",
            L"Создать сейчас", L"Восстановить", L"Открыть папку", L"Удалить", L"Закрыть",
            L"Копия создана: backup.env",
            L"Восстановить выбранную копию для отмеченных разделов?",
            L"Копия успешно восстановлена.",
            L"Ошибка операции резервного копирования.",
            L"Выберите копию из списка.",
            L"Отметьте хотя бы один раздел.",
            L"Последняя копия:", L"Нет",
            L"Сортировка:", L"Сначала новые", L"Сначала старые", L"Общие"
        };
        if (bcp.rfind(L"uk", 0) == 0) return {
            L"Резервна копія...", L"Налаштування Резервного Копіювання", L"Автоматичний Розклад",
            L"Увімкнути автокопіювання", L"Інтервал (днів):", L"Час (ГГ:ХХ):", L"Макс. копій:",
            L"Склад копії (вікна та дані)", L"Головне вікно", L"Панель завдань",
            L"Загальні налаштування і мова", L"Історія трафіку",
            L"Дата / Час", L"Склад", L"Розмір",
            L"Створити зараз", L"Відновити", L"Відкрити теку", L"Видалити", L"Закрити",
            L"Копію створено: backup.env",
            L"Відновити вибрану копію для позначених розділів?",
            L"Копію успішно відновлено.",
            L"Помилка резервного копіювання.",
            L"Виберіть копію зі списку.",
            L"Позначте хоча б один розділ.",
            L"Остання копія:", L"Немає",
            L"Сортування:", L"Спочатку нові", L"Спочатку старі", L"Загальні"
        };
        if (bcp.rfind(L"pl", 0) == 0) return {
            L"Kopia zapasowa...", L"Ustawienia Kopii Zapasowej", L"Harmonogram Automatyczny",
            L"Włącz automatyczną kopię", L"Częstotliwość (dni):", L"Godzina (GG:MM):", L"Maks. kopii:",
            L"Zakres (okna i dane)", L"Okno Główne", L"Pasek Zadań",
            L"Ustawienia Ogólne i Język", L"Historia Ruchu",
            L"Data / Godzina", L"Zakres", L"Rozmiar",
            L"Utwórz Teraz", L"Przywróć Wybraną", L"Otwórz Folder", L"Usuń", L"Zamknij",
            L"Kopia utworzona: backup.env",
            L"Przywrócić wybraną kopię dla zaznaczonych sekcji?",
            L"Kopia przywrócona.",
            L"Błąd operacji kopii zapasowej.",
            L"Wybierz kopię z listy.",
            L"Zaznacz co najmniej jedną sekcję.",
            L"Ostatnia kopia:", L"Brak",
            L"Sortuj:", L"Najnowsze najpierw", L"Najstarsze najpierw", L"Ogólne"
        };
        if (bcp.rfind(L"tr", 0) == 0) return {
            L"Yedekleme...", L"Yedekleme Ayarları", L"Otomatik Zamanlama",
            L"Otomatik yedeklemeyi etkinleştir", L"Sıklık (gün):", L"Saat (SS:DD):", L"Maks. yedek:",
            L"Yedekleme Kapsamı", L"Ana Pencere", L"Görev Çubuğu",
            L"Genel Ayarlar ve Dil", L"Trafik Geçmişi",
            L"Tarih / Saat", L"Kapsam", L"Boyut",
            L"Şimdi Yedekle", L"Seçileni Geri Yükle", L"Klasörü Aç", L"Sil", L"Kapat",
            L"Yedek oluşturuldu: backup.env",
            L"Seçili yedek işaretlenen bölümler için geri yüklensin mi?",
            L"Yedek başarıyla geri yüklendi.",
            L"Yedekleme işlemi başarısız oldu.",
            L"Listeden bir yedek seçin.",
            L"En az bir kapsam seçin.",
            L"Son yedek:", L"Yok",
            L"Sırala:", L"Önce en yeniler", L"Önce en eskiler", L"Genel"
        };
        if (bcp.rfind(L"hu", 0) == 0) return {
            L"Biztonsági mentés...", L"Biztonsági Mentés Beállításai", L"Automatikus Ütemezés",
            L"Automatikus mentés engedélyezése", L"Gyakoriság (nap):", L"Idő (ÓÓ:PP):", L"Max. mentés:",
            L"Hatókör (ablakok és adatok)", L"Főablak", L"Tálca",
            L"Általános Beállítások és Nyelv", L"Forgalmi Előzmények",
            L"Dátum / Idő", L"Hatókör", L"Méret",
            L"Mentés Most", L"Kijelölt Visszaállítása", L"Mappa Megnyitása", L"Törlés", L"Bezárás",
            L"Mentés elkészült: backup.env",
            L"Visszaállítja a kijelölt mentést a bejelölt részekhez?",
            L"Sikeresen visszaállítva.",
            L"Biztonsági mentési hiba.",
            L"Válasszon mentést a listából.",
            L"Jelöljön ki legalább egy hatókört.",
            L"Utolsó mentés:", L"Nincs",
            L"Rendezés:", L"Legújabb előre", L"Legrégebbi előre", L"Általános"
        };
        if (bcp.rfind(L"sl", 0) == 0) return {
            L"Varnostna kopija...", L"Nastavitve Varnostne Kopije", L"Samodejni Urnik",
            L"Omogoči samodejno kopijo", L"Pogostost (dni):", L"Čas (UU:MM):", L"Največ kopij:",
            L"Obseg (okna in podatki)", L"Glavno okno", L"Opravilna vrstica",
            L"Splošne nastavitve in jezik", L"Zgodovina prometa",
            L"Datum / Čas", L"Obseg", L"Velikost",
            L"Ustvari zdaj", L"Obnovi izbrano", L"Odpri mapo", L"Izbriši", L"Zapri",
            L"Kopija ustvarjena: backup.env",
            L"Obnovim izbrano kopijo za označene dele?",
            L"Kopija uspešno obnovljena.",
            L"Napaka pri varnostni kopiji.",
            L"Izberite kopijo s seznama.",
            L"Označite vsaj en del.",
            L"Zadnja kopija:", L"Nobena",
            L"Razvrsti:", L"Najnovejše najprej", L"Najstarejše najprej", L"Splošno"
        };
        if (bcp.rfind(L"he", 0) == 0) return {
            L"גיבוי...", L"הגדרות גיבוי", L"תזמון אוטומטי",
            L"הפעל גיבוי אוטומטי", L"תדירות (ימים):", L"שעה (HH:MM):", L"מספר מרבי:",
            L"תכולת גיבוי", L"חלון ראשי", L"שורת משימות",
            L"הגדרות כלליות ושפה", L"היסטוריית תעבורה",
            L"תאריך / שעה", L"תכולה", L"גודל",
            L"גבה עכשיו", L"שחזר נבחר", L"פתח תיקייה", L"מחק", L"סגור",
            L"הגיבוי נוצר: backup.env",
            L"לשחזר את הגיבוי הנבחר עבור התחומים המסומנים?",
            L"הגיבוי שוחזר בהצלחה.",
            L"פעולת הגיבוי נכשלה.",
            L"בחר גיבוי מהרשימה.",
            L"סמן לפחות תחום אחד.",
            L"גיבוי אחרון:", L"אין",
            L"מיון:", L"החדשים קודם", L"הישנים קודם", L"כללי"
        };
        if (bcp.rfind(L"vi", 0) == 0) return {
            L"Sao lưu...", L"Cài Đặt Sao Lưu", L"Lịch Tự Động",
            L"Bật sao lưu tự động", L"Chu kỳ (ngày):", L"Giờ (HH:MM):", L"Số bản tối đa:",
            L"Phạm vi sao lưu", L"Cửa Sổ Chính", L"Thanh Tác Vụ",
            L"Cài Đặt Chung & Ngôn Ngữ", L"Lịch Sử Lưu Lượng",
            L"Ngày / Giờ", L"Phạm vi", L"Kích thước",
            L"Sao Lưu Ngay", L"Khôi Phục", L"Mở Thư Mục", L"Xóa", L"Đóng",
            L"Đã tạo bản sao lưu: backup.env",
            L"Khôi phục bản sao lưu đã chọn cho các mục đã đánh dấu?",
            L"Khôi phục thành công.",
            L"Thao tác sao lưu thất bại.",
            L"Vui lòng chọn một bản sao lưu.",
            L"Chọn ít nhất một phạm vi.",
            L"Lần sao lưu cuối:", L"Chưa có",
            L"Sắp xếp:", L"Mới nhất trước", L"Cũ nhất trước", L"Chung"
        };
        if (bcp == L"zh-CN") return {
            L"备份...", L"备份设置", L"自动计划",
            L"启用自动备份", L"频率(天):", L"时间(HH:MM):", L"最大保留数量:",
            L"备份范围(窗口与数据)", L"主窗口", L"任务栏",
            L"常规设置与语言", L"历史流量",
            L"日期 / 时间", L"范围", L"大小",
            L"立即备份", L"恢复选中项", L"打开文件夹", L"删除", L"关闭",
            L"已创建备份: backup.env",
            L"是否恢复所选备份的勾选范围？",
            L"备份已成功恢复。",
            L"备份操作失败。",
            L"请在列表中选择一个备份。",
            L"请至少选择一个备份范围。",
            L"上次备份:", L"无",
            L"排序:", L"最新优先", L"最旧优先", L"常规"
        };
        if (bcp == L"zh-TW") return {
            L"備份...", L"備份設定", L"自動排程",
            L"啟用自動備份", L"頻率(天):", L"時間(HH:MM):", L"最大保留數量:",
            L"備份範圍(視窗與資料)", L"主視窗", L"工作列",
            L"一般設定與語言", L"歷史流量",
            L"日期 / 時間", L"範圍", L"大小",
            L"立即備份", L"還原選取項目", L"開啟資料夾", L"刪除", L"關閉",
            L"已建立備份: backup.env",
            L"是否還原所選備份的勾選範圍？",
            L"備份已成功還原。",
            L"備份操作失敗。",
            L"請在清單中選擇一個備份。",
            L"請至少選擇一個備份範圍。",
            L"上次備份:", L"無",
            L"排序:", L"最新優先", L"最舊優先", L"一般"
        };
        if (bcp.rfind(L"ja", 0) == 0) return {
            L"バックアップ...", L"バックアップ設定", L"自動スケジュール",
            L"自動バックアップを有効にする", L"間隔(日):", L"時刻(HH:MM):", L"最大保持数:",
            L"バックアップ対象", L"メインウィンドウ", L"タスクバー",
            L"全般設定と言語", L"通信量履歴",
            L"日時", L"対象", L"サイズ",
            L"今すぐバックアップ", L"選択項目を復元", L"フォルダを開く", L"削除", L"閉じる",
            L"バックアップを作成しました: backup.env",
            L"選択したバックアップをチェック項目に復元しますか？",
            L"バックアップを復元しました。",
            L"バックアップ処理に失敗しました。",
            L"一覧からバックアップを選択してください。",
            L"少なくとも1つの対象を選択してください。",
            L"最終バックアップ:", L"なし",
            L"並び替え:", L"新しい順", L"古い順", L"全般"
        };
        if (bcp.rfind(L"ko", 0) == 0) return {
            L"백업...", L"백업 설정", L"자동 일정",
            L"자동 백업 사용", L"주기(일):", L"시간(HH:MM):", L"최대 보관 수:",
            L"백업 범위(창 및 데이터)", L"메인 창", L"작업 표시줄",
            L"일반 설정 및 언어", L"트래픽 기록",
            L"날짜 / 시간", L"범위", L"크기",
            L"지금 백업", L"선택 항목 복원", L"폴더 열기", L"삭제", L"닫기",
            L"백업 생성됨: backup.env",
            L"선택한 백업을 체크된 범위로 복원하시겠습니까?",
            L"백업이 복원되었습니다.",
            L"백업 작업에 실패했습니다.",
            L"목록에서 백업을 선택하세요.",
            L"최소 하나의 범위를 선택하세요.",
            L"마지막 백업:", L"없음",
            L"정렬:", L"최신순", L"오래된순", L"일반"
        };
        return {
            L"Backup...", L"Backup Settings", L"Automatic Schedule",
            L"Enable automatic backup", L"Frequency (days):", L"Time (HH:MM):", L"Max backups:",
            L"Backup Scope (windows & data)", L"Desktop Widget", L"Taskbar Metrics",
            L"General Settings & Language", L"Traffic History",
            L"Date / Time", L"Scope", L"Size",
            L"Create Backup Now", L"Restore Selected", L"Open Folder", L"Delete", L"Close",
            L"Backup created: backup.env",
            L"Restore the selected backup for the checked scopes?",
            L"Backup restored successfully.",
            L"Backup operation failed.",
            L"Select a backup from the list.",
            L"Check at least one scope option.",
            L"Last backup:", L"Never",
            L"Sort:", L"Newest first", L"Oldest first", L"General"
        };
    }

    inline const wchar_t* GetTaskbarMetricsToggleText(bool shown)
    {
        std::wstring bcp = theApp.m_str_table.GetLanguageInfo().bcp_47;
        if (bcp == L"pt-BR" || bcp == L"pt-PT" || bcp.rfind(L"pt", 0) == 0)
            return shown ? L"Ocultar Métricas da Barra de Tarefas" : L"Mostrar Métricas na Barra de Tarefas";
        if (bcp.rfind(L"zh-TW", 0) == 0 || bcp.rfind(L"zh-HK", 0) == 0 || bcp.rfind(L"zh-Hant", 0) == 0)
            return shown ? L"隱藏工作列指標" : L"顯示工作列指標";
        if (bcp.rfind(L"zh", 0) == 0)
            return shown ? L"隐藏任务栏指标" : L"显示任务栏指标";
        if (bcp.rfind(L"es", 0) == 0)
            return shown ? L"Ocultar Métricas de la Barra de Tareas" : L"Mostrar Métricas en la Barra de Tareas";
        if (bcp.rfind(L"fr", 0) == 0)
            return shown ? L"Masquer les Métriques de la Barre des Tâches" : L"Afficher les Métriques dans la Barre des Tâches";
        if (bcp.rfind(L"de", 0) == 0)
            return shown ? L"Taskleisten-Metriken ausblenden" : L"Metriken in der Taskleiste anzeigen";
        if (bcp.rfind(L"it", 0) == 0)
            return shown ? L"Nascondi Metriche dalla Barra" : L"Mostra Metriche nella Barra";
        if (bcp.rfind(L"nl", 0) == 0)
            return shown ? L"Taakbalkstatistieken verbergen" : L"Statistieken op taakbalk tonen";
        if (bcp.rfind(L"ru", 0) == 0)
            return shown ? L"Скрыть метрики на панели задач" : L"Показать метрики на панели задач";
        if (bcp.rfind(L"uk", 0) == 0)
            return shown ? L"Приховати метрики на панелі завдань" : L"Показати метрики на панелі завдань";
        if (bcp.rfind(L"pl", 0) == 0)
            return shown ? L"Ukryj metryki z paska zadań" : L"Pokaż metryki na pasku zadań";
        if (bcp.rfind(L"tr", 0) == 0)
            return shown ? L"Görev Çubuğu Ölçümlerini Gizle" : L"Ölçümleri Görev Çubuğunda Göster";
        if (bcp.rfind(L"hu", 0) == 0)
            return shown ? L"Tálcamutatók elrejtése" : L"Mutatók megjelenítése a tálcán";
        if (bcp.rfind(L"sl", 0) == 0)
            return shown ? L"Skrij meritve v opravilni vrstici" : L"Prikaži meritve v opravilni vrstici";
        if (bcp.rfind(L"he", 0) == 0)
            return shown ? L"הסתר מדדים משורת המשימות" : L"הצג מדדים בשורת המשימות";
        if (bcp.rfind(L"vi", 0) == 0)
            return shown ? L"Ẩn chỉ số trên thanh tác vụ" : L"Hiện chỉ số trên thanh tác vụ";
        if (bcp.rfind(L"ja", 0) == 0)
            return shown ? L"タスクバーの指標を非表示" : L"タスクバーに指標を表示";
        if (bcp.rfind(L"ko", 0) == 0)
            return shown ? L"작업 표시줄 지표 숨기기" : L"작업 표시줄에 지표 표시";
        return shown ? L"Hide Taskbar Metrics" : L"Show Metrics on Taskbar";
    }

    inline const wchar_t* GetDesktopWidgetsToggleText(bool shown)
    {
        std::wstring bcp = theApp.m_str_table.GetLanguageInfo().bcp_47;
        if (bcp == L"pt-PT")
            return shown ? L"Ocultar Widget do Ambiente de Trabalho" : L"Mostrar Widget no Ambiente de Trabalho";
        if (bcp == L"pt-BR" || bcp.rfind(L"pt", 0) == 0)
            return shown ? L"Ocultar Widget da Área de Trabalho" : L"Mostrar Widget na Área de Trabalho";
        if (bcp.rfind(L"zh-TW", 0) == 0 || bcp.rfind(L"zh-HK", 0) == 0 || bcp.rfind(L"zh-Hant", 0) == 0)
            return shown ? L"隱藏桌面小工具" : L"顯示桌面小工具";
        if (bcp.rfind(L"zh", 0) == 0)
            return shown ? L"隐藏桌面小组件" : L"显示桌面小组件";
        if (bcp.rfind(L"es", 0) == 0)
            return shown ? L"Ocultar Widget del Escritorio" : L"Mostrar Widget en el Escritorio";
        if (bcp.rfind(L"fr", 0) == 0)
            return shown ? L"Masquer le Widget du Bureau" : L"Afficher le Widget sur le Bureau";
        if (bcp.rfind(L"de", 0) == 0)
            return shown ? L"Desktop-Widget ausblenden" : L"Desktop-Widget anzeigen";
        if (bcp.rfind(L"it", 0) == 0)
            return shown ? L"Nascondi Widget dal Desktop" : L"Mostra Widget sul Desktop";
        if (bcp.rfind(L"nl", 0) == 0)
            return shown ? L"Bureaubladwidget verbergen" : L"Bureaubladwidget tonen";
        if (bcp.rfind(L"ru", 0) == 0)
            return shown ? L"Скрыть виджет с рабочего стола" : L"Показать виджет на рабочем столе";
        if (bcp.rfind(L"uk", 0) == 0)
            return shown ? L"Приховати віджет з робочого столу" : L"Показати віджет на робочому столі";
        if (bcp.rfind(L"pl", 0) == 0)
            return shown ? L"Ukryj widżet z pulpitu" : L"Pokaż widżet na pulpicie";
        if (bcp.rfind(L"tr", 0) == 0)
            return shown ? L"Masaüstü Widget'ını Gizle" : L"Masaüstü Widget'ını Göster";
        if (bcp.rfind(L"hu", 0) == 0)
            return shown ? L"Asztali Widget elrejtése" : L"Asztali Widget megjelenítése";
        if (bcp.rfind(L"sl", 0) == 0)
            return shown ? L"Skrij gradnik z namizja" : L"Prikaži gradnik na namizju";
        if (bcp.rfind(L"he", 0) == 0)
            return shown ? L"הסתר ווידג'ט משולחן העבודה" : L"הצג ווידג'ט בשולחן העבודה";
        if (bcp.rfind(L"vi", 0) == 0)
            return shown ? L"Ẩn tiện ích khỏi màn hình nền" : L"Hiện tiện ích trên màn hình nền";
        if (bcp.rfind(L"ja", 0) == 0)
            return shown ? L"デスクトップウィジェットを非表示" : L"デスクトップウィジェットを表示";
        if (bcp.rfind(L"ko", 0) == 0)
            return shown ? L"바탕 화면 위젯 숨기기" : L"바탕 화면 위젯 표시";
        return shown ? L"Hide Desktop Widget" : L"Show Desktop Widget";
    }

    inline const wchar_t* GetOtherOptionsTitle()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR" || bcp == L"pt-PT" || bcp.rfind(L"pt", 0) == 0) return L"Outras Opções";
        if (bcp.rfind(L"es", 0) == 0) return L"Otras Opciones";
        if (bcp.rfind(L"fr", 0) == 0) return L"Autres Options";
        if (bcp.rfind(L"de", 0) == 0) return L"Weitere Optionen";
        if (bcp.rfind(L"it", 0) == 0) return L"Altre Opzioni";
        if (bcp.rfind(L"nl", 0) == 0) return L"Overige Opties";
        if (bcp.rfind(L"pl", 0) == 0) return L"Inne Opcje";
        if (bcp.rfind(L"ru", 0) == 0) return L"Другие Параметры";
        if (bcp.rfind(L"uk", 0) == 0) return L"Інші Параметри";
        if (bcp.rfind(L"tr", 0) == 0) return L"Diğer Seçenekler";
        if (bcp.rfind(L"hu", 0) == 0) return L"Egyéb Beállítások";
        if (bcp.rfind(L"sl", 0) == 0) return L"Druge Možnosti";
        if (bcp.rfind(L"vi", 0) == 0) return L"Tùy Chọn Khác";
        if (bcp.rfind(L"he", 0) == 0) return L"אפשרויות נוספות";
        if (bcp.rfind(L"ja", 0) == 0) return L"その他のオプション";
        if (bcp.rfind(L"ko", 0) == 0) return L"기타 옵션";
        if (bcp.rfind(L"zh-TW", 0) == 0 || bcp.rfind(L"zh-HK", 0) == 0 || bcp.rfind(L"zh-Hant", 0) == 0) return L"其他選項";
        if (bcp.rfind(L"zh", 0) == 0) return L"其他选项";
        return L"Other Options";
    }

    struct UiTips
    {
        const wchar_t* skin;
        const wchar_t* icon;
        const wchar_t* history;
        const wchar_t* plugins;
        const wchar_t* reset_factory;
        const wchar_t* backup;
        const wchar_t* close_action;
        const wchar_t* widget_font;
        const wchar_t* widget_font_sz;
        const wchar_t* widget_reset_skin;
        const wchar_t* widget_each_color;
        const wchar_t* widget_ontop;
        const wchar_t* widget_penetrate;
        const wchar_t* widget_lock;
        const wchar_t* widget_outborder;
        const wchar_t* widget_fullscreen;
        const wchar_t* tb_font;
        const wchar_t* tb_font_sz;
        const wchar_t* tb_items;
        const wchar_t* tb_win11;
        const wchar_t* tb_horiz;
        const wchar_t* gen_check_upd;
        const wchar_t* gen_open_cfg;
        const wchar_t* gen_select_conn;
        const wchar_t* gen_lang;
        const wchar_t* gen_hw_sensor;
    };

    inline UiTips GetUiTips()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR") return {
            L"Trocar o tema visual (skin) do Widget flutuante.",
            L"Trocar o ícone exibido na bandeja do sistema (barra de tarefas).",
            L"Abrir o histórico diário de tráfego de rede em lista e calendário.",
            L"Gerenciar e configurar plugins instalados na pasta plugins\\.",
            L"Restaurar todas as configurações para o padrão de fábrica (salva backup antes em config-backup\\).",
            L"Abrir o gerenciador de backups automáticos e manuais (.zip / backup.env).",
            L"Definir se o botão Fechar (×) minimiza para a bandeja ou encerra o programa.",
            L"Escolher a fonte do Widget (tamanho até 50, com redimensionamento automático).",
            L"Tamanho da fonte do Widget (5 a 50; o Widget cresce proporcionalmente).",
            L"Restaurar a fonte e as cores originais da skin atual.",
            L"Permitir definir uma cor individual para cada métrica do Widget.",
            L"Manter o Widget sempre visível acima das demais janelas.",
            L"Ignorar cliques do mouse no Widget (desative pelo ícone da bandeja).",
            L"Impedir mover o Widget acidentalmente na área de trabalho.",
            L"Permitir posicionar o Widget parcialmente fora das bordas da tela.",
            L"Ocultar o Widget automaticamente em jogos ou vídeos em tela cheia.",
            L"Escolher a fonte das métricas na barra de tarefas (máximo 15).",
            L"Tamanho da fonte na barra de tarefas (5 a 15).",
            L"Abrir as opções de métricas da barra de tarefas (visibilidade, ordem, nomes personalizados e cores).",
            L"Ajustar alinhamento e espaço para Widgets na barra de tarefas do Windows 11.",
            L"Exibir todas as métricas lado a lado em uma única linha horizontal.",
            L"Verificar agora se existe uma nova versão disponível no GitHub.",
            L"Abrir a pasta onde os arquivos de configuração estão salvos.",
            L"Escolher quais adaptadores de rede serão monitorados.",
            L"Alterar o idioma da interface em tempo real (21 idiomas).",
            L"Ativar leitura de temperatura/uso deste componente via LibreHardwareMonitor."
        };
        if (bcp == L"pt-PT") return {
            L"Mudar o tema visual (skin) do Widget flutuante.",
            L"Mudar o ícone apresentado na área de notificação (barra de tarefas).",
            L"Abrir o histórico diário de tráfego de rede em lista e calendário.",
            L"Gerir e configurar plugins instalados na pasta plugins\\.",
            L"Repor todas as definições para os valores de fábrica (guarda cópia em config-backup\\).",
            L"Abrir o gestor de cópias de segurança automáticas e manuais (.zip / backup.env).",
            L"Definir se o botão Fechar (×) minimiza para a área de notificação ou sai.",
            L"Escolher o tipo de letra do Widget (até 50, com escala automática).",
            L"Tamanho da letra do Widget (5 a 50; o Widget cresce proporcionalmente).",
            L"Repor o tipo de letra e cores originais da skin atual.",
            L"Definir uma cor individual para cada métrica do Widget.",
            L"Manter o Widget sempre visível acima das outras janelas.",
            L"Ignorar cliques do rato no Widget (desative pela área de notificação).",
            L"Impedir mover o Widget acidentalmente no ambiente de trabalho.",
            L"Permitir posicionar o Widget parcialmente fora das bordas do ecrã.",
            L"Ocultar o Widget automaticamente em aplicações em ecrã inteiro.",
            L"Escolher o tipo de letra na barra de tarefas (máximo 15).",
            L"Tamanho da letra na barra de tarefas (5 a 15).",
            L"Abrir as opções de métricas da barra de tarefas (visibilidade, ordem, nomes personalizados e cores).",
            L"Ajustar o alinhamento e espaço para Widgets no Windows 11.",
            L"Apresentar todas as métricas lado a lado numa única linha.",
            L"Procurar agora novas versões disponíveis no GitHub.",
            L"Abrir a pasta onde os ficheiros de configuração são guardados.",
            L"Escolher os adaptadores de rede a monitorizar.",
            L"Alterar o idioma da interface em tempo real (21 idiomas).",
            L"Ativar leitura deste sensor através do LibreHardwareMonitor."
        };
        if (bcp.rfind(L"es", 0) == 0) return {
            L"Cambiar el tema visual (skin) del Widget flotante.",
            L"Cambiar el icono mostrado en la bandeja del sistema.",
            L"Abrir el historial diario de tráfico de red.",
            L"Administrar y configurar los plugins instalados en plugins\\.",
            L"Restablecer todos los ajustes de fábrica (crea copia previa en config-backup\\).",
            L"Abrir el administrador de copias automáticas y manuales (.zip / backup.env).",
            L"Elegir si Cerrar (×) minimiza a la bandeja o cierra el programa.",
            L"Elegir la fuente del Widget (hasta 50, con escala automática).",
            L"Tamaño de fuente del Widget (5 a 50; el Widget crece proporcionalmente).",
            L"Restaurar la fuente y colores originales del tema actual.",
            L"Asignar un color individual a cada métrica del Widget.",
            L"Mantener el Widget siempre encima de las demás ventanas.",
            L"Ignorar clics del ratón en el Widget (desactivar desde la bandeja).",
            L"Evitar mover accidentalmente el Widget en el escritorio.",
            L"Permitir colocar el Widget fuera de los bordes de la pantalla.",
            L"Ocultar el Widget automáticamente en pantalla completa.",
            L"Elegir la fuente de la barra de tareas (máximo 15).",
            L"Tamaño de fuente de la barra de tareas (5 a 15).",
            L"Abrir las opciones de métricas de la barra de tareas (visibilidad, orden, textos y colores).",
            L"Ajustar el espacio de Widgets y alineación en Windows 11.",
            L"Mostrar todas las métricas en una sola línea horizontal.",
            L"Comprobar ahora si hay una nueva versión en GitHub.",
            L"Abrir la carpeta donde se guardan las configuraciones.",
            L"Elegir los adaptadores de red que se monitorearán.",
            L"Cambiar el idioma de la interfaz en tiempo real (21 idiomas).",
            L"Activar el monitoreo de este componente con LibreHardwareMonitor."
        };
        if (bcp.rfind(L"fr", 0) == 0) return {
            L"Changer le thème visuel (skin) du Widget flottant.",
            L"Changer l'icône affichée dans la zone de notification.",
            L"Ouvrir l'historique quotidien du trafic réseau.",
            L"Gérer et configurer les extensions du dossier plugins\\.",
            L"Réinitialiser tous les paramètres (sauvegarde préalable dans config-backup\\).",
            L"Ouvrir le gestionnaire de sauvegardes automatiques et manuelles (.zip / backup.env).",
            L"Définir si Fermer (×) réduit dans la zone de notification ou quitte.",
            L"Choisir la police du Widget (jusqu'à 50, mise à l'échelle automatique).",
            L"Taille de police du Widget (5 à 50 ; redimensionnement proportionnel).",
            L"Restaurer la police et les couleurs d'origine du thème.",
            L"Définir une couleur distincte pour chaque mesure du Widget.",
            L"Garder le Widget toujours au-dessus des autres fenêtres.",
            L"Ignorer les clics sur le Widget (désactivable via l'icône système).",
            L"Empêcher le déplacement accidentel du Widget.",
            L"Autoriser le Widget à dépasser les bords de l'écran.",
            L"Masquer le Widget automatiquement en plein écran.",
            L"Choisir la police de la barre des tâches (maximum 15).",
            L"Taille de police de la barre des tâches (5 à 15).",
            L"Ouvrir les options des mesures de la barre des tâches (visibilité, ordre, textes et couleurs).",
            L"Ajuster l'alignement et l'espace Widgets sous Windows 11.",
            L"Afficher toutes les mesures sur une seule ligne horizontale.",
            L"Vérifier maintenant les mises à jour sur GitHub.",
            L"Ouvrir le dossier contenant les fichiers de configuration.",
            L"Choisir les cartes réseau à surveiller.",
            L"Changer la langue de l'interface en temps réel (21 langues).",
            L"Activer le capteur de ce composant via LibreHardwareMonitor."
        };
        if (bcp.rfind(L"de", 0) == 0) return {
            L"Design (Skin) des schwebenden Widgets wechseln.",
            L"Symbol im Infobereich (Taskleiste) ändern.",
            L"Täglichen Netzwerkverkehrsverlauf öffnen.",
            L"Plugins im Ordner plugins\\ verwalten und konfigurieren.",
            L"Alle Einstellungen auf Werkseinstellungen zurücksetzen (Backup in config-backup\\).",
            L"Automatische und manuelle Sicherungen verwalten (.zip / backup.env).",
            L"Festlegen, ob Schließen (×) in den Infobereich minimiert oder beendet.",
            L"Widget-Schriftart wählen (bis 50, automatische Skalierung).",
            L"Widget-Schriftgröße (5 bis 50; Widget skaliert proportional).",
            L"Originalschrift und -farben des aktuellen Designs wiederherstellen.",
            L"Für jede Widget-Metrik eine eigene Farbe festlegen.",
            L"Widget immer über anderen Fenstern anzeigen.",
            L"Mausklicks durch das Widget lassen (über Tray-Symbol deaktivierbar).",
            L"Versehentliches Verschieben des Widgets verhindern.",
            L"Positionierung teilweise außerhalb des Bildschirms erlauben.",
            L"Widget in Vollbildanwendungen automatisch ausblenden.",
            L"Schriftart der Taskleisten-Metriken wählen (max. 15).",
            L"Schriftgröße in der Taskleiste (5 bis 15).",
            L"Taskleisten-Metrikoptionen öffnen (Sichtbarkeit, Reihenfolge, Texte und Farben).",
            L"Ausrichtung und Widget-Abstand unter Windows 11 anpassen.",
            L"Alle Metriken nebeneinander in einer Zeile anzeigen.",
            L"Jetzt auf GitHub nach einer neuen Version suchen.",
            L"Ordner mit den Konfigurationsdateien öffnen.",
            L"Zu überwachende Netzwerkadapter auswählen.",
            L"Sprache sofort ohne Neustart wechseln (21 Sprachen).",
            L"Überwachung dieser Komponente via LibreHardwareMonitor aktivieren."
        };
        if (bcp.rfind(L"it", 0) == 0) return {
            L"Cambia il tema visivo (skin) del Widget mobile.",
            L"Cambia l'icona nell'area di notifica (barra delle applicazioni).",
            L"Apri la cronologia giornaliera del traffico di rete.",
            L"Gestisci e configura i plugin nella cartella plugins\\.",
            L"Ripristina le impostazioni di fabbrica (backup in config-backup\\).",
            L"Apri il gestore di backup automatici e manuali (.zip / backup.env).",
            L"Scegli se Chiudi (×) riduce a icona nella barra o esce.",
            L"Scegli il carattere del Widget (fino a 50 con scala automatica).",
            L"Dimensione carattere Widget (5-50; scala proporzionale).",
            L"Ripristina carattere e colori originali della skin.",
            L"Assegna un colore distinto a ogni metrica del Widget.",
            L"Mantieni il Widget sempre sopra le altre finestre.",
            L"Ignora i clic sul Widget (disattivabile dall'icona di sistema).",
            L"Impedisci di spostare accidentalmente il Widget.",
            L"Consenti al Widget di uscire dai bordi dello schermo.",
            L"Nascondi automaticamente il Widget a schermo intero.",
            L"Scegli il carattere della barra delle applicazioni (max 15).",
            L"Dimensione carattere barra delle applicazioni (5-15).",
            L"Apri le opzioni metriche della barra (visibilità, ordine, testi e colori).",
            L"Regola spazio Widget e allineamento in Windows 11.",
            L"Mostra tutte le metriche su un'unica riga orizzontale.",
            L"Controlla ora nuove versioni su GitHub.",
            L"Apri la cartella dei file di configurazione.",
            L"Seleziona gli adattatori di rete da monitorare.",
            L"Cambia la lingua dell'interfaccia in tempo reale (21 lingue).",
            L"Abilita questo sensore tramite LibreHardwareMonitor."
        };
        if (bcp.rfind(L"nl", 0) == 0) return {
            L"Visueel thema (skin) van de zwevende Widget wijzigen.",
            L"Pictogram in het systeemvak wijzigen.",
            L"Dagelijkse netwerkverkeersgeschiedenis openen.",
            L"Plug-ins in de map plugins\\ beheren en instellen.",
            L"Alle instellingen terugzetten naar fabrieksinstellingen (back-up in config-backup\\).",
            L"Automatische en handmatige back-ups beheren (.zip / backup.env).",
            L"Kies of Sluiten (×) naar het systeemvak minimaliseert of afsluit.",
            L"Widget-lettertype kiezen (tot 50, automatische schaal).",
            L"Widget-lettergrootte (5 tot 50; schaalt proportioneel mee).",
            L"Origineel lettertype en kleuren van de skin herstellen.",
            L"Voor elke Widget-metriek een eigen kleur instellen.",
            L"Widget altijd boven andere vensters houden.",
            L"Muisklikken door de Widget heen laten (via systeemvak uitzetten).",
            L"Voorkom per ongeluk verplaatsen van de Widget.",
            L"Toestaan dat de Widget buiten de schermranden komt.",
            L"Widget automatisch verbergen in volledig scherm.",
            L"Lettertype op de taakbalk kiezen (max. 15).",
            L"Lettergrootte op de taakbalk (5 tot 15).",
            L"Taakbalk-metriekopties openen (zichtbaarheid, volgorde, teksten en kleuren).",
            L"Uitlijning en Widget-ruimte voor Windows 11 aanpassen.",
            L"Alle metrieken naast elkaar op één regel tonen.",
            L"Nu controleren op updates op GitHub.",
            L"Map met configuratiebestanden openen.",
            L"Selecteer welke netwerkadapters worden gevolgd.",
            L"Interface-taal direct wisselen (21 talen).",
            L"Sensor voor dit onderdeel inschakelen via LibreHardwareMonitor."
        };
        if (bcp.rfind(L"ru", 0) == 0) return {
            L"Сменить тему оформления (скин) плавающего виджета.",
            L"Сменить значок в системном трее.",
            L"Открыть историю сетевого трафика по дням.",
            L"Управление и настройка плагинов в папке plugins\\.",
            L"Сбросить все настройки (копия сохранится в config-backup\\).",
            L"Открыть менеджер автоматических и ручных резервных копий (.zip / backup.env).",
            L"Действие кнопки Закрыть (×): свернуть в трей или выйти.",
            L"Выбрать шрифт виджета (до 50, с автомасштабированием).",
            L"Размер шрифта виджета (5–50; виджет растёт пропорционально).",
            L"Вернуть исходный шрифт и цвета текущего скина.",
            L"Задать отдельный цвет для каждого показателя виджета.",
            L"Держать виджет поверх всех остальных окон.",
            L"Пропускать клики мыши сквозь виджет.",
            L"Запретить случайное перетаскивание виджета.",
            L"Разрешить размещение виджета за пределами экрана.",
            L"Скрывать виджет в полноэкранных приложениях.",
            L"Выбрать шрифт панели задач (макс. 15).",
            L"Размер шрифта панели задач (5–15).",
            L"Открыть параметры метрик панели задач (видимость, порядок, подписи и цвета).",
            L"Настроить отступ для виджетов в Windows 11.",
            L"Отображать показатели в одну горизонтальную строку.",
            L"Проверить наличие обновлений на GitHub.",
            L"Открыть папку с файлами конфигурации.",
            L"Выбрать отслеживаемые сетевые адаптеры.",
            L"Мгновенно сменить язык интерфейса (21 язык).",
            L"Включить датчик через LibreHardwareMonitor."
        };
        if (bcp.rfind(L"uk", 0) == 0) return {
            L"Змінити тему (скін) плаваючого віджета.",
            L"Змінити значок у системному треї.",
            L"Відкрити щоденну історію мережевого трафіку.",
            L"Керування плагінами в теці plugins\\.",
            L"Скинути всі налаштування (копія збережеться в config-backup\\).",
            L"Відкрити менеджер резервних копій (.zip / backup.env).",
            L"Дія кнопки Закрити (×): згорнути в трей або вийти.",
            L"Вибрати шрифт віджета (до 50, автомасштабування).",
            L"Розмір шрифту віджета (5–50; віджет масштабується).",
            L"Повернути початкові шрифт і кольори скіна.",
            L"Задати окремий колір для кожного показника.",
            L"Тримати віджет поверх інших вікон.",
            L"Пропускати кліки миші крізь віджет.",
            L"Заборонити випадкове переміщення віджета.",
            L"Дозволити віджету виходити за межі екрана.",
            L"Приховувати віджет у повноекранному режимі.",
            L"Вибрати шрифт панелі завдань (макс. 15).",
            L"Розмір шрифту панелі завдань (5–15).",
            L"Відкрити параметри метрик панелі завдань (видимість, порядок, підписи та кольори).",
            L"Налаштувати відступ віджетів у Windows 11.",
            L"Показувати всі показники в один рядок.",
            L"Перевірити оновлення на GitHub.",
            L"Відкрити теку з конфігурацією.",
            L"Вибрати мережеві адаптери для моніторингу.",
            L"Змінити мову інтерфейсу миттєво (21 мова).",
            L"Увімкнути датчик через LibreHardwareMonitor."
        };
        if (bcp.rfind(L"pl", 0) == 0) return {
            L"Zmień motyw graficzny (skórkę) widżetu.",
            L"Zmień ikonę w zasobniku systemowym.",
            L"Otwórz dzienną historię ruchu sieciowego.",
            L"Zarządzaj wtyczkami w folderze plugins\\.",
            L"Przywróć ustawienia fabryczne (kopia w config-backup\\).",
            L"Otwórz menedżer kopii zapasowych (.zip / backup.env).",
            L"Wybierz, czy Zamknij (×) minimalizuje do zasobnika, czy zamyka program.",
            L"Wybierz czcionkę widżetu (do 50, automatyczne skalowanie).",
            L"Rozmiar czcionki widżetu (5–50; skalowanie proporcjonalne).",
            L"Przywróć domyślną czcionkę i kolory skórki.",
            L"Ustaw osobny kolor dla każdej metryki widżetu.",
            L"Utrzymuj widżet zawsze na wierzchu.",
            L"Przepuszczaj kliknięcia myszy przez widżet.",
            L"Zablokuj przypadkowe przesuwanie widżetu.",
            L"Pozwól umieścić widżet poza krawędzią ekranu.",
            L"Ukryj widżet automatycznie na pełnym ekranie.",
            L"Wybierz czcionkę paska zadań (maks. 15).",
            L"Rozmiar czcionki paska zadań (5–15).",
            L"Otwórz opcje metryk paska zadań (widoczność, kolejność, teksty i kolory).",
            L"Dostosuj odstęp widżetów w Windows 11.",
            L"Wyświetlaj metryki w jednym poziomym wierszu.",
            L"Sprawdź aktualizacje w serwisie GitHub.",
            L"Otwórz folder z plikami konfiguracji.",
            L"Wybierz monitorowane karty sieciowe.",
            L"Zmień język interfejsu na żywo (21 języków).",
            L"Włącz odczyt czujnika przez LibreHardwareMonitor."
        };
        if (bcp.rfind(L"tr", 0) == 0) return {
            L"Yüzen Widget'ın görsel temasını (skin) değiştir.",
            L"Sistem tepsisindeki simgeyi değiştir.",
            L"Günlük ağ trafiği geçmişini aç.",
            L"plugins\\ klasöründeki eklentileri yönet.",
            L"Tüm ayarları fabrika değerlerine sıfırla (önce config-backup\\ yedeği alınır).",
            L"Otomatik ve elle yedekleme yöneticisini aç (.zip / backup.env).",
            L"Kapat (×) düğmesinin tepsiye küçülteceğini veya çıkacağını seç.",
            L"Widget yazı tipini seç (otomatik ölçeklemeyle en fazla 50).",
            L"Widget yazı boyutu (5–50; orantılı büyür).",
            L"Geçerli temanın varsayılan yazı tipini ve renklerini geri yükle.",
            L"Her Widget metriği için ayrı renk belirle.",
            L"Widget'ı her zaman diğer pencerelerin üstünde tut.",
            L"Fare tıklamalarının Widget'tan geçmesini sağla.",
            L"Widget'ın yanlışlıkla taşınmasını engelle.",
            L"Widget'ın ekran kenarlarının dışına çıkmasına izin ver.",
            L"Tam ekran uygulamalarda Widget'ı otomatik gizle.",
            L"Görev çubuğu yazı tipini seç (maks. 15).",
            L"Görev çubuğu yazı boyutu (5–15).",
            L"Görev çubuğu metrik seçeneklerini aç (görünürlük, sıra, etiketler ve renkler).",
            L"Windows 11 Widget boşluğunu ve hizalamasını ayarla.",
            L"Tüm metrikleri tek yatay satırda göster.",
            L"GitHub'da yeni sürüm olup olmadığını kontrol et.",
            L"Yapılandırma dosyalarının klasörünü aç.",
            L"İzlenecek ağ bağdaştırıcılarını seç.",
            L"Arayüz dilini yeniden başlatmadan değiştir (21 dil).",
            L"LibreHardwareMonitor ile bu sensörü etkinleştir."
        };
        if (bcp.rfind(L"hu", 0) == 0) return {
            L"A lebegő Widget vizuális témájának (skin) módosítása.",
            L"A tálcaértesítési ikon cseréje.",
            L"Napi hálózati forgalmi előzmények megnyitása.",
            L"A plugins\\ mappa bővítményeinek kezelése.",
            L"Gyári beállítások visszaállítása (mentés a config-backup\\ mappába).",
            L"Automatikus és kézi biztonsági mentés kezelő (.zip / backup.env).",
            L"A Bezárás (×) gomb viselkedése: tálca vagy kilépés.",
            L"Widget betűtípusa (max. 50, automatikus méretezés).",
            L"Widget betűmérete (5–50; arányosan méreteződik).",
            L"Az aktuális téma eredeti betűtípusának és színeinek visszaállítása.",
            L"Egyedi szín beállítása minden Widget-metrikához.",
            L"A Widget mindig más ablakok felett marad.",
            L"Átkattintás engedélyezése a widgeten.",
            L"A Widget véletlen mozgatásának tiltása.",
            L"Engedélyezi a Widget kilógását a képernyő szélén.",
            L"Automatikus elrejtés teljes képernyős alkalmazásoknál.",
            L"Tálca betűtípusa (max. 15).",
            L"Tálca betűmérete (5–15).",
            L"Tálca metrikabeállítások megnyitása (láthatóság, sorrend, szövegek és színek).",
            L"Windows 11 Widget térköz és igazítás beállítása.",
            L"Összes metrika megjelenítése egy vízszintes sorban.",
            L"Frissítések ellenőrzése a GitHubon.",
            L"Konfigurációs fájlok mappájának megnyitása.",
            L"Figyelni kívánt hálózati adapterek kiválasztása.",
            L"Nyelv azonnali cseréje (21 nyelv).",
            L"Érzékelő engedélyezése a LibreHardwareMonitorral."
        };
        if (bcp.rfind(L"sl", 0) == 0) return {
            L"Zamenjaj vizualno temo (preobleko) pripomočka.",
            L"Zamenjaj ikono v sistemski vrstici.",
            L"Odpri dnevno zgodovino omrežnega prometa.",
            L"Upravljaj vtičnike v mapi plugins\\.",
            L"Ponastavi na tovarniške nastavitve (kopija v config-backup\\).",
            L"Odpri upravitelja varnostnih kopij (.zip / backup.env).",
            L"Določi, ali gumb Zapri (×) minimira v vrstico ali zapre program.",
            L"Izberi pisavo pripomočka (do 50, samodejno skaliranje).",
            L"Velikost pisave pripomočka (5–50; sorazmerno povečanje).",
            L"Obnovi privzeto pisavo in barve preobleke.",
            L"Nastavi ločeno barvo za vsako meritev pripomočka.",
            L"Pripomoček vedno nad drugimi okni.",
            L"Prepusti klike miške skozi pripomoček.",
            L"Prepreči nenamerno premikanje pripomočka.",
            L"Dovoli postavitev pripomočka delno izven zaslona.",
            L"Samodejno skrij pripomoček v celozaslonskih aplikacijah.",
            L"Izberi pisavo opravilne vrstice (največ 15).",
            L"Velikost pisave opravilne vrstice (5–15).",
            L"Odpri možnosti meritev opravilne vrstice (vidnost, vrstni red, oznake in barve).",
            L"Prilagodi razmik pripomočkov v Windows 11.",
            L"Prikaži vse meritve v eni vodoravni vrstici.",
            L"Preveri posodobitve na GitHubu.",
            L"Odpri mapo s konfiguracijskimi datotekami.",
            L"Izberi nadzorovane omrežne vmesnike.",
            L"Preklopi jezik takoj (21 jezikov).",
            L"Omogoči senzor prek LibreHardwareMonitor."
        };
        if (bcp.rfind(L"he", 0) == 0) return {
            L"החלף את ערכת העיצוב של הווידג'ט הצף.",
            L"החלף את הסמל במגש המערכת.",
            L"פתח את היסטוריית תעבורת הרשת היומית.",
            L"נהל והגדר תוספים בתיקיית plugins\\.",
            L"אפס את כל ההגדרות לברירת המחדל (גיבוי נשמר ב-config-backup\\).",
            L"פתח את מנהל הגיבויים האוטומטיים והידניים (.zip / backup.env).",
            L"בחר אם סגירה (×) ממזערת למגש או סוגרת את התוכנה.",
            L"בחר גופן לווידג'ט (עד 50 עם שינוי גודל אוטומטי).",
            L"גודל גופן לווידג'ט (5–50; גדל באופן יחסי).",
            L"שחזר גופן וצבעי ברירת מחדל של העיצוב.",
            L"הגדר צבע נפרד לכל מדד בווידג'ט.",
            L"השאר את הווידג'ט מעל חלונות אחרים.",
            L"אפשר ללחיצות עכבר לעבור דרך הווידג'ט.",
            L"מנע הזזה מקרית של הווידג'ט.",
            L"אפשר למקם את הווידג'ט מחוץ לגבולות המסך.",
            L"הסתר את הווידג'ט אוטומטית במסך מלא.",
            L"בחר גופן לשורת המשימות (מקס' 15).",
            L"גודל גופן לשורת המשימות (5–15).",
            L"פתח את אפשרויות המדדים של שורת המשימות (נראות, סדר, תוויות וצבעים).",
            L"התאם ריווח ויישור לווידג'טים ב-Windows 11.",
            L"הצג את כל המדדים בשורה אופקית אחת.",
            L"בדוק עדכונים חדשים ב-GitHub.",
            L"פתח את תיקיית קובצי ההגדרות.",
            L"בחר מתאמי רשת לניטור.",
            L"החלף שפה בזמן אמת (21 שפות).",
            L"הפעל חיישן דרך LibreHardwareMonitor."
        };
        if (bcp.rfind(L"vi", 0) == 0) return {
            L"Đổi giao diện (skin) của Widget nổi.",
            L"Đổi biểu tượng hiển thị trên khay hệ thống.",
            L"Mở lịch sử lưu lượng mạng hằng ngày.",
            L"Quản lý và cấu hình tiện ích mở rộng trong plugins\\.",
            L"Khôi phục cài đặt gốc (tự sao lưu vào config-backup\\).",
            L"Mở trình quản lý sao lưu tự động và thủ công (.zip / backup.env).",
            L"Chọn nút Đóng (×) thu nhỏ xuống khay hay thoát hẳn.",
            L"Chọn phông chữ Widget (tối đa 50, tự phóng to).",
            L"Cỡ chữ Widget (5–50; tự động co giãn theo tỷ lệ).",
            L"Khôi phục phông chữ và màu gốc của giao diện.",
            L"Đặt màu riêng cho từng chỉ số trên Widget.",
            L"Giữ Widget luôn hiển thị trên các cửa sổ khác.",
            L"Cho phép nhấp chuột xuyên qua Widget.",
            L"Khóa vị trí, tránh kéo nhầm Widget.",
            L"Cho phép đặt Widget vượt mép màn hình.",
            L"Tự ẩn Widget khi chạy ứng dụng toàn màn hình.",
            L"Chọn phông chữ trên thanh tác vụ (tối đa 15).",
            L"Cỡ chữ trên thanh tác vụ (5–15).",
            L"Mở tùy chọn chỉ số thanh tác vụ (hiển thị, thứ tự, nhãn và màu sắc).",
            L"Chỉnh khoảng cách Widget trên Windows 11.",
            L"Hiển thị tất cả chỉ số trên một hàng ngang.",
            L"Kiểm tra phiên bản mới trên GitHub.",
            L"Mở thư mục chứa tệp cấu hình.",
            L"Chọn bộ điều hợp mạng cần theo dõi.",
            L"Đổi ngôn ngữ giao diện ngay lập tức (21 ngôn ngữ).",
            L"Bật cảm biến qua LibreHardwareMonitor."
        };
        if (bcp.rfind(L"ja", 0) == 0) return {
            L"フローティングウィジェットのテーマ（スキン）を変更します。",
            L"システムトレイに表示されるアイコンを変更します。",
            L"日別のネットワーク通信量履歴を開きます。",
            L"plugins\\ フォルダ内のプラグインを管理・設定します。",
            L"すべての設定を初期化します（config-backup\\ に自動バックアップ）。",
            L"自動・手動バックアップ管理を開きます（.zip / backup.env）。",
            L"閉じる (×) をトレイ格納にするか終了にするか設定します。",
            L"ウィジェットのフォントを選択（最大50、自動拡大対応）。",
            L"ウィジェットのフォントサイズ（5〜50、サイズも比例拡大）。",
            L"現在のスキンの元のフォントと色を復元します。",
            L"ウィジェットの各項目ごとに個別の色を設定します。",
            L"ウィジェットを常に他のウィンドウより手前に表示します。",
            L"ウィジェットのマウスクリックを背後に透過します。",
            L"ウィジェットの誤った移動を防ぎます。",
            L"ウィジェットを画面端の外に配置できるようにします。",
            L"全画面アプリ実行時にウィジェットを自動非表示にします。",
            L"タスクバー表示のフォントを選択（最大15）。",
            L"タスクバー表示のフォントサイズ（5〜15）。",
            L"タスクバーの項目オプションを開く（表示、並び順、文字、色）。",
            L"Windows 11 ウィジェット領域の余白と配置を調整します。",
            L"すべての項目を横一列に並べて表示します。",
            L"GitHub で最新バージョンを確認します。",
            L"設定ファイルが保存されているフォルダを開きます。",
            L"監視するネットワークアダプターを選択します。",
            L"再起動なしで表示言語を切り替えます（21言語）。",
            L"LibreHardwareMonitor でセンサー計測を有効にします。"
        };
        if (bcp.rfind(L"ko", 0) == 0) return {
            L"플로팅 위젯의 테마(스킨)를 변경합니다.",
            L"시스템 트레이에 표시되는 아이콘을 변경합니다.",
            L"일별 네트워크 트래픽 기록을 엽니다.",
            L"plugins\\ 폴더의 플러그인을 관리 및 설정합니다.",
            L"모든 설정을 기본값으로 초기화합니다(config-backup\\에 백업).",
            L"자동 및 수동 백업 관리자를 엽니다(.zip / backup.env).",
            L"닫기 (×) 동작을 트레이 최소화 또는 종료로 선택합니다.",
            L"위젯 글꼴 선택(최대 50, 자동 크기 조절).",
            L"위젯 글꼴 크기(5~50, 비율에 맞춰 자동 확대).",
            L"현재 스킨의 기본 글꼴과 색상을 복원합니다.",
            L"위젯 항목별로 개별 색상을 지정합니다.",
            L"위젯을 항상 다른 창 위에 표시합니다.",
            L"마우스 클릭이 위젯을 통과하도록 합니다.",
            L"위젯이 실수로 이동되지 않도록 잠급니다.",
            L"위젯을 화면 경계 밖으로 배치할 수 있습니다.",
            L"전체 화면 앱 실행 시 위젯을 자동으로 숨깁니다.",
            L"작업 표시줄 글꼴 선택(최대 15).",
            L"작업 표시줄 글꼴 크기(5~15).",
            L"작업 표시줄 지표 옵션을 엽니다(표시, 순서, 텍스트, 색상).",
            L"Windows 11 위젯 여백 및 정렬을 조정합니다.",
            L"모든 항목을 한 줄에 가로로 표시합니다.",
            L"GitHub에서 새 버전을 확인합니다.",
            L"설정 파일이 저장된 폴더를 엽니다.",
            L"모니터링할 네트워크 어댑터를 선택합니다.",
            L"재시작 없이 언어를 실시간 변경합니다(21개 언어).",
            L"LibreHardwareMonitor로 센서를 활성화합니다."
        };
        if (bcp == L"zh-CN") return {
            L"切换悬浮小组件的主题皮肤。",
            L"更换系统托盘（任务栏通知区域）图标。",
            L"打开每日网络流量历史记录。",
            L"管理与配置 plugins\\ 目录中的插件。",
            L"恢复所有默认设置（重置前自动备份至 config-backup\\）。",
            L"打开自动与手动备份管理器（.zip / backup.env）。",
            L"设置关闭按钮 (×) 为最小化到托盘或直接退出。",
            L"选择小组件字体（最大 50，窗口等比自动缩放）。",
            L"小组件字号（5–50，窗口随字号等比放大）。",
            L"恢复当前皮肤的默认字体与颜色。",
            L"为小组件的每个指标单独设置颜色。",
            L"保持小组件始终置顶于其他窗口之上。",
            L"允许鼠标点击穿透小组件（可在托盘图标取消）。",
            L"防止误拖动小组件位置。",
            L"允许将小组件拖出屏幕边缘。",
            L"在全屏游戏或视频时自动隐藏小组件。",
            L"选择任务栏指标字体（最大 15）。",
            L"任务栏指标字号（5–15）。",
            L"打开任务栏指标选项（显示、顺序、自定义名称与颜色）。",
            L"调整 Windows 11 小组件间距与对齐方式。",
            L"将所有指标横向排成一行显示。",
            L"立即检查 GitHub 是否有新版本。",
            L"打开配置文件所在文件夹。",
            L"选择要监控的网络适配器。",
            L"实时切换界面语言（支持 21 种语言）。",
            L"通过 LibreHardwareMonitor 启用该硬件传感器。"
        };
        if (bcp == L"zh-TW") return {
            L"切換浮動小工具的面板主題。",
            L"更換系統匣（工作列通知區域）圖示。",
            L"開啟每日網路流量歷史記錄。",
            L"管理與設定 plugins\\ 資料夾中的外掛。",
            L"還原所有預設設定（重設前自動備份至 config-backup\\）。",
            L"開啟自動與手動備份管理員（.zip / backup.env）。",
            L"設定關閉按鈕 (×) 為最小化至系統匣或直接結束。",
            L"選擇小工具字型（最大 50，視窗等比自動縮放）。",
            L"小工具字級（5–50，視窗隨字級等比放大）。",
            L"還原目前面板的預設字型與色彩。",
            L"為小工具的每個指標單獨設定色彩。",
            L"保持小工具始終置頂於其他視窗上方。",
            L"允許滑鼠點擊穿透小工具（可由系統匣取消）。",
            L"防止誤拖曳小工具位置。",
            L"允許將小工具移出螢幕邊緣。",
            L"在全螢幕遊戲或影片時自動隱藏小工具。",
            L"選擇工作列指標字型（最大 15）。",
            L"工作列指標字級（5–15）。",
            L"開啟工作列指標選項（顯示、順序、自訂名稱與色彩）。",
            L"調整 Windows 11 小工具間距與對齊方式。",
            L"將所有指標橫向排成單行顯示。",
            L"立即檢查 GitHub 是否有新版本。",
            L"開啟設定檔所在資料夾。",
            L"選擇要監控的網路介面卡。",
            L"即時切換介面語言（支援 21 種語言）。",
            L"透過 LibreHardwareMonitor 啟用此硬體感測器。"
        };
        return {
            L"Change the visual theme (skin) of the floating Widget.",
            L"Change the icon shown in the system tray (notification area).",
            L"Open daily network traffic history in list and calendar views.",
            L"Manage and configure plugins installed in the plugins\\ folder.",
            L"Reset all settings to factory defaults (saves a backup to config-backup\\ first).",
            L"Open the automatic and manual backup manager (.zip / backup.env).",
            L"Choose whether Close (×) minimizes to the system tray or exits the app.",
            L"Pick the Widget font (size up to 50 with automatic scaling).",
            L"Widget font size (5 to 50; the Widget scales proportionally).",
            L"Restore the original font and colors of the current skin.",
            L"Assign an individual color to each metric on the Widget.",
            L"Keep the Widget always visible above other windows.",
            L"Let mouse clicks pass through the Widget (turn off from the tray icon).",
            L"Prevent accidentally dragging the Widget on the desktop.",
            L"Allow placing the Widget partially outside screen edges.",
            L"Automatically hide the Widget during fullscreen apps or videos.",
            L"Pick the taskbar metrics font (maximum size 15).",
            L"Taskbar metrics font size (5 to 15).",
            L"Open taskbar metric options (visibility, order, custom labels, and individual colors).",
            L"Adjust Widgets spacing and alignment on the Windows 11 taskbar.",
            L"Display all metrics side by side on a single horizontal row.",
            L"Check GitHub now for a newer release.",
            L"Open the folder where configuration files are stored.",
            L"Select which network adapters should be monitored.",
            L"Switch interface language live without restarting (21 languages).",
            L"Enable reading this component via LibreHardwareMonitor."
        };
    }

    struct WidgetExtrasTexts
    {
        const wchar_t* btn_reset_pos;
        const wchar_t* chk_more_info;
        const wchar_t* chk_abbreviate;
        const wchar_t* lbl_opacity;
        const wchar_t* lbl_corner;
        const wchar_t* lbl_margin;
        const wchar_t* corner_br;
        const wchar_t* corner_bl;
        const wchar_t* corner_tr;
        const wchar_t* corner_tl;
        const wchar_t* tip_reset_pos;
        const wchar_t* tip_toggle_vis;
        const wchar_t* tip_more_info;
        const wchar_t* tip_abbreviate;
        const wchar_t* tip_opacity;
        const wchar_t* tip_metric_options;
        const wchar_t* tip_corner;
        const wchar_t* tip_margin;
    };

    inline WidgetExtrasTexts GetWidgetExtrasTexts()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR") return {
            L"Restaurar Posição",
            L"Mostrar mais informações (CPU, GPU, memória e temperaturas)",
            L"Abreviar nomes das métricas no Widget",
            L"Opacidade do Widget:",
            L"Canto padrão:",
            L"Margem:",
            L"Inferior direito",
            L"Inferior esquerdo",
            L"Superior direito",
            L"Superior esquerdo",
            L"Reposiciona o Widget no canto e margem padrão configurados.",
            L"Mostra ou oculta imediatamente o Widget na área de trabalho.",
            L"Expande ou recolhe as informações extras de CPU, GPU, memória e temperaturas no Widget.",
            L"Usa siglas compactas (MEM, HD, PL.M) nos rótulos do Widget.",
            L"Ajusta em tempo real a transparência do Widget (10% a 100%).",
            L"Abrir as opções de métricas do Widget (visibilidade, ordem, nomes personalizados e cores do rótulo e valor).",
            L"Define o canto padrão usado ao iniciar ou ao clicar em Restaurar Posição.",
            L"Define o espaçamento padrão entre o Widget e as bordas da tela/barra de tarefas (0,5 a 2,5 cm)."
        };
        if (bcp == L"pt-PT") return {
            L"Repor Posição",
            L"Mostrar mais informações (CPU, GPU, memória e temperaturas)",
            L"Abreviar nomes das métricas no Widget",
            L"Opacidade do Widget:",
            L"Canto padrão:",
            L"Margem:",
            L"Inferior direito",
            L"Inferior esquerdo",
            L"Superior direito",
            L"Superior esquerdo",
            L"Reposiciona o Widget no canto e margem padrão configurados.",
            L"Mostra ou oculta imediatamente o Widget no ambiente de trabalho.",
            L"Expande ou recolhe informações extras de CPU, GPU, memória e temperaturas.",
            L"Usa siglas compactas nos rótulos do Widget.",
            L"Ajusta em tempo real a transparência do Widget (10% a 100%).",
            L"Abrir as opções de métricas do Widget (visibilidade, ordem, nomes personalizados e cores do rótulo e valor).",
            L"Define o canto padrão usado ao iniciar ou ao clicar em Repor Posição.",
            L"Define o espaçamento padrão entre o Widget e os limites do ecrã/barra de tarefas (0,5 a 2,5 cm)."
        };
        if (bcp.rfind(L"es", 0) == 0) return {
            L"Restaurar Posición",
            L"Mostrar más información (CPU, GPU, memoria y temperaturas)",
            L"Abreviar nombres de métricas en el Widget",
            L"Opacidad del Widget:",
            L"Esquina predeterminada:",
            L"Margen:",
            L"Inferior derecha",
            L"Inferior izquierda",
            L"Superior derecha",
            L"Superior izquierda",
            L"Vuelve a colocar el Widget en la esquina y margen predeterminados.",
            L"Muestra u oculta al instante el Widget en el escritorio.",
            L"Expande o contrae las métricas extra de CPU, GPU, memoria y temperaturas.",
            L"Usa abreviaturas compactas en las etiquetas del Widget.",
            L"Ajusta en tiempo real la transparencia del Widget (10% a 100%).",
            L"Abrir las opciones de métricas del Widget (visibilidad, orden, textos y colores de etiqueta y valor).",
            L"Elige la esquina predeterminada al iniciar o al pulsar Restaurar Posición.",
            L"Define el espacio entre el Widget y los bordes de la pantalla/barra de tareas (0,5 a 2,5 cm)."
        };
        if (bcp.rfind(L"fr", 0) == 0) return {
            L"Réinitialiser la position",
            L"Afficher plus d'infos (CPU, GPU, mémoire et températures)",
            L"Abréger les noms des métriques sur le Widget",
            L"Opacité du Widget :",
            L"Coin par défaut :",
            L"Marge :",
            L"Bas droite",
            L"Bas gauche",
            L"Haut droite",
            L"Haut gauche",
            L"Replace le Widget dans le coin et avec la marge par défaut.",
            L"Affiche ou masque instantanément le Widget sur le bureau.",
            L"Affiche ou réduit les métriques supplémentaires sur le Widget.",
            L"Utilise des libellés courts sur le Widget.",
            L"Règle la transparence du Widget en temps réel (10% à 100%).",
            L"Ouvrir les options des métriques du Widget (visibilité, ordre, textes et couleurs du libellé et de la valeur).",
            L"Définit le coin par défaut au démarrage ou lors de la réinitialisation.",
            L"Définit l'espacement entre le Widget et les bords de l'écran (0,5 à 2,5 cm)."
        };
        if (bcp.rfind(L"de", 0) == 0) return {
            L"Position zurücksetzen",
            L"Mehr Informationen anzeigen (CPU, GPU, Speicher & Temperaturen)",
            L"Metriknamen im Widget abkürzen",
            L"Widget-Deckkraft:",
            L"Standardecke:",
            L"Abstand:",
            L"Unten rechts",
            L"Unten links",
            L"Oben rechts",
            L"Oben links",
            L"Setzt das Widget in die gewählte Ecke mit Standardabstand zurück.",
            L"Blendet das Desktop-Widget sofort ein oder aus.",
            L"Erweitert oder reduziert zusätzliche CPU-, GPU-, RAM- und Temperaturwerte.",
            L"Verwendet kurze Beschriftungen im Widget.",
            L"Passt die Transparenz des Widgets live an (10% bis 100%).",
            L"Widget-Metrikoptionen öffnen (Sichtbarkeit, Reihenfolge, Texte sowie Beschriftungs- und Wertfarben).",
            L"Legt die Standardecke beim Start oder Zurücksetzen fest.",
            L"Legt den Abstand zu Bildschirmrand und Taskleiste fest (0,5 bis 2,5 cm)."
        };
        if (bcp.rfind(L"it", 0) == 0) return {
            L"Ripristina posizione",
            L"Mostra più informazioni (CPU, GPU, memoria e temperature)",
            L"Abbrevia i nomi delle metriche sul Widget",
            L"Opacità del Widget:",
            L"Angolo predefinito:",
            L"Margine:",
            L"In basso a destra",
            L"In basso a sinistra",
            L"In alto a destra",
            L"In alto a sinistra",
            L"Riposiziona il Widget nell'angolo e col margine predefiniti.",
            L"Mostra o nasconde subito il Widget sul desktop.",
            L"Espande o riduce le metriche aggiuntive sul Widget.",
            L"Usa etichette compatte sul Widget.",
            L"Regola la trasparenza del Widget in tempo reale (10%–100%).",
            L"Apri le opzioni metriche del Widget (visibilità, ordine, testi e colori di etichetta e valore).",
            L"Imposta l'angolo predefinito all'avvio o al ripristino posizione.",
            L"Imposta la distanza del Widget dai bordi dello schermo (0,5–2,5 cm)."
        };
        if (bcp.rfind(L"nl", 0) == 0) return {
            L"Positie herstellen",
            L"Meer info tonen (CPU, GPU, geheugen en temperaturen)",
            L"Metrieknamen op Widget afkorten",
            L"Widgetdekking:",
            L"Standaardhoek:",
            L"Marge:",
            L"Rechtsonder",
            L"Linksonder",
            L"Rechtsboven",
            L"Linksboven",
            L"Zet de Widget terug in de gekozen hoek met standaardmarge.",
            L"Toont of verbergt de bureaubladwidget direct.",
            L"Vouwt extra CPU-, GPU-, geheugen- en temperatuurinformatie uit of in.",
            L"Gebruikt compacte labels op de Widget.",
            L"Past de transparantie van de Widget live aan (10%–100%).",
            L"Widget-metriekopties openen (zichtbaarheid, volgorde, teksten en kleuren van label en waarde).",
            L"Kies de standaardhoek bij opstarten of herstellen van positie.",
            L"Stel de afstand tussen Widget en schermranden in (0,5–2,5 cm)."
        };
        if (bcp.rfind(L"ru", 0) == 0) return {
            L"Сбросить позицию",
            L"Показывать больше данных (CPU, GPU, память и температуры)",
            L"Сокращать названия метрик на виджете",
            L"Непрозрачность виджета:",
            L"Угол по умолчанию:",
            L"Отступ:",
            L"Снизу справа",
            L"Снизу слева",
            L"Сверху справа",
            L"Сверху слева",
            L"Возвращает виджет в выбранный угол со стандартным отступом.",
            L"Мгновенно показывает или скрывает виджет на рабочем столе.",
            L"Разворачивает или скрывает дополнительные метрики на виджете.",
            L"Использует короткие подписи в виджете.",
            L"Плавно меняет прозрачность виджета в реальном времени (10%–100%).",
            L"Открыть параметры метрик виджета (видимость, порядок, подписи, цвета меток и значений).",
            L"Задаёт угол по умолчанию при запуске или сбросе позиции.",
            L"Задаёт отступ от краёв экрана и панели задач (0,5–2,5 см)."
        };
        if (bcp.rfind(L"uk", 0) == 0) return {
            L"Скинути позицію",
            L"Показувати більше даних (CPU, GPU, пам'ять і температури)",
            L"Скорочувати назви метрик у віджеті",
            L"Непрозорість віджета:",
            L"Кут за замовч.:",
            L"Відступ:",
            L"Знизу праворуч",
            L"Знизу ліворуч",
            L"Зверху праворуч",
            L"Зверху ліворуч",
            L"Повертає віджет у вибраний кут зі стандартним відступом.",
            L"Миттєво показує або приховує віджет на робочому столі.",
            L"Розгортає або згортає додаткові метрики у віджеті.",
            L"Використовує короткі підписи у віджеті.",
            L"Змінює прозорість віджета у реальному часі (10%–100%).",
            L"Відкрити параметри метрик віджета (видимість, порядок, підписи, кольори міток і значень).",
            L"Задає кут за замовчуванням під час запуску або скидання позиції.",
            L"Задає відступ від країв екрана й панелі завдань (0,5–2,5 см)."
        };
        if (bcp.rfind(L"pl", 0) == 0) return {
            L"Przywróć pozycję",
            L"Pokaż więcej informacji (CPU, GPU, pamięć i temperatury)",
            L"Skracaj nazwy metryk na widżecie",
            L"Krycie widżetu:",
            L"Domyślny róg:",
            L"Margines:",
            L"Prawy dolny",
            L"Lewy dolny",
            L"Prawy górny",
            L"Lewy górny",
            L"Przenosi widżet do wybranego rogu ze standardowym marginesem.",
            L"Natychmiast pokazuje lub ukrywa widżet na pulpicie.",
            L"Rozwija lub zwija dodatkowe informacje na widżecie.",
            L"Używa krótkich etykiet na widżecie.",
            L"Płynnie reguluje przezroczystość widżetu (10%–100%).",
            L"Otwórz opcje metryk widżetu (widoczność, kolejność, teksty oraz kolory etykiety i wartości).",
            L"Określa domyślny róg przy starcie lub przywracaniu pozycji.",
            L"Określa odstęp od krawędzi ekranu i paska zadań (0,5–2,5 cm)."
        };
        if (bcp.rfind(L"tr", 0) == 0) return {
            L"Konumu Sıfırla",
            L"Daha fazla bilgi göster (CPU, GPU, bellek ve sıcaklıklar)",
            L"Widget üzerindeki metrik adlarını kısalt",
            L"Widget opaklığı:",
            L"Varsayılan köşe:",
            L"Boşluk:",
            L"Sağ alt",
            L"Sol alt",
            L"Sağ üst",
            L"Sol üst",
            L"Widget'ı seçilen köşeye varsayılan boşlukla taşır.",
            L"Masaüstü Widget'ını anında gösterir veya gizler.",
            L"Ek CPU, GPU, bellek ve sıcaklık bilgilerini açar veya kapatır.",
            L"Widget etiketlerinde kısa adlar kullanır.",
            L"Widget saydamlığını canlı olarak ayarlar (%10–%100).",
            L"Widget metrik seçeneklerini aç (görünürlük, sıra, etiketler, etiket ve değer renkleri).",
            L"Başlangıçta veya sıfırlamada kullanılacak köşeyi belirler.",
            L"Ekran kenarları ve görev çubuğu arasındaki boşluğu ayarlar (0,5–2,5 cm)."
        };
        if (bcp.rfind(L"hu", 0) == 0) return {
            L"Pozíció visszaállítása",
            L"Több adat megjelenítése (CPU, GPU, memória és hőmérséklet)",
            L"Metrikanevek rövidítése a widgeten",
            L"Widget átlátszósága:",
            L"Alap sarok:",
            L"Margó:",
            L"Jobb alsó",
            L"Bal alsó",
            L"Jobb felső",
            L"Bal felső",
            L"Visszahelyezi a widgetet a kiválasztott sarokba az alap margóval.",
            L"Azonnal megjeleníti vagy elrejti az asztali widgetet.",
            L"Kibontja vagy összecsukja az extra hardveradatokat a widgeten.",
            L"Rövid címkéket használ a widgeten.",
            L"Élőben szabályozza a Widget áttetszőségét (10%–100%).",
            L"Widget metrikabeállítások megnyitása (láthatóság, sorrend, szövegek, címke- és értékszínek).",
            L"Kiválasztja az indulási vagy visszaállítási sarkot.",
            L"Beállítja a távolságot a képernyő szélétől (0,5–2,5 cm)."
        };
        if (bcp.rfind(L"sl", 0) == 0) return {
            L"Ponastavi položaj",
            L"Prikaži več informacij (CPU, GPU, pomnilnik in temperature)",
            L"Skrajšaj imena meritev na gradniku",
            L"Prosojnost gradnika:",
            L"Privzeti kot:",
            L"Odmik:",
            L"Spodaj desno",
            L"Spodaj levo",
            L"Zgoraj desno",
            L"Zgoraj levo",
            L"Postavi gradnik v izbrani kot s privzetim odmikom.",
            L"Takoj prikaže ali skrije gradnik na namizju.",
            L"Razširi ali strne dodatne podatke na gradniku.",
            L"Uporablja kratke oznake na gradniku.",
            L"Sprotno prilagaja prosojnost gradnika (10%–100%).",
            L"Odpri možnosti meritev gradnika (vidnost, vrstni red, oznake ter barve oznak in vrednosti).",
            L"Določi privzeti kot ob zagonu ali ponastavitvi položaja.",
            L"Določi razmik med gradnikom in robovi zaslona (0,5–2,5 cm)."
        };
        if (bcp.rfind(L"he", 0) == 0) return {
            L"איפוס מיקום",
            L"הצג מידע נוסף (CPU, GPU, זיכרון וטמפרטורות)",
            L"קצר שמות מדדים בווידג'ט",
            L"שקיפות הווידג'ט:",
            L"פינה ברירת מחדל:",
            L"שוליים:",
            L"ימנית תחתונה",
            L"שמאלית תחתונה",
            L"ימנית עליונה",
            L"שמאלית עליונה",
            L"מחזיר את הווידג'ט לפינה ולשוליים שנבחרו.",
            L"מציג או מסתיר את הווידג'ט משולחן העבודה מיד.",
            L"מרחיב או מצמצם מדדי חומרה נוספים בווידג'ט.",
            L"משתמש בתוויות קצרות בווידג'ט.",
            L"מכוונן את שקיפות הווידג'ט בזמן אמת (10%–100%).",
            L"פתח את אפשרויות המדדים של הווידג'ט (נראות, סדר, תוויות וצבעי תווית וערך).",
            L"קובע את הפינה בעת הפעלה או איפוס מיקום.",
            L"קובע את המרחק משולי המסך ושורת המשימות (0.5–2.5 ס\"מ)."
        };
        if (bcp.rfind(L"vi", 0) == 0) return {
            L"Đặt lại vị trí",
            L"Hiển thị thêm thông tin (CPU, GPU, bộ nhớ & nhiệt độ)",
            L"Viết tắt tên chỉ số trên Widget",
            L"Độ mờ Widget:",
            L"Góc mặc định:",
            L"Lề:",
            L"Dưới phải",
            L"Dưới trái",
            L"Trên phải",
            L"Trên trái",
            L"Đưa Widget về góc và khoảng lề đã chọn.",
            L"Hiện hoặc ẩn Widget trên màn hình nền ngay lập tức.",
            L"Mở rộng hoặc thu gọn thông tin CPU, GPU, bộ nhớ và nhiệt độ.",
            L"Dùng nhãn ngắn gọn trên Widget.",
            L"Chỉnh độ trong suốt của Widget theo thời gian thực (10%–100%).",
            L"Mở tùy chọn chỉ số Widget (hiển thị, thứ tự, nhãn, màu nhãn và giá trị).",
            L"Chọn góc mặc định khi khởi động hoặc đặt lại vị trí.",
            L"Đặt khoảng cách giữa Widget và cạnh màn hình (0,5–2,5 cm)."
        };
        if (bcp.rfind(L"ja", 0) == 0) return {
            L"位置をリセット",
            L"詳細情報を表示（CPU・GPU・メモリ・温度）",
            L"ウィジェットの項目名を略称にする",
            L"ウィジェットの不透明度:",
            L"既定の隅:",
            L"余白:",
            L"右下",
            L"左下",
            L"右上",
            L"左上",
            L"指定した隅と余白にウィジェットを戻します。",
            L"デスクトップウィジェットの表示／非表示を切り替えます。",
            L"追加のCPU・GPU・メモリ・温度表示を展開／折りたたみします。",
            L"ウィジェット上のラベルを短縮表記にします。",
            L"ウィジェットの透明度をリアルタイムで調整します（10%–100%）。",
            L"ウィジェットの項目オプションを開く（表示、並び順、ラベル、ラベル色・値の色）。",
            L"起動時や位置リセット時に使用する隅を指定します。",
            L"画面端・タスクバーとの余白を指定します（0.5〜2.5 cm）。"
        };
        if (bcp.rfind(L"ko", 0) == 0) return {
            L"위치 초기화",
            L"추가 정보 표시 (CPU, GPU, 메모리 및 온도)",
            L"위젯 지표 이름 약어 사용",
            L"위젯 투명도:",
            L"기본 모서리:",
            L"여백:",
            L"오른쪽 아래",
            L"왼쪽 아래",
            L"오른쪽 위",
            L"왼쪽 위",
            L"선택한 모서리와 여백으로 위젯을 되돌립니다.",
            L"바탕 화면 위젯을 즉시 표시하거나 숨깁니다.",
            L"위젯의 추가 CPU, GPU, 메모리 및 온도 정보를 펼치거나 접습니다.",
            L"위젯 레이블에 짧은 약어를 사용합니다.",
            L"위젯 투명도를 실시간으로 조절합니다 (10%–100%).",
            L"위젯 지표 옵션을 엽니다(표시, 순서, 레이블, 레이블 및 값 색상).",
            L"시작 또는 위치 초기화 시 사용할 기본 모서리를 정합니다.",
            L"화면 가장자리 및 작업 표시줄과의 간격을 설정합니다 (0.5–2.5 cm)."
        };
        if (bcp == L"zh-CN") return {
            L"还原角落位置",
            L"显示更多信息（CPU、GPU、内存与温度）",
            L"缩写小组件指标名称",
            L"小组件不透明度:",
            L"默认角落:",
            L"边距:",
            L"右下角",
            L"左下角",
            L"右上角",
            L"左上角",
            L"以所选角落和边距复位小组件。",
            L"立即显示或隐藏桌面小组件。",
            L"展开或收起小组件上的额外硬件信息。",
            L"在小组件中使用简短标签。",
            L"实时调节小组件透明度（10%–100%）。",
            L"打开小组件指标选项（显示、顺序、自定义名称以及标签与数值颜色）。",
            L"选择启动或还原位置时的默认角落。",
            L"设置小组件与屏幕边缘/任务栏的间距（0.5–2.5 cm）。"
        };
        if (bcp == L"zh-TW") return {
            L"還原角落位置",
            L"顯示更多資訊（CPU、GPU、記憶體與溫度）",
            L"縮寫小工具指標名稱",
            L"小工具不透明度:",
            L"預設角落:",
            L"邊距:",
            L"右下角",
            L"左下角",
            L"右上角",
            L"左上角",
            L"以所選角落與邊距重設小工具。",
            L"立即顯示或隱藏桌面小工具。",
            L"展開或收合小工具上的額外硬體資訊。",
            L"在小工具中使用簡短標籤。",
            L"即時調整小工具透明度（10%–100%）。",
            L"開啟小工具指標選項（顯示、順序、自訂名稱以及標籤與數值色彩）。",
            L"選擇啟動或還原位置時的預設角落。",
            L"設定小工具與螢幕邊緣／工作列的間距（0.5–2.5 cm）。"
        };
        return {
            L"Reset Position",
            L"Show more info (CPU, GPU, memory, and temperatures)",
            L"Abbreviate metric names on Widget",
            L"Widget opacity:",
            L"Default corner:",
            L"Margin:",
            L"Bottom-right",
            L"Bottom-left",
            L"Top-right",
            L"Top-left",
            L"Snap the Widget back to the selected corner and margin.",
            L"Immediately show or hide the desktop Widget.",
            L"Expand or collapse extra CPU, GPU, memory, and temperature info.",
            L"Use compact abbreviated labels on the Widget.",
            L"Adjust Widget opacity in real time (10% to 100%).",
            L"Open desktop Widget metric options (visibility, order, custom labels, and label/value colors).",
            L"Choose the default corner used on startup or when resetting position.",
            L"Set the default spacing between the Widget and screen/taskbar edges (0.5 to 2.5 cm)."
        };
    }

    struct UpdateDlgTexts
    {
        const wchar_t* dlg_title;
        const wchar_t* status_available;
        const wchar_t* status_uptodate;
        const wchar_t* status_force_desc;
        const wchar_t* label_current_ver;
        const wchar_t* label_latest_ver;
        const wchar_t* label_target_dir;
        const wchar_t* label_notes;
        const wchar_t* chk_auto_close;
        const wchar_t* chk_force_reinstall;
        const wchar_t* btn_download_update;
        const wchar_t* btn_force_update;
        const wchar_t* btn_apply_now;
        const wchar_t* btn_open_github;
        const wchar_t* btn_open_extracted;
        const wchar_t* btn_cancel;
        const wchar_t* btn_close;
        const wchar_t* state_connecting;
        const wchar_t* state_downloading;
        const wchar_t* state_verifying;
        const wchar_t* state_extracting;
        const wchar_t* state_ready_close;
        const wchar_t* state_applying;
        const wchar_t* state_cancelled;
        const wchar_t* state_error;
        const wchar_t* err_no_zip;
        const wchar_t* err_hash;
        const wchar_t* err_extract;
        const wchar_t* err_exe_missing;
        const wchar_t* err_not_writable;
    };

    inline UpdateDlgTexts GetUpdateDlgTexts()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR") return {
            L"Atualização do MetricsMonitor",
            L"Nova versão disponível!",
            L"Você já está usando a versão mais recente.",
            L"Se algum arquivo estiver com problema, marque a opção acima para reinstalar por cima preservando seus dados.",
            L"Versão atual:",
            L"GitHub:",
            L"Pasta de destino:",
            L"Notas da versão:",
            L"Fechar o MetricsMonitor automaticamente para substituir os arquivos",
            L"Forçar atualização (reinstalar esta versão por cima dos arquivos atuais)",
            L"Baixar e Atualizar",
            L"Forçar Atualização",
            L"Fechar e Aplicar Agora",
            L"Abrir no GitHub",
            L"Abrir Pasta",
            L"Cancelar",
            L"Fechar",
            L"Conectando ao GitHub...",
            L"Baixando atualização...",
            L"Verificando integridade (SHA-256)...",
            L"Extraindo arquivos...",
            L"Download concluído! Clique em Fechar e Aplicar Agora para substituir os arquivos.",
            L"Fechando, substituindo arquivos e reiniciando...",
            L"Download cancelado.",
            L"Erro na atualização:",
            L"Nenhum pacote .zip encontrado neste lançamento.",
            L"Falha na verificação de integridade SHA-256.",
            L"Falha ao extrair o pacote baixado.",
            L"MetricsMonitor.exe não encontrado no pacote extraído.",
            L"A pasta de destino não permite gravação."
        };
        if (bcp == L"pt-PT") return {
            L"Atualização do MetricsMonitor",
            L"Nova versão disponível!",
            L"Já está a utilizar a versão mais recente.",
            L"Se algum ficheiro estiver danificado, marque a opção acima para reinstalar preservando os seus dados.",
            L"Versão atual:",
            L"GitHub:",
            L"Pasta de destino:",
            L"Notas da versão:",
            L"Fechar o MetricsMonitor automaticamente para substituir os ficheiros",
            L"Forçar atualização (reinstalar esta versão por cima dos ficheiros atuais)",
            L"Transferir e Atualizar",
            L"Forçar Atualização",
            L"Fechar e Aplicar Agora",
            L"Abrir no GitHub",
            L"Abrir Pasta",
            L"Cancelar",
            L"Fechar",
            L"A ligar ao GitHub...",
            L"A transferir atualização...",
            L"A verificar integridade (SHA-256)...",
            L"A extrair ficheiros...",
            L"Transferência concluída! Clique em Fechar e Aplicar Agora para substituir os ficheiros.",
            L"A fechar, substituir ficheiros e reiniciar...",
            L"Transferência cancelada.",
            L"Erro na atualização:",
            L"Nenhum pacote .zip encontrado neste lançamento.",
            L"Falha na verificação de integridade SHA-256.",
            L"Falha ao extrair o pacote transferido.",
            L"MetricsMonitor.exe não encontrado no pacote extraído.",
            L"A pasta de destino não permite escrita."
        };
        if (bcp.rfind(L"es", 0) == 0) return {
            L"Actualización de MetricsMonitor",
            L"¡Nueva versión disponible!",
            L"Ya estás usando la versión más reciente.",
            L"Si algún archivo falló, marca la opción para reinstalar encima conservando tus datos.",
            L"Versión actual:",
            L"GitHub:",
            L"Carpeta de destino:",
            L"Notas de la versión:",
            L"Cerrar MetricsMonitor automáticamente para reemplazar los archivos",
            L"Forzar actualización (reinstalar esta versión sobre los archivos actuales)",
            L"Descargar y Actualizar",
            L"Forzar Actualización",
            L"Cerrar y Aplicar Ahora",
            L"Abrir en GitHub",
            L"Abrir Carpeta",
            L"Cancelar",
            L"Cerrar",
            L"Conectando con GitHub...",
            L"Descargando actualización...",
            L"Verificando integridad (SHA-256)...",
            L"Extrayendo archivos...",
            L"¡Descarga completa! Pulsa Cerrar y Aplicar Ahora para reemplazar los archivos.",
            L"Cerrando, reemplazando archivos y reiniciando...",
            L"Descarga cancelada.",
            L"Error al actualizar:",
            L"No se encontró un paquete .zip en este lanzamiento.",
            L"Falló la verificación SHA-256.",
            L"Error al extraer el paquete descargado.",
            L"MetricsMonitor.exe no encontrado en el paquete.",
            L"La carpeta de destino no tiene permiso de escritura."
        };
        if (bcp.rfind(L"fr", 0) == 0) return {
            L"Mise à jour de MetricsMonitor",
            L"Nouvelle version disponible !",
            L"Vous utilisez déjà la dernière version.",
            L"En cas de fichier endommagé, cochez l'option pour réinstaller en conservant vos données.",
            L"Version actuelle :",
            L"GitHub :",
            L"Dossier cible :",
            L"Notes de version :",
            L"Fermer MetricsMonitor automatiquement pour remplacer les fichiers",
            L"Forcer la mise à jour (réinstaller par-dessus les fichiers actuels)",
            L"Télécharger et Mettre à jour",
            L"Forcer la mise à jour",
            L"Fermer et Appliquer",
            L"Ouvrir sur GitHub",
            L"Ouvrir le dossier",
            L"Annuler",
            L"Fermer",
            L"Connexion à GitHub...",
            L"Téléchargement...",
            L"Vérification SHA-256...",
            L"Extraction des fichiers...",
            L"Téléchargement terminé ! Cliquez sur Fermer et Appliquer.",
            L"Fermeture, remplacement et redémarrage...",
            L"Téléchargement annulé.",
            L"Erreur de mise à jour :",
            L"Aucune archive .zip trouvée dans cette version.",
            L"Échec de la vérification SHA-256.",
            L"Échec de l'extraction de l'archive.",
            L"MetricsMonitor.exe introuvable dans l'archive.",
            L"Le dossier cible n'est pas accessible en écriture."
        };
        if (bcp.rfind(L"de", 0) == 0) return {
            L"MetricsMonitor-Aktualisierung",
            L"Neue Version verfügbar!",
            L"Sie nutzen bereits die neueste Version.",
            L"Bei beschädigten Dateien können Sie unten die Neuinstallation unter Erhalt Ihrer Daten erzwingen.",
            L"Aktuelle Version:",
            L"GitHub:",
            L"Zielordner:",
            L"Versionshinweise:",
            L"MetricsMonitor automatisch schließen und Dateien ersetzen",
            L"Aktualisierung erzwingen (diese Version über aktuelle Dateien installieren)",
            L"Herunterladen & Aktualisieren",
            L"Aktualisierung erzwingen",
            L"Schließen & Jetzt anwenden",
            L"Auf GitHub öffnen",
            L"Ordner öffnen",
            L"Abbrechen",
            L"Schließen",
            L"Verbindung zu GitHub...",
            L"Wird heruntergeladen...",
            L"SHA-256 wird geprüft...",
            L"Dateien werden entpackt...",
            L"Download abgeschlossen! Klicken Sie auf Schließen & Jetzt anwenden.",
            L"Wird geschlossen, ersetzt und neu gestartet...",
            L"Download abgebrochen.",
            L"Aktualisierungsfehler:",
            L"Kein .zip-Paket in diesem Release gefunden.",
            L"SHA-256-Prüfung fehlgeschlagen.",
            L"Entpacken fehlgeschlagen.",
            L"MetricsMonitor.exe im Paket nicht gefunden.",
            L"Zielordner ist schreibgeschützt."
        };
        if (bcp.rfind(L"it", 0) == 0) return {
            L"Aggiornamento MetricsMonitor",
            L"Nuova versione disponibile!",
            L"Stai già usando la versione più recente.",
            L"Se un file risulta danneggiato, seleziona l'opzione per reinstallare mantenendo i dati.",
            L"Versione attuale:",
            L"GitHub:",
            L"Cartella di destinazione:",
            L"Note di rilascio:",
            L"Chiudi MetricsMonitor automaticamente per sostituire i file e riavviare",
            L"Forza aggiornamento (reinstalla sopra i file attuali)",
            L"Scarica e Aggiorna",
            L"Forza Aggiornamento",
            L"Chiudi e Applica Ora",
            L"Apri su GitHub",
            L"Apri Cartella",
            L"Annulla",
            L"Chiudi",
            L"Connessione a GitHub...",
            L"Download in corso...",
            L"Verifica integrità (SHA-256)...",
            L"Estrazione file...",
            L"Download completato! Clicca su Chiudi e Applica Ora.",
            L"Chiusura, sostituzione file e riavvio...",
            L"Download annullato.",
            L"Errore aggiornamento:",
            L"Nessun pacchetto .zip trovato in questa release.",
            L"Verifica SHA-256 non riuscita.",
            L"Estrazione non riuscita.",
            L"MetricsMonitor.exe non trovato nel pacchetto.",
            L"Cartella di destinazione non scrivibile."
        };
        if (bcp.rfind(L"nl", 0) == 0) return {
            L"MetricsMonitor-update",
            L"Nieuwe versie beschikbaar!",
            L"U gebruikt al de nieuwste versie.",
            L"Bij beschadigde bestanden kunt u hieronder geforceerd herinstalleren met behoud van gegevens.",
            L"Huidige versie:",
            L"GitHub:",
            L"Doelmap:",
            L"Releaseopmerkingen:",
            L"MetricsMonitor automatisch sluiten, bestanden vervangen en herstarten",
            L"Update forceren (deze versie over huidige bestanden installeren)",
            L"Downloaden en Bijwerken",
            L"Update Forceren",
            L"Sluiten en Nu Toepassen",
            L"Openen op GitHub",
            L"Map openen",
            L"Annuleren",
            L"Sluiten",
            L"Verbinden met GitHub...",
            L"Downloaden...",
            L"SHA-256 controleren...",
            L"Bestanden uitpakken...",
            L"Download voltooid! Klik op Sluiten en Nu Toepassen.",
            L"Sluiten, vervangen en herstarten...",
            L"Download geannuleerd.",
            L"Updatefout:",
            L"Geen .zip-pakket gevonden in deze release.",
            L"SHA-256-controle mislukt.",
            L"Uitpakken mislukt.",
            L"MetricsMonitor.exe niet gevonden in pakket.",
            L"Doelmap is niet schrijfbaar."
        };
        if (bcp.rfind(L"ru", 0) == 0) return {
            L"Обновление MetricsMonitor",
            L"Доступна новая версия!",
            L"У вас уже установлена последняя версия.",
            L"Если файлы повреждены, включите переустановку поверх текущей папки с сохранением настроек.",
            L"Текущая версия:",
            L"GitHub:",
            L"Папка назначения:",
            L"Примечания к выпуску:",
            L"Автоматически закрыть MetricsMonitor, заменить файлы и перезапустить",
            L"Принудительное обновление (переустановить поверх текущих файлов)",
            L"Скачать и обновить",
            L"Принудительно обновить",
            L"Закрыть и применить",
            L"Открыть на GitHub",
            L"Открыть папку",
            L"Отмена",
            L"Закрыть",
            L"Подключение к GitHub...",
            L"Загрузка обновления...",
            L"Проверка SHA-256...",
            L"Распаковка файлов...",
            L"Загрузка завершена! Нажмите Закрыть и применить.",
            L"Закрытие, замена файлов и перезапуск...",
            L"Загрузка отменена.",
            L"Ошибка обновления:",
            L"В выпуске не найден архив .zip.",
            L"Ошибка проверки SHA-256.",
            L"Не удалось распаковать архив.",
            L"MetricsMonitor.exe не найден в архиве.",
            L"Нет прав на запись в папку назначения."
        };
        if (bcp.rfind(L"uk", 0) == 0) return {
            L"Оновлення MetricsMonitor",
            L"Доступна нова версія!",
            L"У вас уже встановлена остання версія.",
            L"Якщо файли пошкоджено, увімкніть перевстановлення поверх поточної теки зі збереженням даних.",
            L"Поточна версія:",
            L"GitHub:",
            L"Тека призначення:",
            L"Примітки до випуску:",
            L"Автоматично закрити MetricsMonitor, замінити файли й перезапустити",
            L"Примусове оновлення (перевстановити поверх поточних файлів)",
            L"Завантажити та оновити",
            L"Примусово оновити",
            L"Закрити й застосувати",
            L"Відкрити на GitHub",
            L"Відкрити теку",
            L"Скасувати",
            L"Закрити",
            L"Підключення до GitHub...",
            L"Завантаження оновлення...",
            L"Перевірка SHA-256...",
            L"Розпакування файлів...",
            L"Завантажено! Натисніть Закрити й застосувати.",
            L"Закриття, заміна файлів і перезапуск...",
            L"Завантаження скасовано.",
            L"Помилка оновлення:",
            L"У випуску не знайдено архів .zip.",
            L"Помилка перевірки SHA-256.",
            L"Не вдалося розпакувати архів.",
            L"MetricsMonitor.exe не знайдено в архіві.",
            L"Тека призначення недоступна для запису."
        };
        if (bcp.rfind(L"pl", 0) == 0) return {
            L"Aktualizacja MetricsMonitor",
            L"Dostępna nowa wersja!",
            L"Używasz już najnowszej wersji.",
            L"W razie problemów z plikami zaznacz opcję poniżej, aby przeinstalować z zachowaniem danych.",
            L"Obecna wersja:",
            L"GitHub:",
            L"Folder docelowy:",
            L"Informacje o wydaniu:",
            L"Automatycznie zamknij MetricsMonitor, podmień pliki i uruchom ponownie",
            L"Wymuś aktualizację (zainstaluj tę wersję na obecnych plikach)",
            L"Pobierz i zaktualizuj",
            L"Wymuś aktualizację",
            L"Zamknij i zastosuj",
            L"Otwórz na GitHub",
            L"Otwórz folder",
            L"Anuluj",
            L"Zamknij",
            L"Łączenie z GitHub...",
            L"Pobieranie aktualizacji...",
            L"Weryfikacja SHA-256...",
            L"Rozpakowywanie plików...",
            L"Pobrano! Kliknij Zamknij i zastosuj.",
            L"Zamykanie, podmiana plików i restart...",
            L"Pobieranie anulowane.",
            L"Błąd aktualizacji:",
            L"Nie znaleziono paczki .zip w tym wydaniu.",
            L"Błąd weryfikacji SHA-256.",
            L"Nie udało się rozpakować archiwum.",
            L"Brak MetricsMonitor.exe w paczce.",
            L"Folder docelowy jest tylko do odczytu."
        };
        if (bcp.rfind(L"tr", 0) == 0) return {
            L"MetricsMonitor Güncellemesi",
            L"Yeni sürüm mevcut!",
            L"Zaten en güncel sürümü kullanıyorsunuz.",
            L"Dosyalar bozulduysa verilerinizi koruyarak üzerine yeniden kurulumu zorlayabilirsiniz.",
            L"Mevcut sürüm:",
            L"GitHub:",
            L"Hedef klasör:",
            L"Sürüm notları:",
            L"Dosyaları değiştirmek ve yeniden başlatmak için MetricsMonitor'u otomatik kapat",
            L"Güncellemeyi zorla (mevcut dosyaların üzerine yeniden kur)",
            L"İndir ve Güncelle",
            L"Güncellemeyi Zorla",
            L"Kapat ve Şimdi Uygula",
            L"GitHub'da Aç",
            L"Klasörü Aç",
            L"İptal",
            L"Kapat",
            L"GitHub'a bağlanılıyor...",
            L"Güncelleme indiriliyor...",
            L"SHA-256 doğrulanıyor...",
            L"Dosyalar çıkarılıyor...",
            L"İndirme tamamlandı! Kapat ve Şimdi Uygula düğmesine tıklayın.",
            L"Kapatılıyor, dosyalar değiştiriliyor ve yeniden başlatılıyor...",
            L"İndirme iptal edildi.",
            L"Güncelleme hatası:",
            L"Bu sürümde .zip paketi bulunamadı.",
            L"SHA-256 doğrulaması başarısız.",
            L"Arşiv çıkarılamadı.",
            L"Pakette MetricsMonitor.exe bulunamadı.",
            L"Hedef klasöre yazılamıyor."
        };
        if (bcp.rfind(L"hu", 0) == 0) return {
            L"MetricsMonitor frissítés",
            L"Új verzió érhető el!",
            L"Már a legfrissebb verziót használja.",
            L"Sérült fájlok esetén az adatok megtartásával felülírva újratelepítheti.",
            L"Jelenlegi verzió:",
            L"GitHub:",
            L"Célmappa:",
            L"Kiadási megjegyzések:",
            L"A MetricsMonitor automatikus bezárása, fájlok cseréje és újraindítás",
            L"Frissítés kényszerítése (újratelepítés a jelenlegi fájlokra)",
            L"Letöltés és frissítés",
            L"Frissítés kényszerítése",
            L"Bezárás és alkalmazás",
            L"Megnyitás GitHubon",
            L"Mappa megnyitása",
            L"Mégse",
            L"Bezárás",
            L"Kapcsolódás a GitHubhoz...",
            L"Letöltés...",
            L"SHA-256 ellenőrzése...",
            L"Fájlok kibontása...",
            L"Letöltés kész! Kattintson a Bezárás és alkalmazás gombra.",
            L"Bezárás, csere és újraindítás...",
            L"Letöltés megszakítva.",
            L"Frissítési hiba:",
            L"Nem található .zip csomag ehhez a kiadáshoz.",
            L"Sikertelen SHA-256 ellenőrzés.",
            L"Nem sikerült kibontani az archívumot.",
            L"A MetricsMonitor.exe hiányzik a csomagból.",
            L"A célmappa nem írható."
        };
        if (bcp.rfind(L"sl", 0) == 0) return {
            L"Posodobitev MetricsMonitor",
            L"Na voljo je nova različica!",
            L"Že uporabljate najnovejšo različico.",
            L"Če so datoteke poškodovane, lahko spodaj vsilite ponovno namestitev z ohranitvijo podatkov.",
            L"Trenutna različica:",
            L"GitHub:",
            L"Ciljna mapa:",
            L"Opombe ob izdaji:",
            L"Samodejno zapri MetricsMonitor, zamenjaj datoteke in znova zaženi",
            L"Prisili posodobitev (ponovno namesti čez trenutne datoteke)",
            L"Prenesi in posodobi",
            L"Prisili posodobitev",
            L"Zapri in uveljavi",
            L"Odpri na GitHubu",
            L"Odpri mapo",
            L"Prekliči",
            L"Zapri",
            L"Povezovanje z GitHubom...",
            L"Prenašanje posodobitve...",
            L"Preverjanje SHA-256...",
            L"Razširjanje datotek...",
            L"Prenos končan! Kliknite Zapri in uveljavi.",
            L"Zapiranje, zamenjava in ponovni zagon...",
            L"Prenos preklican.",
            L"Napaka pri posodobitvi:",
            L"V tej izdaji ni paketa .zip.",
            L"Preverjanje SHA-256 ni uspelo.",
            L"Razširjanje paketa ni uspelo.",
            L"MetricsMonitor.exe ni v paketu.",
            L"Ciljna mapa ni zapisljiva."
        };
        if (bcp.rfind(L"he", 0) == 0) return {
            L"עדכון MetricsMonitor",
            L"גרסה חדשה זמינה!",
            L"אתה כבר משתמש בגרסה העדכנית ביותר.",
            L"אם קבצים נפגעו, סמן למטה כדי להתקין מחדש תוך שמירת הנתונים שלך.",
            L"גרסה נוכחית:",
            L"GitHub:",
            L"תיקיית יעד:",
            L"הערות גרסה:",
            L"סגור את MetricsMonitor אוטומטית כדי להחליף קבצים ולהפעיל מחדש",
            L"כפה עדכון (התקן מחדש מעל הקבצים הנוכחיים)",
            L"הורד ועדכן",
            L"כפה עדכון",
            L"סגור והחל עכשיו",
            L"פתח ב-GitHub",
            L"פתח תיקייה",
            L"ביטול",
            L"סגור",
            L"מתחבר ל-GitHub...",
            L"מוריד עדכון...",
            L"בודק שלמות (SHA-256)...",
            L"מחלץ קבצים...",
            L"ההורדה הושלמה! לחץ על סגור והחל עכשיו.",
            L"סוגר, מחליף קבצים ומפעיל מחדש...",
            L"ההורדה בוטלה.",
            L"שגיאת עדכון:",
            L"לא נמצאה חבילת .zip במהדורה זו.",
            L"אימות SHA-256 נכשל.",
            L"חילוץ הארכיון נכשל.",
            L"MetricsMonitor.exe לא נמצא בחבילה.",
            L"אין הרשאת כתיבה לתיקיית היעד."
        };
        if (bcp.rfind(L"vi", 0) == 0) return {
            L"Cập nhật MetricsMonitor",
            L"Đã có phiên bản mới!",
            L"Bạn đang dùng phiên bản mới nhất.",
            L"Nếu tệp bị lỗi, hãy chọn bên dưới để cài đè mà vẫn giữ nguyên dữ liệu.",
            L"Phiên bản hiện tại:",
            L"GitHub:",
            L"Thư mục đích:",
            L"Ghi chú phát hành:",
            L"Tự động đóng MetricsMonitor để thay tệp và khởi động lại",
            L"Bắt buộc cập nhật (cài lại đè lên tệp hiện tại)",
            L"Tải & Cập nhật",
            L"Bắt buộc cập nhật",
            L"Đóng & Áp dụng ngay",
            L"Mở trên GitHub",
            L"Mở thư mục",
            L"Hủy",
            L"Đóng",
            L"Đang kết nối GitHub...",
            L"Đang tải bản cập nhật...",
            L"Đang kiểm tra SHA-256...",
            L"Đang giải nén tệp...",
            L"Tải xong! Nhấn Đóng & Áp dụng ngay.",
            L"Đang đóng, thay tệp và khởi động lại...",
            L"Đã hủy tải xuống.",
            L"Lỗi cập nhật:",
            L"Không tìm thấy gói .zip trong bản phát hành này.",
            L"Kiểm tra SHA-256 thất bại.",
            L"Giải nén gói thất bại.",
            L"Không tìm thấy MetricsMonitor.exe trong gói.",
            L"Thư mục đích không có quyền ghi."
        };
        if (bcp.rfind(L"ja", 0) == 0) return {
            L"MetricsMonitor の更新",
            L"新しいバージョンがあります！",
            L"最新バージョンを使用中です。",
            L"ファイルが破損している場合は、下のオプションで設定を保ったまま上書き再インストールできます。",
            L"現在:",
            L"GitHub:",
            L"インストール先:",
            L"リリースノート:",
            L"自動で MetricsMonitor を終了し、ファイルを置き換えて再起動する",
            L"強制更新（現在のファイルに上書きして再インストール）",
            L"ダウンロードして更新",
            L"強制更新",
            L"終了して今すぐ適用",
            L"GitHub で開く",
            L"フォルダを開く",
            L"キャンセル",
            L"閉じる",
            L"GitHub に接続中...",
            L"更新をダウンロード中...",
            L"SHA-256 を検証中...",
            L"ファイルを展開中...",
            L"ダウンロード完了！「終了して今すぐ適用」をクリックしてください。",
            L"終了してファイルを置き換えています...",
            L"ダウンロードをキャンセルしました。",
            L"更新エラー:",
            L"このリリースに .zip パッケージがありません。",
            L"SHA-256 検証に失敗しました。",
            L"アーカイブの展開に失敗しました。",
            L"展開フォルダに MetricsMonitor.exe が見つかりません。",
            L"インストール先に書き込めません。"
        };
        if (bcp.rfind(L"ko", 0) == 0) return {
            L"MetricsMonitor 업데이트",
            L"새 버전이 있습니다!",
            L"최신 버전을 사용 중입니다.",
            L"파일이 손상된 경우 아래 옵션을 선택해 데이터를 유지하며 덮어쓰기 재설치할 수 있습니다.",
            L"현재 버전:",
            L"GitHub:",
            L"대상 폴더:",
            L"릴리스 노트:",
            L"파일 교체 및 재시작을 위해 MetricsMonitor 자동 종료",
            L"강제 업데이트 (현재 파일 위에 다시 설치)",
            L"다운로드 및 업데이트",
            L"강제 업데이트",
            L"종료 및 지금 적용",
            L"GitHub에서 열기",
            L"폴더 열기",
            L"취소",
            L"닫기",
            L"GitHub 연결 중...",
            L"업데이트 다운로드 중...",
            L"SHA-256 확인 중...",
            L"압축 해제 중...",
            L"다운로드 완료! 종료 및 지금 적용을 클릭하세요.",
            L"종료, 파일 교체 및 재시작 중...",
            L"다운로드가 취소되었습니다.",
            L"업데이트 오류:",
            L"이 릴리스에 .zip 파일이 없습니다.",
            L"SHA-256 확인에 실패했습니다.",
            L"압축 해제에 실패했습니다.",
            L"패키지에서 MetricsMonitor.exe를 찾을 수 없습니다.",
            L"대상 폴더에 쓸 수 없습니다."
        };
        if (bcp == L"zh-CN") return {
            L"MetricsMonitor 更新",
            L"发现新版本！",
            L"当前已是最新版本。",
            L"如果程序文件损坏，可勾选下方选项保留数据并覆盖重装。",
            L"当前版本:",
            L"GitHub:",
            L"目标文件夹:",
            L"更新日志:",
            L"自动关闭 MetricsMonitor 以替换文件并重新启动",
            L"强制更新（覆盖当前文件重新安装此版本）",
            L"下载并更新",
            L"强制更新",
            L"关闭并立即应用",
            L"在 GitHub 打开",
            L"打开文件夹",
            L"取消",
            L"关闭",
            L"正在连接 GitHub...",
            L"正在下载更新...",
            L"正在校验 SHA-256...",
            L"正在解压文件...",
            L"下载完成！点击“关闭并立即应用”替换文件。",
            L"正在关闭、替换文件并重启...",
            L"下载已取消。",
            L"更新错误:",
            L"此发行版中未找到 .zip 安装包。",
            L"SHA-256 完整性校验失败。",
            L"解压更新包失败。",
            L"解压目录中未找到 MetricsMonitor.exe。",
            L"目标文件夹没有写入权限。"
        };
        if (bcp == L"zh-TW") return {
            L"MetricsMonitor 更新",
            L"發現新版本！",
            L"目前已是最新版本。",
            L"若程式檔案損毀，可勾選下方選項保留資料並覆蓋重裝。",
            L"目前版本:",
            L"GitHub:",
            L"目標資料夾:",
            L"更新日誌:",
            L"自動關閉 MetricsMonitor 以取代檔案並重新啟動",
            L"強制更新（覆蓋目前檔案重新安裝此版本）",
            L"下載並更新",
            L"強制更新",
            L"關閉並立即套用",
            L"在 GitHub 開啟",
            L"開啟資料夾",
            L"取消",
            L"關閉",
            L"正在連線 GitHub...",
            L"正在下載更新...",
            L"正在驗證 SHA-256...",
            L"正在解壓縮檔案...",
            L"下載完成！點擊「關閉並立即套用」取代檔案。",
            L"正在關閉、取代檔案並重啟...",
            L"下載已取消。",
            L"更新錯誤:",
            L"此發行版本未找到 .zip 壓縮包。",
            L"SHA-256 完整性驗證失敗。",
            L"解壓縮更新包失敗。",
            L"解壓縮目錄中未找到 MetricsMonitor.exe。",
            L"目標資料夾沒有寫入權限。"
        };
        return {
            L"MetricsMonitor Update",
            L"A new version is available!",
            L"You are already using the latest version.",
            L"If a file is damaged or misbehaving, check the option below to reinstall over the current folder while keeping your data.",
            L"Current version:",
            L"GitHub:",
            L"Target folder:",
            L"Release notes:",
            L"Close MetricsMonitor automatically to replace files",
            L"Force update (reinstall this version over the current files)",
            L"Download & Update",
            L"Force Update",
            L"Close & Apply Now",
            L"Open on GitHub",
            L"Open Folder",
            L"Cancel",
            L"Close",
            L"Connecting to GitHub...",
            L"Downloading update...",
            L"Verifying integrity (SHA-256)...",
            L"Extracting files...",
            L"Download complete! Click Close & Apply Now to replace the files.",
            L"Closing, replacing files, and restarting...",
            L"Download cancelled.",
            L"Update error:",
            L"No .zip package was found in this release.",
            L"SHA-256 integrity verification failed.",
            L"Failed to extract the downloaded archive.",
            L"MetricsMonitor.exe was not found in the extracted package.",
            L"The target folder is not writable."
        };
    }

    // Singular centered quick tips displayed below the tight list area in all 6 metric dialogs (21 languages)
    inline const wchar_t* GetMetricDisplayedTip()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR") return L"Dica: Dê dois cliques no nome do item, aperte na caixa de seleção ou clique no nome e pressione Enter para marcar ou desmarcar.";
        if (bcp == L"pt-PT") return L"Dica: Faça duplo clique no nome do item, clique na caixa de seleção ou clique no nome e prima Enter para marcar ou desmarcar.";
        if (bcp.rfind(L"es", 0) == 0) return L"Consejo: Haz doble clic en el nombre del elemento, pulsa la casilla o haz clic en el nombre y pulsa Enter para marcar o desmarcar.";
        if (bcp.rfind(L"fr", 0) == 0) return L"Astuce : Double-cliquez sur le nom de l'élément, cliquez sur la case ou cliquez sur le nom et appuyez sur Entrée pour cocher ou décocher.";
        if (bcp.rfind(L"de", 0) == 0) return L"Tipp: Doppelklicken Sie auf den Elementnamen, klicken Sie auf das Kontrollkästchen oder wählen Sie den Namen und drücken Sie Eingabe.";
        if (bcp.rfind(L"it", 0) == 0) return L"Suggerimento: Fai doppio clic sul nome della voce, clic sulla casella oppure seleziona il nome e premi Invio per attivare o disattivare.";
        if (bcp.rfind(L"nl", 0) == 0) return L"Tip: Dubbelklik op de itemnaam, klik op het selectievakje of klik op de naam en druk op Enter om in of uit te schakelen.";
        if (bcp.rfind(L"ru", 0) == 0) return L"Совет: Дважды щёлкните по имени, нажмите на флажок или выберите имя и нажмите Enter для включения или отключения.";
        if (bcp.rfind(L"uk", 0) == 0) return L"Порада: Двічі клацніть по назві, натисніть на прапорець або виберіть назву й натисніть Enter, щоб увімкнути або вимкнути.";
        if (bcp.rfind(L"pl", 0) == 0) return L"Wskazówka: Kliknij dwukrotnie nazwę, zaznacz pole wyboru lub kliknij nazwę i naciśnij Enter, aby przełączyć.";
        if (bcp.rfind(L"tr", 0) == 0) return L"İpucu: Seçmek veya kaldırmak için öğe adına çift tıklayın, onay kutusuna tıklayın veya ada tıklayıp Enter'a basın.";
        if (bcp.rfind(L"hu", 0) == 0) return L"Tipp: A be- vagy kikapcsoláshoz kattintson duplán a névre, a jelölőnégyzetre, vagy válassza ki a nevet és nyomjon Enter-t.";
        if (bcp.rfind(L"sl", 0) == 0) return L"Nasvet: Dvokliknite ime elementa, kliknite potrditveno polje ali kliknite ime in pritisnite Enter za vklop ali izklop.";
        if (bcp.rfind(L"he", 0) == 0) return L"טיפ: לחץ לחיצה כפולה על שם הפריט, לחץ על תיבת הסימון או לחץ על השם והקש Enter כדי לסמן או לבטל.";
        if (bcp.rfind(L"vi", 0) == 0) return L"Mẹo: Nhấp đúp vào tên mục, nhấp vào hộp kiểm hoặc chọn tên rồi nhấn Enter để bật hoặc tắt.";
        if (bcp.rfind(L"ja", 0) == 0) return L"ヒント: 項目名をダブルクリック、チェックボックスをクリック、または名前を選択して Enter を押すと切り替えできます。";
        if (bcp.rfind(L"ko", 0) == 0) return L"팁: 항목 이름을 두 번 클릭하거나 확인란을 클릭하거나 이름을 선택하고 Enter를 눌러 표시 여부를 전환하세요.";
        if (bcp == L"zh-CN") return L"提示：双击项目名称、点击复选框，或单击名称后按 Enter 即可勾选或取消勾选。";
        if (bcp == L"zh-TW") return L"提示：雙擊項目名稱、點擊核取方塊，或單擊名稱後按 Enter 即可勾選或取消勾選。";
        return L"Tip: Double-click the item name, click the checkbox, or click the name and press Enter to check or uncheck it.";
    }

    inline const wchar_t* GetMetricTextsTip()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR") return L"Dica: Dê dois cliques no valor (ou pressione F2) para renomear; use Alt+Seta ou os botões para reordenar.";
        if (bcp == L"pt-PT") return L"Dica: Faça duplo clique no valor (ou prima F2) para renomear; use Alt+Seta ou os botões para reordenar.";
        if (bcp.rfind(L"es", 0) == 0) return L"Consejo: Haz doble clic en el valor (o pulsa F2) para renombrar; usa Alt+Flecha o los botones para reordenar.";
        if (bcp.rfind(L"fr", 0) == 0) return L"Astuce : Double-cliquez sur la valeur (ou appuyez sur F2) pour renommer ; utilisez Alt+Flèche ou les boutons pour réorganiser.";
        if (bcp.rfind(L"de", 0) == 0) return L"Tipp: Doppelklicken Sie auf den Wert (oder F2) zum Umbenennen; Alt+Pfeil oder die Schaltflächen ordnen Elemente neu an.";
        if (bcp.rfind(L"it", 0) == 0) return L"Suggerimento: Fai doppio clic sul valore (o premi F2) per rinominare; usa Alt+Freccia o i pulsanti per riordinare.";
        if (bcp.rfind(L"nl", 0) == 0) return L"Tip: Dubbelklik op de waarde (of druk op F2) om te hernoemen; gebruik Alt+Pijl of de knoppen om te herschikken.";
        if (bcp.rfind(L"ru", 0) == 0) return L"Совет: Дважды щёлкните по значению (или F2) для переименования; Alt+Стрелка или кнопки меняют порядок.";
        if (bcp.rfind(L"uk", 0) == 0) return L"Порада: Двічі клацніть по значенню (або F2) для перейменування; Alt+Стрілка або кнопки змінюють порядок.";
        if (bcp.rfind(L"pl", 0) == 0) return L"Wskazówka: Kliknij dwukrotnie wartość (lub F2), aby zmienić nazwę; użyj Alt+Strzałka lub przycisków do zmiany kolejności.";
        if (bcp.rfind(L"tr", 0) == 0) return L"İpucu: Yeniden adlandırmak için değere çift tıklayın (veya F2); sıralamak için Alt+Ok veya düğmeleri kullanın.";
        if (bcp.rfind(L"hu", 0) == 0) return L"Tipp: Az átnevezéshez kattintson duplán az értékre (vagy F2); az átrendezéshez használja az Alt+Nyíl vagy a gombokat.";
        if (bcp.rfind(L"sl", 0) == 0) return L"Nasvet: Dvokliknite vrednost (ali F2) za preimenovanje; uporabite Alt+Puščica ali gumbe za prerazporeditev.";
        if (bcp.rfind(L"he", 0) == 0) return L"טיפ: לחץ לחיצה כפולה על הערך (או F2) לשינוי שם; השתמש ב-Alt+חץ או בכפתורים לשינוי הסדר.";
        if (bcp.rfind(L"vi", 0) == 0) return L"Mẹo: Nhấp đúp vào giá trị (hoặc nhấn F2) để đổi tên; dùng Alt+Mũi tên hoặc các nút để sắp xếp lại.";
        if (bcp.rfind(L"ja", 0) == 0) return L"ヒント: 値をダブルクリック（または F2）で名前を変更し、Alt+矢印キーまたはボタンで並べ替えできます。";
        if (bcp.rfind(L"ko", 0) == 0) return L"팁: 값을 두 번 클릭하거나 F2를 눌러 이름을 변경하고, Alt+화살표 키 또는 버튼으로 순서를 바꾸세요.";
        if (bcp == L"zh-CN") return L"提示：双击数值（或按 F2）即可重命名；使用 Alt+方向键或上下按钮可调整顺序。";
        if (bcp == L"zh-TW") return L"提示：雙擊數值（或按 F2）即可重新命名；使用 Alt+方向鍵或上下按鈕可調整順序。";
        return L"Tip: Double-click a value (or press F2) to rename it; use Alt+Arrow keys or the buttons to reorder.";
    }

    inline const wchar_t* GetMetricColorsTip()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR") return L"Dica: Clique em uma cor para alterar cada item individualmente (passe o mouse para pré-visualizar em tempo real).";
        if (bcp == L"pt-PT") return L"Dica: Clique numa cor para alterar cada item individualmente (passe o rato para pré-visualizar em tempo real).";
        if (bcp.rfind(L"es", 0) == 0) return L"Consejo: Haz clic en un color para cambiar cada elemento individualmente (pasa el cursor para previsualizar en tiempo real).";
        if (bcp.rfind(L"fr", 0) == 0) return L"Astuce : Cliquez sur une couleur pour modifier chaque élément individuellement (survolez pour un aperçu en direct).";
        if (bcp.rfind(L"de", 0) == 0) return L"Tipp: Klicken Sie auf eine Farbe, um jedes Element einzeln zu ändern (Darüberfahren zeigt eine Live-Vorschau).";
        if (bcp.rfind(L"it", 0) == 0) return L"Suggerimento: Fai clic su un colore per modificare ogni voce singolarmente (passa il mouse per l'anteprima in tempo reale).";
        if (bcp.rfind(L"nl", 0) == 0) return L"Tip: Klik op een kleur om elk item afzonderlijk te wijzigen (beweeg de muis erover voor een live voorbeeld).";
        if (bcp.rfind(L"ru", 0) == 0) return L"Совет: Нажмите на цвет, чтобы изменить каждый элемент отдельно (наведите курсор для предпросмотра).";
        if (bcp.rfind(L"uk", 0) == 0) return L"Порада: Натисніть на колір, щоб змінити кожен елемент окремо (наведіть курсор для попереднього перегляду).";
        if (bcp.rfind(L"pl", 0) == 0) return L"Wskazówka: Kliknij kolor, aby zmienić każdy element osobno (najedź kursorem, aby zobaczyć podgląd na żywo).";
        if (bcp.rfind(L"tr", 0) == 0) return L"İpucu: Her öğeyi ayrı ayrı değiştirmek için bir renge tıklayın (canlı önizleme için üzerine gelin).";
        if (bcp.rfind(L"hu", 0) == 0) return L"Tipp: Kattintson egy színre az egyes elemek egyedi módosításához (élő előnézethez vigye fölé az egeret).";
        if (bcp.rfind(L"sl", 0) == 0) return L"Nasvet: Kliknite barvo za posamično spremembo vsakega elementa (za predogled v živo se pomaknite nad barvo).";
        if (bcp.rfind(L"he", 0) == 0) return L"טיפ: לחץ על צבע כדי לשנות כל פריט בנפרד (רחף עם העכבר לתצוגה מקדימה בזמן אמת).";
        if (bcp.rfind(L"vi", 0) == 0) return L"Mẹo: Nhấp vào màu để thay đổi từng mục riêng lẻ (di chuột để xem trước trực tiếp).";
        if (bcp.rfind(L"ja", 0) == 0) return L"ヒント: 色をクリックして各項目を個別に変更できます（ホバーするとリアルタイムでプレビューされます）。";
        if (bcp.rfind(L"ko", 0) == 0) return L"팁: 색상을 클릭하여 각 항목을 개별적으로 변경하세요(마우스를 올리면 실시간으로 미리 볼 수 있습니다).";
        if (bcp == L"zh-CN") return L"提示：点击颜色可单独修改每一项（悬停可实时预览）。";
        if (bcp == L"zh-TW") return L"提示：點擊顏色可單獨修改每一項（滑鼠懸停可即時預覽）。";
        return L"Tip: Click a color to change each item individually (hover to preview live).";
    }

    inline const wchar_t* GetMetricCompanionPulseTip()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR") return L"Dica: Ao clicar em uma cor (rótulo ou valor), o painel aberto pisca 3 vezes\na cor do par vizinho para referência.";
        if (bcp == L"pt-PT") return L"Dica: Ao clicar numa cor (rótulo ou valor), o painel aberto pisca 3 vezes\na cor do par vizinho para referência.";
        if (bcp.rfind(L"es", 0) == 0) return L"Consejo: Al hacer clic en un color (etiqueta o valor), el panel parpadea 3 veces\ncon el color del par vecino como referencia.";
        if (bcp.rfind(L"fr", 0) == 0) return L"Astuce : En cliquant sur une couleur (libellé ou valeur), le panneau fait clignoter 3 fois\nla couleur voisine comme repère.";
        if (bcp.rfind(L"de", 0) == 0) return L"Tipp: Beim Klick auf eine Farbe (Beschriftung oder Wert) blinkt im Panel 3-mal\ndie Nachbarfarbe als Referenz.";
        if (bcp.rfind(L"it", 0) == 0) return L"Suggerimento: Facendo clic su un colore (etichetta o valore), il pannello lampeggia 3 volte\ncon il colore del campo vicino.";
        if (bcp.rfind(L"nl", 0) == 0) return L"Tip: Als u op een kleur (label of waarde) klikt, knippert het paneel 3 keer\nmet de buurkleur als referentie.";
        if (bcp.rfind(L"ru", 0) == 0) return L"Совет: При нажатии на цвет (метки или значения) панель 3 раза мигнёт\nцветом соседнего поля для ориентира.";
        if (bcp.rfind(L"uk", 0) == 0) return L"Порада: Під час натискання на колір (підпису чи значення) панель 3 рази блимне\nкольором сусіднього поля для орієнтиру.";
        if (bcp.rfind(L"pl", 0) == 0) return L"Wskazówka: Po kliknięciu koloru (etykiety lub wartości) panel mignie 3 razy\nkolorem sąsiedniego pola jako odniesienie.";
        if (bcp.rfind(L"tr", 0) == 0) return L"İpucu: Bir renge (etiket veya değer) tıkladığınızda, açılan panel referans için\nkomşu rengi 3 kez yanıp söndürür.";
        if (bcp.rfind(L"hu", 0) == 0) return L"Tipp: Egy színre (címke vagy érték) kattintva a panel 3-szor felvillantja\na szomszédos színt támpontként.";
        if (bcp.rfind(L"sl", 0) == 0) return L"Nasvet: Ob kliku barve (oznake ali vrednosti) plošča 3-krat utripne\ns sosednjo barvo za referenco.";
        if (bcp.rfind(L"he", 0) == 0) return L"טיפ: בלחיצה על צבע (תווית או ערך), החלון יהבהב 3 פעמים\nבצבע השכן לצורך התייחסות.";
        if (bcp.rfind(L"vi", 0) == 0) return L"Mẹo: Khi nhấp vào màu (nhãn hoặc giá trị), bảng màu sẽ nháy 3 lần\nmàu kế bên để bạn dễ đối chiếu.";
        if (bcp.rfind(L"ja", 0) == 0) return L"ヒント: 色（ラベルまたは値）をクリックすると、参照用に隣の項目の色がパネル内で3回点滅します。";
        if (bcp.rfind(L"ko", 0) == 0) return L"팁: 색상(레이블 또는 값)을 클릭하면 참고할 수 있도록 옆 항목의 색상이 패널에서 3번 깜박입니다.";
        if (bcp == L"zh-CN") return L"提示：点击标签或数值颜色时，打开的面板会闪烁 3 次相邻项的颜色作为参考。";
        if (bcp == L"zh-TW") return L"提示：點擊標籤或數值色彩時，開啟的面板會閃爍 3 次相鄰項目的色彩作為參考。";
        return L"Tip: When clicking a color (label or value), the panel flashes 3 times\nwith the neighbor color for reference.";
    }

    struct ColorPickerTexts
    {
        const wchar_t* title;
        const wchar_t* tab_standard;
        const wchar_t* tab_custom;
        const wchar_t* lbl_colors;
        const wchar_t* btn_select;
        const wchar_t* lbl_new;
        const wchar_t* lbl_current;
        const wchar_t* lbl_hue;
        const wchar_t* lbl_sat;
        const wchar_t* lbl_lum;
        const wchar_t* lbl_red;
        const wchar_t* lbl_green;
        const wchar_t* lbl_blue;
        const wchar_t* lbl_hex;
        const wchar_t* btn_close;
        const wchar_t* tip_eyedropper;
        const wchar_t* tip_auto_apply;
    };

    inline ColorPickerTexts GetColorPickerTexts()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR") return {
            L"Cores", L"Padrão", L"Personalizado", L"Cores:", L"Selecionar...",
            L"Nova", L"Atual", L"Matiz:", L"Sat.:", L"Lum.:",
            L"Verm.:", L"Verde:", L"Azul:", L"HEX:", L"Fechar",
            L"Clique na tela para capturar (Esc cancela)",
            L"Dica: Passe o mouse para visualizar. Clique em uma cor para aplicar automaticamente e depois feche a janela."
        };
        if (bcp == L"pt-PT") return {
            L"Cores", L"Padrão", L"Personalizado", L"Cores:", L"Selecionar...",
            L"Nova", L"Atual", L"Matiz:", L"Sat.:", L"Lum.:",
            L"Verm.:", L"Verde:", L"Azul:", L"HEX:", L"Fechar",
            L"Clique no ecrã para capturar (Esc cancela)",
            L"Dica: Passe o rato para pré-visualizar. Clique numa cor para aplicar automaticamente e depois feche a janela."
        };
        if (bcp.rfind(L"es", 0) == 0) return {
            L"Colores", L"Estándar", L"Personalizado", L"Colores:", L"Seleccionar...",
            L"Nuevo", L"Actual", L"Matiz:", L"Sat.:", L"Lum.:",
            L"Rojo:", L"Verde:", L"Azul:", L"HEX:", L"Cerrar",
            L"Haz clic en la pantalla para capturar (Esc cancela)",
            L"Consejo: Pasa el ratón para previsualizar. Haz clic en un color para aplicar automáticamente y luego cierra."
        };
        if (bcp.rfind(L"fr", 0) == 0) return {
            L"Couleurs", L"Standard", L"Personnalisé", L"Couleurs :", L"Sélectionner...",
            L"Nouveau", L"Actuel", L"Teinte :", L"Sat. :", L"Lum. :",
            L"Rouge :", L"Vert :", L"Bleu :", L"HEX :", L"Fermer",
            L"Cliquez à l'écran pour capturer (Échap annule)",
            L"Astuce : Survolez pour prévisualiser. Cliquez pour appliquer automatiquement puis fermez la fenêtre."
        };
        if (bcp.rfind(L"de", 0) == 0) return {
            L"Farben", L"Standard", L"Benutzerdefiniert", L"Farben:", L"Auswählen...",
            L"Neu", L"Aktuell", L"Farbton:", L"Sätt.:", L"Hell.:",
            L"Rot:", L"Grün:", L"Blau:", L"HEX:", L"Schließen",
            L"Auf Bildschirm klicken (Esc bricht ab)",
            L"Tipp: Zum Vorschauen drüberfahren. Klicken übernimmt sofort; danach das Fenster schließen."
        };
        if (bcp.rfind(L"it", 0) == 0) return {
            L"Colori", L"Standard", L"Personalizzato", L"Colori:", L"Seleziona...",
            L"Nuovo", L"Attuale", L"Tinta:", L"Sat.:", L"Lum.:",
            L"Rosso:", L"Verde:", L"Blu:", L"HEX:", L"Chiudi",
            L"Fai clic sullo schermo per acquisire (Esc annulla)",
            L"Suggerimento: Passa il mouse per l'anteprima. Fai clic per applicare subito e poi chiudi la finestra."
        };
        if (bcp.rfind(L"nl", 0) == 0) return {
            L"Kleuren", L"Standaard", L"Aangepast", L"Kleuren:", L"Selecteren...",
            L"Nieuw", L"Huidig", L"Tint:", L"Verz.:", L"Helder.:",
            L"Rood:", L"Groen:", L"Blauw:", L"HEX:", L"Sluiten",
            L"Klik op het scherm om te kiezen (Esc annuleert)",
            L"Tip: Beweeg voor voorbeeld. Klik op een kleur om direct toe te passen en sluit daarna het venster."
        };
        if (bcp.rfind(L"ru", 0) == 0) return {
            L"Цвета", L"Обычные", L"Спектр", L"Цвета:", L"Выбрать...",
            L"Новый", L"Текущий", L"Оттенок:", L"Насыщ.:", L"Яркость:",
            L"Красный:", L"Зелёный:", L"Синий:", L"HEX:", L"Закрыть",
            L"Щёлкните на экране для выбора (Esc — отмена)",
            L"Совет: Наведите курсор для предпросмотра. Нажмите на цвет для автоприменения и закройте окно."
        };
        if (bcp.rfind(L"uk", 0) == 0) return {
            L"Кольори", L"Стандартні", L"Власні", L"Кольори:", L"Вибрати...",
            L"Новий", L"Поточний", L"Відтінок:", L"Насич.:", L"Яскрав.:",
            L"Червоний:", L"Зелений:", L"Синій:", L"HEX:", L"Закрити",
            L"Клацніть на екрані для вибору (Esc — скасувати)",
            L"Порада: Наведіть курсор для перегляду. Натисніть для автозастосування й потім закрийте вікно."
        };
        if (bcp.rfind(L"pl", 0) == 0) return {
            L"Kolory", L"Standardowe", L"Niestandardowe", L"Kolory:", L"Wybierz...",
            L"Nowy", L"Bieżący", L"Odcień:", L"Nasyc.:", L"Jasn.:",
            L"Czerw.:", L"Ziel.:", L"Nieb.:", L"HEX:", L"Zamknij",
            L"Kliknij na ekranie, aby pobrać (Esc anuluje)",
            L"Wskazówka: Najedź, aby podejrzeć. Kliknij kolor, aby zastosować od razu, a potem zamknij okno."
        };
        if (bcp.rfind(L"tr", 0) == 0) return {
            L"Renkler", L"Standart", L"Özel", L"Renkler:", L"Seç...",
            L"Yeni", L"Mevcut", L"Ton:", L"Doyg.:", L"Parl.:",
            L"Kırm.:", L"Yeşil:", L"Mavi:", L"HEX:", L"Kapat",
            L"Almak için ekrana tıklayın (Esc iptal eder)",
            L"İpucu: Önizlemek için üzerine gelin. Otomatik uygulamak için tıklayın, ardından pencereyi kapatın."
        };
        if (bcp.rfind(L"hu", 0) == 0) return {
            L"Színek", L"Szokásos", L"Egyéni", L"Színek:", L"Kiválasztás...",
            L"Új", L"Jelenlegi", L"Árny.:", L"Telít.:", L"Fény.:",
            L"Vörös:", L"Zöld:", L"Kék:", L"HEX:", L"Bezárás",
            L"Kattintson a képernyőre (Esc megszakítja)",
            L"Tipp: Mutasson rá az előnézethez. Kattintson az azonnali alkalmazáshoz, majd zárja be az ablakot."
        };
        if (bcp.rfind(L"sl", 0) == 0) return {
            L"Barve", L"Standardne", L"Po meri", L"Barve:", L"Izberi...",
            L"Nova", L"Trenutna", L"Odtenek:", L"Nasič.:", L"Svetl.:",
            L"Rdeča:", L"Zelena:", L"Modra:", L"HEX:", L"Zapri",
            L"Kliknite zaslon za zajem (Esc prekliče)",
            L"Nasvet: Premaknite miško za predogled. Kliknite za samodejno uporabo in nato zaprite okno."
        };
        if (bcp.rfind(L"he", 0) == 0) return {
            L"צבעים", L"רגיל", L"מותאם אישית", L"צבעים:", L"בחר...",
            L"חדש", L"נוכחי", L"גוון:", L"רוויה:", L"בהירות:",
            L"אדום:", L"ירוק:", L"כחול:", L"HEX:", L"סגור",
            L"לחץ על המסך לדגימה (Esc מבטל)",
            L"טיפ: רחף לתצוגה מקדימה. לחץ על צבע להחלה אוטומטית ולאחר מכן סגור את החלון."
        };
        if (bcp.rfind(L"vi", 0) == 0) return {
            L"Màu sắc", L"Tiêu chuẩn", L"Tùy chỉnh", L"Màu sắc:", L"Chọn...",
            L"Mới", L"Hiện tại", L"Sắc độ:", L"Bão hòa:", L"Độ sáng:",
            L"Đỏ:", L"Lục:", L"Lam:", L"HEX:", L"Đóng",
            L"Nhấp lên màn hình để lấy màu (Esc hủy)",
            L"Mẹo: Di chuột để xem trước. Nhấp vào màu để áp dụng tự động rồi đóng cửa sổ."
        };
        if (bcp.rfind(L"ja", 0) == 0) return {
            L"色", L"標準", L"ユーザー設定", L"色:", L"スポイト...",
            L"新しい色", L"現在の色", L"色相:", L"彩度:", L"輝度:",
            L"赤:", L"緑:", L"青:", L"HEX:", L"閉じる",
            L"画面をクリックして色を取得 (Esc で中止)",
            L"ヒント: カーソルを合わせるとプレビュー、クリックで自動適用されます。完了後に閉じてください。"
        };
        if (bcp.rfind(L"ko", 0) == 0) return {
            L"색상", L"표준", L"사용자 지정", L"색상:", L"선택...",
            L"새 색", L"현재 색", L"색조:", L"채도:", L"명도:",
            L"빨강:", L"녹색:", L"파랑:", L"HEX:", L"닫기",
            L"화면을 클릭해 색상 추출 (Esc 취소)",
            L"팁: 마우스를 올리면 미리 보기, 클릭하면 자동 적용됩니다. 적용 후 창을 닫으세요."
        };
        if (bcp == L"zh-CN") return {
            L"颜色", L"标准", L"自定义", L"颜色:", L"吸管...",
            L"新建", L"当前", L"色调:", L"饱和度:", L"亮度:",
            L"红:", L"绿:", L"蓝:", L"HEX:", L"关闭",
            L"点击屏幕取色（按 Esc 取消）",
            L"提示：悬停可实时预览，点击颜色即自动应用，完成后关闭窗口即可。"
        };
        if (bcp == L"zh-TW") return {
            L"色彩", L"標準", L"自訂", L"色彩:", L"選取...",
            L"新色彩", L"目前", L"色相:", L"飽和度:", L"亮度:",
            L"紅:", L"綠:", L"藍:", L"HEX:", L"關閉",
            L"點擊畫面取色（按 Esc 取消）",
            L"提示：懸停可即時預覽，點擊色彩即自動套用，完成後關閉視窗即可。"
        };
        return {
            L"Colors", L"Standard", L"Custom", L"Colors:", L"Select...",
            L"New", L"Current", L"Hue:", L"Sat.:", L"Lum.:",
            L"Red:", L"Green:", L"Blue:", L"HEX:", L"Close",
            L"Click anywhere on screen to pick (Esc cancels)",
            L"Tip: Hover to preview live. Click a color to apply automatically, then close the window."
        };
    }

    struct SkinScheduleTexts
    {
        const wchar_t* chk_schedule;
        const wchar_t* btn_settings;
        const wchar_t* dlg_title;
        const wchar_t* lbl_skin1;
        const wchar_t* lbl_skin2;
        const wchar_t* lbl_from;
        const wchar_t* lbl_to;
        const wchar_t* tip_schedule;
        const wchar_t* btn_close;
    };

    inline SkinScheduleTexts GetSkinScheduleTexts()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR") return {
            L"Alternar conforme o horário desejado", L"Configurações de horário...",
            L"Configurações de Troca por Horário", L"Skin 1:", L"Skin 2:", L"De:", L"até:",
            L"Dica: Cada skin fica ativa do seu horário inicial até o início da outra skin.", L"Fechar"
        };
        if (bcp == L"pt-PT") return {
            L"Alternar conforme o horário pretendido", L"Configurações de horário...",
            L"Configurações de Troca por Horário", L"Skin 1:", L"Skin 2:", L"De:", L"até:",
            L"Dica: Cada skin fica ativa desde a hora inicial até ao início da outra skin.", L"Fechar"
        };
        if (bcp.rfind(L"es", 0) == 0) return {
            L"Cambiar según el horario deseado", L"Configurar horario...",
            L"Configuración de Cambio por Horario", L"Skin 1:", L"Skin 2:", L"De:", L"a:",
            L"Consejo: Cada skin permanece activa desde su hora inicial hasta el inicio de la otra.", L"Cerrar"
        };
        if (bcp.rfind(L"fr", 0) == 0) return {
            L"Changer selon l'horaire souhaité", L"Configurer l'horaire...",
            L"Paramètres de Changement Horaire", L"Skin 1 :", L"Skin 2 :", L"De :", L"à :",
            L"Astuce : Chaque skin reste active de son heure de début jusqu'au début de l'autre.", L"Fermer"
        };
        if (bcp.rfind(L"de", 0) == 0) return {
            L"Nach gewünschter Uhrzeit wechseln", L"Zeiteinstellungen...",
            L"Zeitgesteuerter Skin-Wechsel", L"Skin 1:", L"Skin 2:", L"Von:", L"bis:",
            L"Tipp: Jeder Skin bleibt von seiner Startzeit bis zum Start des anderen aktiv.", L"Schließen"
        };
        if (bcp.rfind(L"it", 0) == 0) return {
            L"Cambia in base all'orario desiderato", L"Imposta orario...",
            L"Impostazioni Cambio Orario", L"Skin 1:", L"Skin 2:", L"Da:", L"a:",
            L"Suggerimento: Ogni skin resta attiva dall'ora iniziale fino all'inizio dell'altra.", L"Chiudi"
        };
        if (bcp.rfind(L"nl", 0) == 0) return {
            L"Wisselen op gewenst tijdstip", L"Tijdinstellingen...",
            L"Geplande Skin-Wissel", L"Skin 1:", L"Skin 2:", L"Van:", L"tot:",
            L"Tip: Elke skin blijft actief vanaf het begintijdstip tot de start van de andere skin.", L"Sluiten"
        };
        if (bcp.rfind(L"ru", 0) == 0) return {
            L"Переключать по расписанию", L"Настройки времени...",
            L"Настройка Смены Скина по Времени", L"Скин 1:", L"Скин 2:", L"С:", L"до:",
            L"Совет: Каждый скин активен с указанного времени до начала другого.", L"Закрыть"
        };
        if (bcp.rfind(L"uk", 0) == 0) return {
            L"Перемикати за розкладом", L"Налаштування часу...",
            L"Налаштування Зміни Скіна за Часом", L"Скін 1:", L"Скін 2:", L"З:", L"до:",
            L"Порада: Кожен скін активний від початкового часу до початку іншого.", L"Закрити"
        };
        if (bcp.rfind(L"pl", 0) == 0) return {
            L"Przełączaj według wybranej godziny", L"Ustawienia godzin...",
            L"Zmiana Skórki Według Godziny", L"Skórka 1:", L"Skórka 2:", L"Od:", L"do:",
            L"Wskazówka: Każda skórka jest aktywna od swojej godziny startu do startu drugiej.", L"Zamknij"
        };
        if (bcp.rfind(L"tr", 0) == 0) return {
            L"İstenen saate göre değiştir", L"Saat ayarları...",
            L"Zamanlı Görünüm Değiştirme", L"Tema 1:", L"Tema 2:", L"Başlangıç:", L"Bitiş:",
            L"İpucu: Her tema başlangıç saatinden diğer temanın başlangıcına kadar etkin kalır.", L"Kapat"
        };
        if (bcp.rfind(L"hu", 0) == 0) return {
            L"Váltás megadott időpont szerint", L"Időbeállítások...",
            L"Időzített Témaváltás", L"Téma 1:", L"Téma 2:", L"Kezdet:", L"Vég:",
            L"Tipp: Mindegyik téma a kezdési időtől a másik téma kezdetéig marad aktív.", L"Bezárás"
        };
        if (bcp.rfind(L"sl", 0) == 0) return {
            L"Preklopi ob želenem času", L"Nastavitve časa...",
            L"Nastavitve Časovnega Preklopa", L"Preobleka 1:", L"Preobleka 2:", L"Od:", L"do:",
            L"Nasvet: Vsaka preobleka je aktivna od začetne ure do začetka druge.", L"Zapri"
        };
        if (bcp.rfind(L"he", 0) == 0) return {
            L"החלף לפי שעה מוגדרת", L"הגדרות שעה...",
            L"הגדרות החלפה לפי שעה", L"ערכת נושא 1:", L"ערכת נושא 2:", L"מ:", L"עד:",
            L"טיפ: כל ערכת נושא פעילה משעת ההתחלה שלה עד לתחילת הערכה השנייה.", L"סגור"
        };
        if (bcp.rfind(L"vi", 0) == 0) return {
            L"Chuyển theo khung giờ đã chọn", L"Cài đặt giờ...",
            L"Cài Đặt Chuyển Skin Theo Giờ", L"Skin 1:", L"Skin 2:", L"Từ:", L"đến:",
            L"Mẹo: Mỗi skin hoạt động từ giờ bắt đầu cho đến khi skin kia bắt đầu.", L"Đóng"
        };
        if (bcp.rfind(L"ja", 0) == 0) return {
            L"指定した時刻で切り替える", L"時刻設定...",
            L"時刻によるスキン切替設定", L"スキン 1:", L"スキン 2:", L"開始:", L"終了:",
            L"ヒント: 各スキンは開始時刻からもう一方の開始時刻まで有効です。", L"閉じる"
        };
        if (bcp.rfind(L"ko", 0) == 0) return {
            L"지정한 시간에 따라 전환", L"시간 설정...",
            L"시간별 스킨 전환 설정", L"스킨 1:", L"스킨 2:", L"시작:", L"종료:",
            L"팁: 각 스킨은 시작 시간부터 다른 스킨이 시작될 때까지 적용됩니다.", L"닫기"
        };
        if (bcp == L"zh-CN") return {
            L"按设定时间自动切换皮肤", L"时间设置...",
            L"定时切换皮肤设置", L"皮肤 1:", L"皮肤 2:", L"从:", L"至:",
            L"提示：每套皮肤将从起始时间一直生效至另一套皮肤开始。", L"关闭"
        };
        if (bcp == L"zh-TW") return {
            L"依設定時間自動切換面板", L"時間設定...",
            L"定時切換面板設定", L"面板 1:", L"面板 2:", L"從:", L"至:",
            L"提示：每套面板將從起始時間一直生效至另一套面板開始。", L"關閉"
        };
        return {
            L"Switch automatically by scheduled time", L"Schedule settings...",
            L"Scheduled Skin Switch Settings", L"Skin 1:", L"Skin 2:", L"From:", L"to:",
            L"Tip: Each skin stays active from its start time until the other slot begins.", L"Close"
        };
    }

    inline const wchar_t* GetRestorePreviousStateLabel()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR" || bcp == L"pt-PT") return L"Restaurar Estado Anterior";
        if (bcp.rfind(L"es", 0) == 0) return L"Restaurar Estado Anterior";
        if (bcp.rfind(L"fr", 0) == 0) return L"Restaurer l'État Précédent";
        if (bcp.rfind(L"de", 0) == 0) return L"Vorherigen Zustand Wiederherstellen";
        if (bcp.rfind(L"it", 0) == 0) return L"Ripristina Stato Precedente";
        if (bcp.rfind(L"nl", 0) == 0) return L"Vorige Status Herstellen";
        if (bcp.rfind(L"ru", 0) == 0) return L"Восстановить предыдущее состояние";
        if (bcp.rfind(L"uk", 0) == 0) return L"Відновити попередній стан";
        if (bcp.rfind(L"pl", 0) == 0) return L"Przywróć Poprzedni Stan";
        if (bcp.rfind(L"tr", 0) == 0) return L"Önceki Durumu Geri Yükle";
        if (bcp.rfind(L"hu", 0) == 0) return L"Előző Állapot Visszaállítása";
        if (bcp.rfind(L"sl", 0) == 0) return L"Obnovi Prejšnje Stanje";
        if (bcp.rfind(L"he", 0) == 0) return L"שחזר מצב קודם";
        if (bcp.rfind(L"vi", 0) == 0) return L"Khôi Phục Trạng Thái Trước";
        if (bcp.rfind(L"ja", 0) == 0) return L"以前の状態に戻す";
        if (bcp.rfind(L"ko", 0) == 0) return L"이전 상태 복원";
        if (bcp == L"zh-CN") return L"恢复上一个状态";
        if (bcp == L"zh-TW") return L"恢復上一個狀態";
        return L"Restore Previous State";
    }

    struct TooltipOpacityTexts
    {
        const wchar_t* lbl_widget;
        const wchar_t* tip_widget;
        const wchar_t* lbl_taskbar;
        const wchar_t* tip_taskbar;
    };

    inline TooltipOpacityTexts GetTooltipOpacityTexts()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR") return {
            L"Opacidade das Sobreposições (Widget):",
            L"Ajusta a opacidade (10% a 100%) das informações sobrepostas exibidas ao passar o mouse sobre o Widget (independente da barra de tarefas).",
            L"Opacidade das Sobreposições (Barra de tarefas):",
            L"Ajusta a opacidade (10% a 100%) das informações sobrepostas exibidas ao passar o mouse sobre as métricas da barra de tarefas (independente do Widget)."
        };
        if (bcp == L"pt-PT") return {
            L"Opacidade das Sobreposições (Widget):",
            L"Ajusta a opacidade (10% a 100%) das informações sobrepostas ao passar o rato sobre o Widget (independente da barra de tarefas).",
            L"Opacidade das Sobreposições (Barra de tarefas):",
            L"Ajusta a opacidade (10% a 100%) das informações sobrepostas ao passar o rato sobre a barra de tarefas (independente do Widget)."
        };
        if (bcp.rfind(L"es", 0) == 0) return {
            L"Opacidad de las Superposiciones (Widget):",
            L"Ajusta la opacidad (10% a 100%) de la información emergente al pasar el cursor sobre el Widget (independiente de la barra de tareas).",
            L"Opacidad de las Superposiciones (Barra de tareas):",
            L"Ajusta la opacidad (10% a 100%) de la información emergente al pasar el cursor sobre la barra de tareas (independiente del Widget)."
        };
        if (bcp.rfind(L"fr", 0) == 0) return {
            L"Opacité des Superpositions (Widget) :",
            L"Règle l'opacité (10% à 100%) de l'infobulle affichée au survol du Widget (indépendant de la barre des tâches).",
            L"Opacité des Superpositions (Barre des tâches) :",
            L"Règle l'opacité (10% à 100%) de l'infobulle affichée au survol de la barre des tâches (indépendant du Widget)."
        };
        if (bcp.rfind(L"de", 0) == 0) return {
            L"Deckkraft der Einblendungen (Widget):",
            L"Stellt die Deckkraft (10% bis 100%) der eingeblendeten Infos beim Überfahren des Widgets ein (unabhängig von der Taskleiste).",
            L"Deckkraft der Einblendungen (Taskleiste):",
            L"Stellt die Deckkraft (10% bis 100%) der eingeblendeten Infos beim Überfahren der Taskleiste ein (unabhängig vom Widget)."
        };
        if (bcp.rfind(L"it", 0) == 0) return {
            L"Opacità delle Sovrapposizioni (Widget):",
            L"Regola l'opacità (10%–100%) delle informazioni in sovrimpressione sul Widget (indipendente dalla barra).",
            L"Opacità delle Sovrapposizioni (Barra delle applicazioni):",
            L"Regola l'opacità (10%–100%) delle informazioni in sovrimpressione sulla barra delle applicazioni (indipendente dal Widget)."
        };
        if (bcp.rfind(L"nl", 0) == 0) return {
            L"Dekking van Overlays (Widget):",
            L"Past de dekking (10%–100%) aan van de tooltip boven de Widget (onafhankelijk van de taakbalk).",
            L"Dekking van Overlays (Taakbalk):",
            L"Past de dekking (10%–100%) aan van de tooltip boven de taakbalk (onafhankelijk van de Widget)."
        };
        if (bcp.rfind(L"ru", 0) == 0) return {
            L"Непрозрачность Наложений (Виджет):",
            L"Настраивает непрозрачность (10%–100%) всплывающей подсказки виджета (независимо от панели задач).",
            L"Непрозрачность Наложений (Панель задач):",
            L"Настраивает непрозрачность (10%–100%) всплывающей подсказки панели задач (независимо от виджета)."
        };
        if (bcp.rfind(L"uk", 0) == 0) return {
            L"Непрозорість Накладень (Віджет):",
            L"Налаштовує непрозорість (10%–100%) спливаючої підказки віджета (незалежно від панелі завдань).",
            L"Непрозорість Накладень (Панель завдань):",
            L"Налаштовує непрозорість (10%–100%) спливаючої підказки панелі завдань (незалежно від віджета)."
        };
        if (bcp.rfind(L"pl", 0) == 0) return {
            L"Krycie Nakładek (Widżet):",
            L"Reguluje krycie (10%–100%) podpowiedzi po najechaniu na widżet (niezależnie od paska zadań).",
            L"Krycie Nakładek (Pasek zadań):",
            L"Reguluje krycie (10%–100%) podpowiedzi po najechaniu na pasek zadań (niezależnie od widżetu)."
        };
        if (bcp.rfind(L"tr", 0) == 0) return {
            L"Kaplama Opaklığı (Widget):",
            L"Widget üzerine gelindiğinde açılan bilgi panelinin opaklığını ayarlar (%10–%100, görev çubuğundan bağımsız).",
            L"Kaplama Opaklığı (Görev çubuğu):",
            L"Görev çubuğu üzerine gelindiğinde açılan bilgi panelinin opaklığını ayarlar (%10–%100, Widget'tan bağımsız)."
        };
        if (bcp.rfind(L"hu", 0) == 0) return {
            L"Átfedések Átlátszósága (Widget):",
            L"A Widget fölé húzva megjelenő súgó átlátszóságát állítja (10%–100%, független a tálcától).",
            L"Átfedések Átlátszósága (Tálca):",
            L"A tálca fölé húzva megjelenő súgó átlátszóságát állítja (10%–100%, független a widgettől)."
        };
        if (bcp.rfind(L"sl", 0) == 0) return {
            L"Prosojnost Prekrivanj (Gradnik):",
            L"Prilagodi prosojnost (10%–100%) oblačka nad gradnikom (neodvisno od opravilne vrstice).",
            L"Prosojnost Prekrivanj (Opravilna vrstica):",
            L"Prilagodi prosojnost (10%–100%) oblačka nad opravilno vrstico (neodvisno od gradnika)."
        };
        if (bcp.rfind(L"he", 0) == 0) return {
            L"שקיפות השכבות (ווידג'ט):",
            L"מכוונן את השקיפות (10%–100%) של חלונית הריחוף בווידג'ט (ללא תלות בשורת המשימות).",
            L"שקיפות השכבות (שורת המשימות):",
            L"מכוונן את השקיפות (10%–100%) של חלונית הריחוף בשורת המשימות (ללא תלות בווידג'ט)."
        };
        if (bcp.rfind(L"vi", 0) == 0) return {
            L"Độ mờ Lớp phủ (Widget):",
            L"Chỉnh độ mờ (10%–100%) của bảng thông tin khi di chuột qua Widget (độc lập với thanh tác vụ).",
            L"Độ mờ Lớp phủ (Thanh tác vụ):",
            L"Chỉnh độ mờ (10%–100%) của bảng thông tin khi di chuột qua thanh tác vụ (độc lập với Widget)."
        };
        if (bcp.rfind(L"ja", 0) == 0) return {
            L"オーバーレイの不透明度 (ウィジェット):",
            L"ウィジェット上にマウスを合わせた際の情報パネルの不透明度（10%–100%、タスクバーと独立）。",
            L"オーバーレイの不透明度 (タスクバー):",
            L"タスクバー上にマウスを合わせた際の情報パネルの不透明度（10%–100%、ウィジェットと独立）。"
        };
        if (bcp.rfind(L"ko", 0) == 0) return {
            L"오버레이 투명도 (위젯):",
            L"위젯 위에 마우스를 올렸을 때 표시되는 정보 패널 투명도를 조절합니다(10%–100%, 작업 표시줄과 독립).",
            L"오버레이 투명도 (작업 표시줄):",
            L"작업 표시줄 위에 마우스를 올렸을 때 표시되는 정보 패널 투명도를 조절합니다(10%–100%, 위젯과 독립)."
        };
        if (bcp == L"zh-CN") return {
            L"浮层不透明度 (小组件):",
            L"调整鼠标悬停在小组件上时浮窗信息的不透明度（10%–100%，与任务栏独立）。",
            L"浮层不透明度 (任务栏):",
            L"调整鼠标悬停在任务栏上时浮窗信息的不透明度（10%–100%，与小组件独立）。"
        };
        if (bcp == L"zh-TW") return {
            L"浮層不透明度 (小工具):",
            L"調整滑鼠懸停在小工具上時浮窗資訊的不透明度（10%–100%，與工作列獨立）。",
            L"浮層不透明度 (工作列):",
            L"調整滑鼠懸停在工作列上時浮窗資訊的不透明度（10%–100%，與小工具獨立）。"
        };
        return {
            L"Overlay Opacity (Widget):",
            L"Adjust opacity (10% to 100%) of the overlay tooltip shown when hovering over the Widget (independent from the taskbar).",
            L"Overlay Opacity (Taskbar):",
            L"Adjust opacity (10% to 100%) of the overlay tooltip shown when hovering over the taskbar metrics (independent from the Widget)."
        };
    }

    inline std::wstring GetTooltipOpacityMenuLabel(bool is_desktop)
    {
        auto tx = GetTooltipOpacityTexts();
        std::wstring s = is_desktop ? tx.lbl_widget : tx.lbl_taskbar;
        while (!s.empty() && (s.back() == L':' || s.back() == L'\xFF1A' || s.back() == L' '))
            s.pop_back();
        // Keep right-click menu labels concise by stripping the trailing "(Widget)" / "(Taskbar)" scope suffix
        size_t pPos = s.rfind(L" (");
        if (pPos != std::wstring::npos && s.back() == L')')
            s.erase(pPos);
        return s;
    }

    struct TaskbarBackOpacityTexts
    {
        const wchar_t* lbl_short;
        const wchar_t* lbl_menu;
        const wchar_t* tip;
    };

    inline TaskbarBackOpacityTexts GetTaskbarBackOpacityTexts()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR") return {
            L"Opacidade:",
            L"Opacidade do fundo",
            L"Ajusta a opacidade (0% a 100%) de qualquer cor de fundo da barra de tarefas, mantendo o texto nítido."
        };
        if (bcp == L"pt-PT") return {
            L"Opacidade:",
            L"Opacidade do fundo",
            L"Ajusta a opacidade (0% a 100%) de qualquer cor de fundo da barra de tarefas, mantendo o texto nítido."
        };
        if (bcp.rfind(L"es", 0) == 0) return {
            L"Opacidad:",
            L"Opacidad del fondo",
            L"Ajusta la opacidad (0% a 100%) de cualquier color de fondo de la barra de tareas, manteniendo el texto nítido."
        };
        if (bcp.rfind(L"fr", 0) == 0) return {
            L"Opacité :",
            L"Opacité du fond",
            L"Règle l'opacité (0% à 100%) de la couleur de fond de la barre des tâches tout en gardant le texte net."
        };
        if (bcp.rfind(L"de", 0) == 0) return {
            L"Deckkraft:",
            L"Hintergrunddeckkraft",
            L"Stellt die Deckkraft (0% bis 100%) jeder Hintergrundfarbe der Taskleiste ein, Text bleibt scharf."
        };
        if (bcp.rfind(L"it", 0) == 0) return {
            L"Opacità:",
            L"Opacità sfondo",
            L"Regola l'opacità (0%–100%) di qualsiasi colore di sfondo della barra delle applicazioni mantenendo il testo nitido."
        };
        if (bcp.rfind(L"nl", 0) == 0) return {
            L"Dekking:",
            L"Achtergronddekking",
            L"Past de dekking (0%–100%) van elke achtergrondkleur op de taakbalk aan, tekst blijft scherp."
        };
        if (bcp.rfind(L"ru", 0) == 0) return {
            L"Непрозр.:",
            L"Непрозрачность фона",
            L"Настраивает непрозрачность (0%–100%) любого цвета фона панели задач, текст остаётся чётким."
        };
        if (bcp.rfind(L"uk", 0) == 0) return {
            L"Непроз.:",
            L"Непрозорість фону",
            L"Налаштовує непрозорість (0%–100%) будь-якого кольору фону панелі завдань, текст залишається чітким."
        };
        if (bcp.rfind(L"pl", 0) == 0) return {
            L"Krycie:",
            L"Krycie tła",
            L"Reguluje krycie (0%–100%) dowolnego koloru tła paska zadań przy zachowaniu wyraźnego tekstu."
        };
        if (bcp.rfind(L"tr", 0) == 0) return {
            L"Opaklık:",
            L"Arka plan opaklığı",
            L"Görev çubuğundaki herhangi bir arka plan renginin opaklığını ayarlar (%0–%100), metin net kalır."
        };
        if (bcp.rfind(L"hu", 0) == 0) return {
            L"Átlátszóság:",
            L"Háttér átlátszósága",
            L"Bármely tálcaháttérszín átlátszóságát állítja (0%–100%), a szöveg éles marad."
        };
        if (bcp.rfind(L"sl", 0) == 0) return {
            L"Prosojnost:",
            L"Prosojnost ozadja",
            L"Prilagodi prosojnost (0%–100%) katere koli barve ozadja opravilne vrstice, besedilo ostane ostro."
        };
        if (bcp.rfind(L"he", 0) == 0) return {
            L"שקיפות:",
            L"שקיפות רקע",
            L"מכוונן את השקיפות (0%–100%) של כל צבע רקע בשורת המשימות תוך שמירה על טקסט חד."
        };
        if (bcp.rfind(L"vi", 0) == 0) return {
            L"Độ mờ:",
            L"Độ mờ nền",
            L"Điều chỉnh độ mờ (0%–100%) cho mọi màu nền thanh tác vụ, giữ chữ luôn rõ nét."
        };
        if (bcp.rfind(L"ja", 0) == 0) return {
            L"不透明度:",
            L"背景の不透明度",
            L"タスクバーの任意の背景色の不透明度（0%–100%）を調整します（文字は鮮明なまま）。"
        };
        if (bcp.rfind(L"ko", 0) == 0) return {
            L"투명도:",
            L"배경 투명도",
            L"작업 표시줄의 모든 배경색 투명도(0%–100%)를 조절합니다(텍스트는 선명하게 유지)."
        };
        if (bcp == L"zh-CN") return {
            L"不透明度:",
            L"背景不透明度",
            L"调整任务栏任意背景色的不透明度（0%–100%），文字保持清晰。"
        };
        if (bcp == L"zh-TW") return {
            L"不透明度:",
            L"背景不透明度",
            L"調整工作列任意背景色的不透明度（0%–100%），文字保持清晰。"
        };
        return {
            L"Opacity:",
            L"Background opacity",
            L"Adjust opacity (0% to 100%) for any taskbar background color while keeping text sharp."
        };
    }

    inline const wchar_t* GetConnectionDetailsTip()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR") return L"Exibe informações detalhadas da conexão de rede selecionada (IP, máscara, gateway, velocidade e tráfego).";
        if (bcp == L"pt-PT") return L"Apresenta informações detalhadas da ligação de rede selecionada (IP, máscara, gateway, velocidade e tráfego).";
        if (bcp.rfind(L"es", 0) == 0) return L"Muestra información detallada de la conexión de red seleccionada (IP, máscara, puerta de enlace, velocidad y tráfico).";
        if (bcp.rfind(L"fr", 0) == 0) return L"Affiche les détails de la connexion réseau sélectionnée (IP, masque, passerelle, débit et trafic).";
        if (bcp.rfind(L"de", 0) == 0) return L"Zeigt detaillierte Informationen zur ausgewählten Netzwerkverbindung (IP, Maske, Gateway, Geschwindigkeit und Datenverkehr).";
        if (bcp.rfind(L"it", 0) == 0) return L"Mostra informazioni dettagliate sulla connessione di rete selezionata (IP, maschera, gateway, velocità e traffico).";
        if (bcp.rfind(L"nl", 0) == 0) return L"Toont gedetailleerde informatie over de geselecteerde netwerkverbinding (IP, masker, gateway, snelheid en verkeer).";
        if (bcp.rfind(L"ru", 0) == 0) return L"Показывает подробные сведения о выбранном сетевом подключении (IP, маска, шлюз, скорость и трафик).";
        if (bcp.rfind(L"uk", 0) == 0) return L"Показує докладну інформацію про вибране мережеве підключення (IP, маска, шлюз, швидкість і трафік).";
        if (bcp.rfind(L"pl", 0) == 0) return L"Wyświetla szczegółowe informacje o wybranym połączeniu sieciowym (IP, maska, brama, prędkość i ruch).";
        if (bcp.rfind(L"tr", 0) == 0) return L"Seçili ağ bağlantısının ayrıntılarını gösterir (IP, alt ağ maskesi, ağ geçidi, hız ve trafik).";
        if (bcp.rfind(L"hu", 0) == 0) return L"Megjeleníti a kiválasztott hálózati kapcsolat részleteit (IP, maszk, átjáró, sebesség és forgalom).";
        if (bcp.rfind(L"sl", 0) == 0) return L"Prikaže podrobne podatke o izbrani omrežni povezavi (IP, maska, prehod, hitrost in promet).";
        if (bcp.rfind(L"he", 0) == 0) return L"מציג פרטים מלאים על חיבור הרשת הנבחר (IP, מסיכה, שער, מהירות ותעבורה).";
        if (bcp.rfind(L"vi", 0) == 0) return L"Hiển thị thông tin chi tiết về kết nối mạng đã chọn (IP, mặt nạ mạng, cổng, tốc độ và lưu lượng).";
        if (bcp.rfind(L"ja", 0) == 0) return L"選択中のネットワーク接続の詳細（IP、サブネットマスク、ゲートウェイ、速度、通信量）を表示します。";
        if (bcp.rfind(L"ko", 0) == 0) return L"선택한 네트워크 연결의 세부 정보(IP, 서브넷 마스크, 게이트웨이, 속도, 트래픽)를 표시합니다.";
        if (bcp == L"zh-CN") return L"查看所选网络连接的详细信息（IP、子网掩码、网关、速率和流量）。";
        if (bcp == L"zh-TW") return L"檢視所選網路連線的詳細資訊（IP、子網路遮罩、閘道、速率與流量）。";
        return L"View detailed information about the selected network connection (IP, subnet mask, gateway, speed, and traffic).";
    }

    struct HistoryOldestFirstTexts
    {
        const wchar_t* label;
        const wchar_t* tip;
    };

    inline HistoryOldestFirstTexts GetHistoryOldestFirstTexts()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR") return { L"Mais antigas primeiro", L"Quando marcado, o Histórico de Tráfego inicia exibindo as datas mais antigas no topo (desmarcado = mais recentes primeiro). Clique em qualquer coluna para inverter a ordem na hora." };
        if (bcp == L"pt-PT") return { L"Mais antigas primeiro", L"Quando marcado, o Histórico de Tráfego inicia com as datas mais antigas no topo (desmarcado = mais recentes primeiro). Clique em qualquer coluna para inverter a ordem." };
        if (bcp.rfind(L"es", 0) == 0) return { L"Más antiguas primero", L"Cuando está marcado, el Historial de Tráfico inicia mostrando las fechas más antiguas arriba (desmarcado = más recientes primero). Haz clic en cualquier columna para invertir el orden." };
        if (bcp.rfind(L"fr", 0) == 0) return { L"Plus anciennes d'abord", L"Lorsque coché, l'Historique du trafic s'ouvre avec les dates les plus anciennes en haut (décoché = plus récentes d'abord). Cliquez sur n'importe quelle colonne pour inverser l'ordre." };
        if (bcp.rfind(L"de", 0) == 0) return { L"Älteste zuerst", L"Wenn aktiviert, startet der Datenverkehrsverlauf mit den ältesten Einträgen oben (deaktiviert = neueste zuerst). Klicken Sie auf eine beliebige Spalte, um die Reihenfolge umzukehren." };
        if (bcp.rfind(L"it", 0) == 0) return { L"Più vecchie prima", L"Se selezionato, la Cronologia traffico si apre con le date più vecchie in alto (deselezionato = più recenti prima). Clicca su qualsiasi colonna per invertire l'ordine." };
        if (bcp.rfind(L"nl", 0) == 0) return { L"Oudste eerst", L"Indien aangevinkt opent Verkeersgeschiedenis met de oudste datums bovenaan (uit = nieuwste eerst). Klik op een willekeurige kolom om de volgorde om te keren." };
        if (bcp.rfind(L"ru", 0) == 0) return { L"Сначала старые", L"Если отмечено, история трафика открывается со старыми датами сверху (снято = сначала новые). Нажмите на любой заголовок столбца, чтобы изменить порядок." };
        if (bcp.rfind(L"uk", 0) == 0) return { L"Спочатку старі", L"Якщо позначено, історія трафіку відкривається зі старими датами зверху (знято = спочатку нові). Натисніть на будь-який заголовок стовпця, щоб змінити порядок." };
        if (bcp.rfind(L"pl", 0) == 0) return { L"Najstarsze najpierw", L"Gdy zaznaczone, Historia ruchu otwiera się z najstarszymi datami u góry (odznaczone = najnowsze najpierw). Kliknij dowolną kolumnę, aby odwrócić kolejność." };
        if (bcp.rfind(L"tr", 0) == 0) return { L"Önce en eskiler", L"İşaretliyse Trafik Geçmişi en eski tarihler üstte olacak şekilde açılır (işaretsiz = önce en yeniler). Sıralamayı tersine çevirmek için herhangi bir sütun başlığına tıklayın." };
        if (bcp.rfind(L"hu", 0) == 0) return { L"Legrégebbiek elöl", L"Bejelölve a Forgalmi előzmények a legrégebbi dátumokkal felül nyílik meg (nincs bejelölve = legújabbak elöl). Bármelyik oszlopra kattintva megfordítható a sorrend." };
        if (bcp.rfind(L"sl", 0) == 0) return { L"Najstarejše najprej", L"Ko je označeno, se Zgodovina prometa odpre z najstarejšimi datumi na vrhu (neoznačeno = najnovejše najprej). Kliknite kateri koli stolpec, da obrnete vrstni red." };
        if (bcp.rfind(L"he", 0) == 0) return { L"הישנות קודם", L"כאשר מסומן, היסטוריית התעבורה נפתחת עם התאריכים הישנים למעלה (לא מסומן = החדשים קודם). לחצו על כל עמודה כדי להפוך את הסדר." };
        if (bcp.rfind(L"vi", 0) == 0) return { L"Cũ nhất trước", L"Khi chọn, Lịch sử lưu lượng mở với ngày cũ nhất ở trên cùng (bỏ chọn = mới nhất trước). Nhấp vào bất kỳ cột nào để đảo ngược thứ tự." };
        if (bcp.rfind(L"ja", 0) == 0) return { L"古い順に表示", L"チェックすると、通信履歴を開いたときに古い日付を上に表示します（未チェック = 新しい順）。任意の列ヘッダーをクリックすると順番を反転できます。" };
        if (bcp.rfind(L"ko", 0) == 0) return { L"오래된 순으로", L"선택하면 트래픽 기록을 열 때 오래된 날짜가 위에 표시됩니다(해제 = 최신순). 아무 열 머리글이나 클릭하면 순서가 반전됩니다." };
        if (bcp == L"zh-CN") return { L"最旧优先", L"勾选后，打开流量历史记录时将最旧的日期显示在顶部（不勾选 = 最新优先）。点击任意列标题可立即反转顺序。" };
        if (bcp == L"zh-TW") return { L"最舊優先", L"勾選後，開啟流量歷史記錄時會將最舊的日期顯示在頂部（未勾選 = 最新優先）。點選任意欄標題即可反轉順序。" };
        return { L"Oldest first", L"When checked, Traffic History opens with the oldest dates at the top (unchecked = newest first). Click any column header to reverse the order immediately." };
    }

    struct HistorySortMenuTexts
    {
        const wchar_t* lbl_sort;
        const wchar_t* tip_sort;
        const wchar_t* menu_details;
        const wchar_t* menu_copy;
        const wchar_t* menu_sort;
        const wchar_t* menu_desc;
        const wchar_t* menu_asc;
        const wchar_t* menu_delete;
        const wchar_t* confirm_del_one;
        const wchar_t* confirm_del_multi;
        const wchar_t* details_title;
        const wchar_t* lbl_peak_share;
        const wchar_t* lbl_total_share;
        const wchar_t* lbl_up_down_share;
        const wchar_t* lbl_today_zero_note;
    };

    inline HistorySortMenuTexts GetHistorySortMenuTexts()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR") return {
            L"Ordenar por:", L"Escolhe o critério de ordenação da lista (Data, Upload, Download ou Tráfego Total). Clique novamente no cabeçalho para inverter.",
            L"Detalhes da data...\tEnter", L"Copiar linha(s)\tCtrl+C", L"Ordenar por", L"Decrescente (maior / mais recente)", L"Crescente (menor / mais antigo)", L"Excluir selecionado(s)...\tDelete",
            L"Deseja excluir permanentemente o registro de \"%s\"?\n\n(Se for a data de hoje, o contador de hoje será zerado.)",
            L"Deseja excluir permanentemente os %d registros selecionados?",
            L"Detalhes do Tráfego", L"Proporção do pico", L"Participação no total", L"Divisão Upload / Download", L"(Obs.: dados de hoje são zerados)"
        };
        if (bcp == L"pt-PT") return {
            L"Ordenar por:", L"Escolhe o critério de ordenação da lista (Data, Upload, Download ou Tráfego Total). Clique novamente no cabeçalho para inverter.",
            L"Detalhes da data...\tEnter", L"Copiar linha(s)\tCtrl+C", L"Ordenar por", L"Decrescente (maior / mais recente)", L"Crescente (menor / mais antigo)", L"Eliminar selecionado(s)...\tDelete",
            L"Pretende eliminar permanentemente o registo de \"%s\"?\n\n(Se for a data de hoje, o contador de hoje será reposto a zero.)",
            L"Pretende eliminar permanentemente os %d registos selecionados?",
            L"Detalhes do Tráfego", L"Proporção do pico", L"Quota no total", L"Divisão Upload / Download", L"(Nota: os dados de hoje são repostos a zero)"
        };
        if (bcp.rfind(L"es", 0) == 0) return {
            L"Ordenar por:", L"Elige el criterio de ordenación (Fecha, Subida, Descarga o Tráfico total). Haz clic de nuevo en el encabezado para invertir.",
            L"Detalles...\tEnter", L"Copiar fila(s)\tCtrl+C", L"Ordenar por", L"Descendente (mayor / más reciente)", L"Ascendente (menor / más antiguo)", L"Eliminar seleccionado(s)...\tDelete",
            L"¿Eliminar permanentemente el registro de \"%s\"?\n\n(Si es hoy, el contador de hoy se pondrá a cero.)",
            L"¿Eliminar permanentemente los %d registros seleccionados?",
            L"Detalles de Tráfico", L"Proporción del pico", L"Parte del total", L"División Subida / Descarga", L"(Nota: los datos de hoy se ponen a cero)"
        };
        if (bcp.rfind(L"fr", 0) == 0) return {
            L"Trier par :", L"Choisit le critère de tri (Date, Envoi, Téléchargement ou Trafic total). Cliquez à nouveau sur l'en-tête pour inverser.",
            L"Détails...\tEnter", L"Copier la/les ligne(s)\tCtrl+C", L"Trier par", L"Décroissant (plus grand / récent)", L"Croissant (plus petit / ancien)", L"Supprimer la sélection...\tDelete",
            L"Supprimer définitivement l'enregistrement « %s » ?\n\n(Pour aujourd'hui, le compteur sera remis à zéro.)",
            L"Supprimer définitivement les %d enregistrements sélectionnés ?",
            L"Détails du Trafic", L"Part du pic", L"Part du total", L"Répartition Envoi / Téléchargement", L"(Note : aujourd'hui est remis à zéro)"
        };
        if (bcp.rfind(L"de", 0) == 0) return {
            L"Sortieren nach:", L"Wählt das Sortierkriterium (Datum, Upload, Download oder Gesamtverkehr). Erneuter Klick auf die Spalte kehrt die Richtung um.",
            L"Details...\tEnter", L"Zeile(n) kopieren\tCtrl+C", L"Sortieren nach", L"Absteigend (größte / neueste)", L"Aufsteigend (kleinste / älteste)", L"Auswahl löschen...\tDelete",
            L"Eintrag „%s“ dauerhaft löschen?\n\n(Heutige Werte werden auf 0 zurückgesetzt.)",
            L"%d ausgewählte Einträge dauerhaft löschen?",
            L"Datenverkehrsdetails", L"Anteil am Spitzenwert", L"Anteil am Gesamtvolumen", L"Aufteilung Upload / Download", L"(Hinweis: Heute wird genullt)"
        };
        if (bcp.rfind(L"it", 0) == 0) return {
            L"Ordina per:", L"Sceglie il criterio di ordinamento (Data, Upload, Download o Traffico totale). Clicca di nuovo sull'intestazione per invertire.",
            L"Dettagli...\tEnter", L"Copia riga/e\tCtrl+C", L"Ordina per", L"Decrescente (maggiore / più recente)", L"Crescente (minore / più vecchio)", L"Elimina selezionati...\tDelete",
            L"Eliminare definitivamente la voce \"%s\"?\n\n(Se è oggi, il contatore di oggi verrà azzerato.)",
            L"Eliminare definitivamente le %d voci selezionate?",
            L"Dettagli Traffico", L"Quota del picco", L"Quota del totale", L"Ripartizione Upload / Download", L"(Nota: i dati di oggi vengono azzerati)"
        };
        if (bcp.rfind(L"nl", 0) == 0) return {
            L"Sorteren op:", L"Kiest de sorteerkolom (Datum, Upload, Download of Totaal verkeer). Klik opnieuw op de kolomkop om om te keren.",
            L"Details...\tEnter", L"Rij(en) kopiëren\tCtrl+C", L"Sorteren op", L"Aflopend (grootste / nieuwste)", L"Oplopend (kleinste / oudste)", L"Selectie verwijderen...\tDelete",
            L"Item \"%s\" definitief verwijderen?\n\n(Voor vandaag wordt de teller op nul gezet.)",
            L"%d geselecteerde items definitief verwijderen?",
            L"Verkeersdetails", L"Aandeel van piek", L"Aandeel van totaal", L"Verdeling Upload / Download", L"(Opmerking: vandaag wordt gewist)"
        };
        if (bcp.rfind(L"ru", 0) == 0) return {
            L"Сортировка:", L"Выбирает критерий сортировки (Дата, Отправка, Загрузка или Всего). Повторный клик по заголовку меняет направление.",
            L"Подробности...\tEnter", L"Копировать строку(и)\tCtrl+C", L"Сортировка", L"По убыванию (больше / новее)", L"По возрастанию (меньше / старее)", L"Удалить выбранное...\tDelete",
            L"Безвозвратно удалить запись «%s»?\n\n(Счётчик за сегодня будет сброшен.)",
            L"Безвозвратно удалить выбранные записи (%d)?",
            L"Сведения о трафике", L"Доля от пика", L"Доля от общего объёма", L"Соотношение Отпр. / Загр.", L"(Примечание: сегодня обнуляется)"
        };
        if (bcp.rfind(L"uk", 0) == 0) return {
            L"Сортування:", L"Вибирає критерій сортування (Дата, Відправлення, Завантаження або Всього). Повторний клік по заголовку змінює напрямок.",
            L"Деталі...\tEnter", L"Копіювати рядок(ки)\tCtrl+C", L"Сортування", L"За спаданням (більше / новіше)", L"За зростанням (менше / старіше)", L"Видалити вибране...\tDelete",
            L"Остаточно видалити запис «%s»?\n\n(Лічильник за сьогодні буде обнулено.)",
            L"Остаточно видалити вибрані записи (%d)?",
            L"Деталі трафіку", L"Частка від піку", L"Частка від загального", L"Співвідношення Відпр. / Зав.", L"(Примітка: сьогодні обнуляється)"
        };
        if (bcp.rfind(L"pl", 0) == 0) return {
            L"Sortuj według:", L"Wybiera kryterium sortowania (Data, Wysyłanie, Pobieranie lub Łącznie). Ponowne kliknięcie nagłówka odwraca kolejność.",
            L"Szczegóły...\tEnter", L"Kopiuj wiersz(e)\tCtrl+C", L"Sortuj według", L"Malejąco (największe / najnowsze)", L"Rosnąco (najmniejsze / najstarsze)", L"Usuń zaznaczone...\tDelete",
            L"Trwale usunąć wpis „%s”?\n\n(Dzisiejszy licznik zostanie wyzerowany.)",
            L"Trwale usunąć zaznaczone wpisy (%d)?",
            L"Szczegóły ruchu", L"Udział względem szczytu", L"Udział w sumie", L"Podział Wysył. / Pobier.", L"(Uwaga: dziś zostanie wyzerowane)"
        };
        if (bcp.rfind(L"tr", 0) == 0) return {
            L"Sırala:", L"Sıralama ölçütünü seçer (Tarih, Yükleme, İndirme veya Toplam). Yönü tersine çevirmek için başlığa tekrar tıklayın.",
            L"Ayrıntılar...\tEnter", L"Satır(lar)ı kopyala\tCtrl+C", L"Sırala", L"Azalan (en büyük / en yeni)", L"Artan (en küçük / en eski)", L"Seçileni sil...\tDelete",
            L"\"%s\" kaydı kalıcı olarak silinsin mi?\n\n(Bugün ise sayaç sıfırlanır.)",
            L"Seçilen %d kayıt kalıcı olarak silinsin mi?",
            L"Trafik Ayrıntıları", L"Tepe değere oranı", L"Toplamdaki pay", L"Yükleme / İndirme oranı", L"(Not: bugünün verisi sıfırlanır)"
        };
        if (bcp.rfind(L"hu", 0) == 0) return {
            L"Rendezés:", L"Kiválasztja a rendezési szempontot (Dátum, Feltöltés, Letöltés vagy Összes). A fejlécre kattintva megfordítható az irány.",
            L"Részletek...\tEnter", L"Sor(ok) másolása\tCtrl+C", L"Rendezés", L"Csökkenő (nagyobb / újabb)", L"Növekvő (kisebb / régebbi)", L"Kijelölt(ek) törlése...\tDelete",
            L"Végleg törli a(z) „%s” bejegyzést?\n\n(Ha a mai nap, a számláló nullázódik.)",
            L"Végleg törli a kijelölt %d bejegyzést?",
            L"Forgalom részletei", L"Csúcsarány", L"Összes arány", L"Fel- / Letöltési arány", L"(Megjegyzés: a mai adat nullázódik)"
        };
        if (bcp.rfind(L"sl", 0) == 0) return {
            L"Razvrsti po:", L"Izbere merilo razvrščanja (Datum, Prenos navzgor, Prenos navzdol ali Skupno). Ponovni klik na glavo obrne vrstni red.",
            L"Podrobnosti...\tEnter", L"Kopiraj vrstico(e)\tCtrl+C", L"Razvrsti po", L"Padajoče (največ / najnovejše)", L"Naraščajoče (najmanj / najstarejše)", L"Izbriši izbrano...\tDelete",
            L"Trajno izbrišem zapis »%s«?\n\n(Današnji števec se ponastavi na nič.)",
            L"Trajno izbrišem izbrane zapise (%d)?",
            L"Podrobnosti prometa", L"Delež glede na vrh", L"Delež v skupnem", L"Razmerje Navzgor / Navzdol", L"(Opomba: današnji dan se ponastavi)"
        };
        if (bcp.rfind(L"he", 0) == 0) return {
            L"מיין לפי:", L"בוחר את עמודת המיון (תאריך, העלאה, הורדה או סה״כ). לחיצה חוזרת על הכותרת הופכת את הכיוון.",
            L"פרטים...\tEnter", L"העתק שורה/ות\tCtrl+C", L"מיין לפי", L"יורד (הגדול / החדש ביותר)", L"עולה (הקטן / הישן ביותר)", L"מחק נבחרים...\tDelete",
            L"למחוק לצמיתות את הרשומה \"%s\"?\n\n(אם זה היום, המונה של היום יאופס.)",
            L"למחוק לצמיתות %d רשומות נבחרות?",
            L"פרטי תעבורה", L"שיעור מהשיא", L"חלק מהסך הכל", L"יחס העלאה / הורדה", L"(הערה: נתוני היום מתאפסים)"
        };
        if (bcp.rfind(L"vi", 0) == 0) return {
            L"Sắp xếp theo:", L"Chọn tiêu chí sắp xếp (Ngày, Tải lên, Tải xuống hoặc Tổng). Nhấp lại tiêu đề cột để đảo chiều.",
            L"Chi tiết...\tEnter", L"Sao chép dòng\tCtrl+C", L"Sắp xếp theo", L"Giảm dần (lớn nhất / mới nhất)", L"Tăng dần (nhỏ nhất / cũ nhất)", L"Xóa mục đã chọn...\tDelete",
            L"Xóa vĩnh viễn bản ghi \"%s\"?\n\n(Nếu là hôm nay, bộ đếm sẽ đặt về 0.)",
            L"Xóa vĩnh viễn %d bản ghi đã chọn?",
            L"Chi tiết lưu lượng", L"Tỷ lệ so với đỉnh", L"Tỷ trọng tổng cộng", L"Tỷ lệ Tải lên / Tải xuống", L"(Lưu ý: dữ liệu hôm nay đặt về 0)"
        };
        if (bcp.rfind(L"ja", 0) == 0) return {
            L"並べ替え:", L"並べ替え基準（日付・アップロード・ダウンロード・合計）を選択します。見出しを再クリックすると昇順/降順を切り替えます。",
            L"詳細...\tEnter", L"行をコピー\tCtrl+C", L"並べ替え", L"降順（大きい / 新しい）", L"昇順（小さい / 古い）", L"選択項目を削除...\tDelete",
            L"「%s」の記録を完全に削除しますか？\n\n（本日の場合はカウンターが 0 に戻ります。）",
            L"選択した %d 件の記録を完全に削除しますか？",
            L"通信量の詳細", L"最大値との比", L"合計に対する割合", L"送信 / 受信比率", L"（注：本日は 0 にリセット）"
        };
        if (bcp.rfind(L"ko", 0) == 0) return {
            L"정렬 기준:", L"정렬 기준(날짜, 업로드, 다운로드, 총 트래픽)을 선택합니다. 머리글을 다시 클릭하면 순서가 반전됩니다.",
            L"상세 정보...\tEnter", L"행 복사\tCtrl+C", L"정렬 기준", L"내림차순 (큰 값 / 최신순)", L"오름차순 (작은 값 / 오래된 순)", L"선택 항목 삭제...\tDelete",
            L"\"%s\" 기록을 영구적으로 삭제하시겠습니까?\n\n(오늘 날짜는 카운터가 0으로 초기화됩니다.)",
            L"선택한 %d개 기록을 영구적으로 삭제하시겠습니까?",
            L"트래픽 상세 정보", L"최대값 대비 비율", L"전체 대비 비중", L"업로드 / 다운로드 비율", L"(참고: 오늘은 0으로 초기화)"
        };
        if (bcp == L"zh-CN") return {
            L"排序方式：", L"选择列表排序依据（日期、上传、下载或总流量）。再次点击列标题可切换升降序。",
            L"详情...\tEnter", L"复制行\tCtrl+C", L"排序方式", L"降序（较大 / 较新）", L"升序（较小 / 较旧）", L"删除所选...\tDelete",
            L"确定要永久删除“%s”的记录吗？\n\n（如果是今天，今日计数将清零。）",
            L"确定要永久删除所选的 %d 条记录吗？",
            L"流量详情", L"占峰值比例", L"占总量比例", L"上传 / 下载占比", L"（注：今日数据将清零）"
        };
        if (bcp == L"zh-TW") return {
            L"排序方式：", L"選擇清單排序依據（日期、上傳、下載或總流量）。再次點選欄標題可切換升降冪。",
            L"詳細資料...\tEnter", L"複製列\tCtrl+C", L"排序方式", L"遞減（較大 / 較新）", L"遞增（較小 / 較舊）", L"刪除所選...\tDelete",
            L"確定要永久刪除「%s」的記錄嗎？\n\n（若為今日，今日計數將歸零。）",
            L"確定要永久刪除所選的 %d 筆記錄嗎？",
            L"流量詳細資料", L"占峰值比例", L"占總量比例", L"上傳 / 下載佔比", L"（註：今日資料將歸零）"
        };
        return {
            L"Sort by:", L"Choose the sort criterion (Date, Upload, Download, or Total Traffic). Click the column header again to toggle direction.",
            L"Details...\tEnter", L"Copy row(s)\tCtrl+C", L"Sort by", L"Descending (largest / newest)", L"Ascending (smallest / oldest)", L"Delete selected...\tDelete",
            L"Permanently delete the record \"%s\"?\n\n(If this is today, today's counter will be reset to zero.)",
            L"Permanently delete the %d selected records?",
            L"Traffic Details", L"Share of peak", L"Share of total", L"Upload / Download split", L"(Note: today resets to zero)"
        };
    }

    struct HistorySortUiTexts
    {
        const wchar_t* dir_newest;
        const wchar_t* dir_oldest;
        const wchar_t* dir_largest;
        const wchar_t* dir_smallest;
        const wchar_t* tip_dir;
        const wchar_t* card_tip1;
        const wchar_t* card_tip2;
        const wchar_t* card_tip3;
    };

    inline HistorySortUiTexts GetHistorySortUiTexts()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR") return {
            L"\u2193 Recente", L"\u2191 Antiga", L"\u2193 Maior", L"\u2191 Menor",
            L"Alterna a direção da ordenação ativa (\u25BC maior/mais recente, \u25B2 menor/mais antiga).",
            L"\u2022 Dica: \"Ordenar por:\" e os títulos Data, Upload, Download e Tráfego Total controlam a mesma ordenação — clique novamente no mesmo título ou no botão de direção para inverter (\u25BC maior/recente, \u25B2 menor/antiga).",
            L"\u2022 Dica: A opção \"Mais antigas primeiro\" define a ordem inicial ao abrir o Histórico por data (desmarcada = mais recentes no topo).",
            L"\u2022 Dica: Clique com o direito em uma linha (ou use Enter / Ctrl+C / Delete) para ver detalhes, copiar ou excluir registros; a coluna Gráfico não é ordenável."
        };
        if (bcp == L"pt-PT") return {
            L"\u2193 Recente", L"\u2191 Antiga", L"\u2193 Maior", L"\u2191 Menor",
            L"Alterna a direção da ordenação ativa (\u25BC maior/mais recente, \u25B2 menor/mais antiga).",
            L"\u2022 Dica: \"Ordenar por:\" e os títulos Data, Upload, Download e Tráfego Total controlam a mesma ordenação — clique novamente no mesmo título ou no botão de direção para inverter (\u25BC maior/recente, \u25B2 menor/antiga).",
            L"\u2022 Dica: A opção \"Mais antigas primeiro\" define a ordem inicial ao abrir o Histórico por data (desmarcada = mais recentes no topo).",
            L"\u2022 Dica: Clique com o botão direito numa linha (ou use Enter / Ctrl+C / Delete) para ver detalhes, copiar ou eliminar registos; a coluna Gráfico não é ordenável."
        };
        if (bcp.rfind(L"es", 0) == 0) return {
            L"\u2193 Reciente", L"\u2191 Antigua", L"\u2193 Mayor", L"\u2191 Menor",
            L"Invierte la dirección de ordenación activa (\u25BC mayor/más reciente, \u25B2 menor/más antigua).",
            L"\u2022 Consejo: \"Ordenar por:\" y los encabezados Fecha, Subida, Descarga y Tráfico total controlan el mismo orden; pulsa de nuevo o usa el botón para invertir (\u25BC mayor/reciente, \u25B2 menor/antigua).",
            L"\u2022 Consejo: \"Más antiguas primero\" define el orden inicial al abrir el Historial por fecha (desmarcada = más recientes arriba).",
            L"\u2022 Consejo: Haz clic derecho en una fila (o usa Enter / Ctrl+C / Delete) para ver detalles, copiar o eliminar; Gráfico no se ordena."
        };
        if (bcp.rfind(L"fr", 0) == 0) return {
            L"\u2193 Récent", L"\u2191 Ancien", L"\u2193 Grand", L"\u2191 Petit",
            L"Inverse le sens du tri actif (\u25BC plus grand/récent, \u25B2 plus petit/ancien).",
            L"\u2022 Astuce : « Trier par : » et les en-têtes Date, Envoi, Téléchargement et Trafic total pilotent le même tri ; recliquez ou utilisez le bouton pour inverser (\u25BC grand/récent, \u25B2 petit/ancien).",
            L"\u2022 Astuce : « Plus anciennes d'abord » définit l'ordre initial par date à l'ouverture (décochée = plus récentes en haut).",
            L"\u2022 Astuce : Clic droit sur une ligne (ou Entrée / Ctrl+C / Suppr) pour les détails, copier ou supprimer ; Graphique n'est pas triable."
        };
        if (bcp.rfind(L"de", 0) == 0) return {
            L"\u2193 Neueste", L"\u2191 Älteste", L"\u2193 Größte", L"\u2191 Kleinste",
            L"Kehrt die aktive Sortierrichtung um (\u25BC größte/neueste, \u25B2 kleinste/älteste).",
            L"\u2022 Tipp: „Sortieren nach:“ und die Spaltenköpfe Datum, Upload, Download und Gesamtverkehr steuern dieselbe Sortierung — erneut klicken oder Richtungstaste nutzen (\u25BC größte/neueste, \u25B2 kleinste/älteste).",
            L"\u2022 Tipp: „Älteste zuerst“ legt die Startreihenfolge beim Öffnen nach Datum fest (aus = neueste oben).",
            L"\u2022 Tipp: Rechtsklick auf eine Zeile (oder Enter / Strg+C / Entf) für Details, Kopieren oder Löschen; Diagramm ist nicht sortierbar."
        };
        if (bcp.rfind(L"it", 0) == 0) return {
            L"\u2193 Recente", L"\u2191 Vecchia", L"\u2193 Maggiore", L"\u2191 Minore",
            L"Inverte la direzione dell'ordinamento attivo (\u25BC maggiore/più recente, \u25B2 minore/più vecchia).",
            L"\u2022 Suggerimento: \"Ordina per:\" e le intestazioni Data, Upload, Download e Traffico totale condividono lo stesso ordinamento; riclicca o usa il pulsante per invertire (\u25BC maggiore/recente, \u25B2 minore/vecchia).",
            L"\u2022 Suggerimento: \"Più vecchie prima\" imposta l'ordine iniziale per data all'apertura (deselezionata = più recenti in alto).",
            L"\u2022 Suggerimento: Clic destro su una riga (o Invio / Ctrl+C / Canc) per dettagli, copia o eliminazione; Grafico non è ordinabile."
        };
        if (bcp.rfind(L"nl", 0) == 0) return {
            L"\u2193 Nieuwste", L"\u2191 Oudste", L"\u2193 Grootste", L"\u2191 Kleinste",
            L"Keert de actieve sorteerrichting om (\u25BC grootste/nieuwste, \u25B2 kleinste/oudste).",
            L"\u2022 Tip: \"Sorteren op:\" en de koppen Datum, Upload, Download en Totaal verkeer sturen dezelfde sortering aan; klik nogmaals of gebruik de richtingsknop (\u25BC grootste/nieuwste, \u25B2 kleinste/oudste).",
            L"\u2022 Tip: \"Oudste eerst\" bepaalt de beginvolgorde op datum bij het openen (uit = nieuwste bovenaan).",
            L"\u2022 Tip: Rechtsklik op een rij (of Enter / Ctrl+C / Delete) voor details, kopiëren of verwijderen; Grafiek is niet sorteerbaar."
        };
        if (bcp.rfind(L"ru", 0) == 0) return {
            L"\u2193 Новые", L"\u2191 Старые", L"\u2193 Больше", L"\u2191 Меньше",
            L"Меняет направление сортировки (\u25BC больше/новее, \u25B2 меньше/старее).",
            L"\u2022 Совет: «Сортировка:» и заголовки Дата, Отправка, Загрузка и Всего управляют одной сортировкой — нажмите повторно или кнопку направления для разворота (\u25BC больше/новее, \u25B2 меньше/старее).",
            L"\u2022 Совет: «Сначала старые» задаёт только начальный порядок дат при открытии (снято = сначала новые).",
            L"\u2022 Совет: ПКМ по строке (или Enter / Ctrl+C / Delete) — подробности, копирование и удаление; График не сортируется."
        };
        if (bcp.rfind(L"uk", 0) == 0) return {
            L"\u2193 Новіші", L"\u2191 Старіші", L"\u2193 Більше", L"\u2191 Менше",
            L"Змінює напрямок сортування (\u25BC більше/новіші, \u25B2 менше/старіші).",
            L"\u2022 Порада: «Сортування:» і заголовки Дата, Відправлення, Завантаження й Всього керують одним сортуванням — натисніть ще раз або кнопку напрямку (\u25BC більше/новіші, \u25B2 менше/старіші).",
            L"\u2022 Порада: «Спочатку старі» визначає початковий порядок дат під час відкриття (знято = спочатку нові).",
            L"\u2022 Порада: ПКМ по рядку (або Enter / Ctrl+C / Delete) — деталі, копіювання та видалення; Графік не сортується."
        };
        if (bcp.rfind(L"pl", 0) == 0) return {
            L"\u2193 Najnowsze", L"\u2191 Najstarsze", L"\u2193 Największe", L"\u2191 Najmniejsze",
            L"Odwraca aktywny kierunek sortowania (\u25BC największe/najnowsze, \u25B2 najmniejsze/najstarsze).",
            L"\u2022 Wskazówka: „Sortuj według:” i nagłówki Data, Wysyłanie, Pobieranie oraz Łącznie sterują tym samym sortowaniem — kliknij ponownie lub użyj przycisku kierunku (\u25BC największe/najnowsze, \u25B2 najmniejsze/najstarsze).",
            L"\u2022 Wskazówka: „Najstarsze najpierw” ustawia domyślną kolejność dat przy otwarciu (odznaczone = najnowsze u góry).",
            L"\u2022 Wskazówka: PPM na wierszu (lub Enter / Ctrl+C / Delete) — szczegóły, kopiowanie i usuwanie; Wykres nie jest sortowalny."
        };
        if (bcp.rfind(L"tr", 0) == 0) return {
            L"\u2193 Yeni", L"\u2191 Eski", L"\u2193 Büyük", L"\u2191 Küçük",
            L"Etkin sıralama yönünü tersine çevirir (\u25BC büyük/yeni, \u25B2 küçük/eski).",
            L"\u2022 İpucu: \"Sırala:\" ile Tarih, Yükleme, İndirme ve Toplam başlıkları aynı sıralamayı kontrol eder; ters çevirmek için tekrar tıklayın veya yön düğmesini kullanın (\u25BC büyük/yeni, \u25B2 küçük/eski).",
            L"\u2022 İpucu: \"Önce en eskiler\" yalnızca açılıştaki tarih sırasını belirler (işaretsiz = en yeniler üstte).",
            L"\u2022 İpucu: Ayrıntılar, kopyalama veya silme için satıra sağ tıklayın (veya Enter / Ctrl+C / Delete); Grafik sıralanmaz."
        };
        if (bcp.rfind(L"hu", 0) == 0) return {
            L"\u2193 Újabb", L"\u2191 Régebbi", L"\u2193 Nagyobb", L"\u2191 Kisebb",
            L"Megfordítja az aktív rendezési irányt (\u25BC nagyobb/újabb, \u25B2 kisebb/régebbi).",
            L"\u2022 Tipp: A „Rendezés:” és a Dátum, Feltöltés, Letöltés, Összes fejlécek ugyanazt a rendezést vezérlik — kattintson újra vagy használja az iránygombot (\u25BC nagyobb/újabb, \u25B2 kisebb/régebbi).",
            L"\u2022 Tipp: A „Legrégebbiek elöl” csak a megnyitáskori dátumsorrendet adja meg (nincs jelölve = legújabbak felül).",
            L"\u2022 Tipp: Jobb klikk egy soron (vagy Enter / Ctrl+C / Delete) — részletek, másolás vagy törlés; a Grafikon nem rendezhető."
        };
        if (bcp.rfind(L"sl", 0) == 0) return {
            L"\u2193 Novejše", L"\u2191 Starejše", L"\u2193 Večje", L"\u2191 Manjše",
            L"Obrne aktivno smer razvrščanja (\u25BC večje/novejše, \u25B2 manjše/starejše).",
            L"\u2022 Namig: »Razvrsti po:« in glave Datum, Prenos navzgor, Prenos navzdol ter Skupno nadzorujejo isto razvrščanje — kliknite znova ali uporabite gumb smeri (\u25BC večje/novejše, \u25B2 manjše/starejše).",
            L"\u2022 Namig: »Najstarejše najprej« določa le začetni vrstni red datumov ob odprtju (neoznačeno = najnovejše na vrhu).",
            L"\u2022 Namig: Desni klik na vrstico (ali Enter / Ctrl+C / Delete) za podrobnosti, kopiranje ali brisanje; Graf ni razvrstljiv."
        };
        if (bcp.rfind(L"he", 0) == 0) return {
            L"\u2193 חדש", L"\u2191 ישן", L"\u2193 גדול", L"\u2191 קטן",
            L"הופך את כיוון המיון הפעיל (\u25BC גדול/חדש, \u25B2 קטן/ישן).",
            L"\u2022 טיפ: \"מיין לפי:\" והכותרות תאריך, העלאה, הורדה וסה״כ שולטים באותו מיון — לחצו שוב או על כפתור הכיוון להיפוך (\u25BC גדול/חדש, \u25B2 קטן/ישן).",
            L"\u2022 טיפ: \"הישנות קודם\" קובע את הסדר ההתחלתי לפי תאריך בפתיחה (לא מסומן = החדשים למעלה).",
            L"\u2022 טיפ: קליק ימני על שורה (או Enter / Ctrl+C / Delete) לפרטים, העתקה או מחיקה; עמודת תרשים אינה ממוינת."
        };
        if (bcp.rfind(L"vi", 0) == 0) return {
            L"\u2193 Mới", L"\u2191 Cũ", L"\u2193 Lớn", L"\u2191 Nhỏ",
            L"Đảo chiều sắp xếp hiện tại (\u25BC lớn/mới, \u25B2 nhỏ/cũ).",
            L"\u2022 Mẹo: \"Sắp xếp theo:\" và các tiêu đề Ngày, Tải lên, Tải xuống, Tổng cùng điều khiển một kiểu sắp xếp — nhấp lại hoặc dùng nút hướng để đảo (\u25BC lớn/mới, \u25B2 nhỏ/cũ).",
            L"\u2022 Mẹo: \"Cũ nhất trước\" chỉ đặt thứ tự ngày mặc định khi mở (bỏ chọn = mới nhất ở trên).",
            L"\u2022 Mẹo: Nhấp chuột phải vào dòng (hoặc Enter / Ctrl+C / Delete) để xem chi tiết, sao chép hoặc xóa; Biểu đồ không sắp xếp."
        };
        if (bcp.rfind(L"ja", 0) == 0) return {
            L"\u2193 新しい", L"\u2191 古い", L"\u2193 大きい", L"\u2191 小さい",
            L"現在の並べ替え方向を切り替えます（\u25BC 大きい/新しい、\u25B2 小さい/古い）。",
            L"\u2022 ヒント:「並べ替え:」と日付・送信・受信・合計の見出しは同じ並べ替えを連動制御します。再クリックまたは方向ボタンで反転（\u25BC 大/新、\u25B2 小/古）。",
            L"\u2022 ヒント:「古い順に表示」は起動時の日付順のみを指定します（未チェック = 新しい順）。",
            L"\u2022 ヒント: 行を右クリック（または Enter / Ctrl+C / Delete）で詳細・コピー・削除が可能。グラフ列は並べ替え対象外です。"
        };
        if (bcp.rfind(L"ko", 0) == 0) return {
            L"\u2193 최신", L"\u2191 오래된", L"\u2193 큰값", L"\u2191 작은값",
            L"현재 정렬 방향을 전환합니다(\u25BC 큰 값/최신, \u25B2 작은 값/오래된 순).",
            L"\u2022 팁: \"정렬 기준:\"과 날짜·업로드·다운로드·총 트래픽 머리글은 동일한 정렬을 함께 제어합니다. 다시 클릭하거나 방향 버튼으로 반전(\u25BC 큼/최신, \u25B2 작음/오래됨).",
            L"\u2022 팁: \"오래된 순으로\"는 창을 열 때의 초기 날짜 순서만 설정합니다(해제 = 최신이 위).",
            L"\u2022 팁: 행을 우클릭(또는 Enter / Ctrl+C / Delete)하여 상세 정보·복사·삭제할 수 있으며, 그래프 열은 정렬되지 않습니다."
        };
        if (bcp == L"zh-CN") return {
            L"\u2193 较新", L"\u2191 较旧", L"\u2193 较大", L"\u2191 较小",
            L"切换当前排序方向（\u25BC 较大/较新，\u25B2 较小/较旧）。",
            L"\u2022 提示：“排序方式：”与日期、上传、下载、总流量列标题联动控制同一排序；再次点击或点方向按钮即可反转（\u25BC 大/新，\u25B2 小/旧）。",
            L"\u2022 提示：“最旧优先”仅设定打开历史记录时的默认日期顺序（不勾选 = 最新在顶部）。",
            L"\u2022 提示：右键单击行（或按 Enter / Ctrl+C / Delete）可查看详情、复制或删除记录；图表列不支持排序。"
        };
        if (bcp == L"zh-TW") return {
            L"\u2193 較新", L"\u2191 較舊", L"\u2193 較大", L"\u2191 較小",
            L"切換目前排序方向（\u25BC 較大/較新，\u25B2 較小/較舊）。",
            L"\u2022 提示：「排序方式：」與日期、上傳、下載、總流量欄標題連動控制同一排序；再點一次或按方向鈕即可反轉（\u25BC 大/新，\u25B2 小/舊）。",
            L"\u2022 提示：「最舊優先」僅設定開啟歷史記錄時的預設日期順序（未勾選 = 最新在頂部）。",
            L"\u2022 提示：右鍵點選資料列（或按 Enter / Ctrl+C / Delete）可檢視詳情、複製或刪除記錄；圖表欄不支援排序。"
        };
        return {
            L"\u2193 Newest", L"\u2191 Oldest", L"\u2193 Largest", L"\u2191 Smallest",
            L"Toggles the active sort direction (\u25BC largest/newest, \u25B2 smallest/oldest).",
            L"\u2022 Tip: \"Sort by:\" and the Date, Upload, Download, and Total Traffic headers control the same sort — click again or use the direction button to reverse (\u25BC largest/newest, \u25B2 smallest/oldest).",
            L"\u2022 Tip: \"Oldest first\" sets only the initial date order when opening History (unchecked = newest at top).",
            L"\u2022 Tip: Right-click any row (or press Enter / Ctrl+C / Delete) for details, copy, or delete; the Chart column is not sortable."
        };
    }

    struct HistoryColumnTexts
    {
        const wchar_t* btn_columns;
        const wchar_t* menu_show_all;
        const wchar_t* tip_columns;
    };

    inline HistoryColumnTexts GetHistoryColumnTexts()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR") return {
            L"Colunas \u25B8", L"Mostrar todas as colunas",
            L"Escolha quais colunas exibir ou ocultar no Hist\u00F3rico de Tr\u00E1fego (ao menos uma permanece vis\u00EDvel)."
        };
        if (bcp == L"pt-PT") return {
            L"Colunas \u25B8", L"Mostrar todas as colunas",
            L"Escolha quais colunas mostrar ou ocultar no Hist\u00F3rico de Tr\u00E1fego (pelo menos uma fica vis\u00EDvel)."
        };
        if (bcp.rfind(L"es", 0) == 0) return {
            L"Columnas \u25B8", L"Mostrar todas las columnas",
            L"Elige qu\u00E9 columnas mostrar u ocultar en el Historial de Tr\u00E1fico (al menos una sigue visible)."
        };
        if (bcp.rfind(L"fr", 0) == 0) return {
            L"Colonnes \u25B8", L"Afficher toutes les colonnes",
            L"Choisissez les colonnes \u00E0 afficher ou masquer dans l'Historique du trafic (au moins une reste visible)."
        };
        if (bcp.rfind(L"de", 0) == 0) return {
            L"Spalten \u25B8", L"Alle Spalten anzeigen",
            L"W\u00E4hlen Sie, welche Spalten im Datenverkehrsverlauf angezeigt oder ausgeblendet werden (mindestens eine bleibt sichtbar)."
        };
        if (bcp.rfind(L"it", 0) == 0) return {
            L"Colonne \u25B8", L"Mostra tutte le colonne",
            L"Scegli quali colonne mostrare o nascondere nella Cronologia traffico (almeno una resta visibile)."
        };
        if (bcp.rfind(L"nl", 0) == 0) return {
            L"Kolommen \u25B8", L"Alle kolommen tonen",
            L"Kies welke kolommen worden getoond of verborgen in de Verkeersgeschiedenis (minstens \u00E9\u00E9n blijft zichtbaar)."
        };
        if (bcp.rfind(L"ru", 0) == 0) return {
            L"\u0421\u0442\u043E\u043B\u0431\u0446\u044B \u25B8", L"\u041F\u043E\u043A\u0430\u0437\u0430\u0442\u044C \u0432\u0441\u0435 \u0441\u0442\u043E\u043B\u0431\u0446\u044B",
            L"\u0412\u044B\u0431\u0435\u0440\u0438\u0442\u0435, \u043A\u0430\u043A\u0438\u0435 \u0441\u0442\u043E\u043B\u0431\u0446\u044B \u043F\u043E\u043A\u0430\u0437\u044B\u0432\u0430\u0442\u044C \u0432 \u0438\u0441\u0442\u043E\u0440\u0438\u0438 \u0442\u0440\u0430\u0444\u0438\u043A\u0430 (\u043C\u0438\u043D\u0438\u043C\u0443\u043C \u043E\u0434\u0438\u043D \u043E\u0441\u0442\u0430\u0451\u0442\u0441\u044F \u0432\u0438\u0434\u0438\u043C\u044B\u043C)."
        };
        if (bcp.rfind(L"uk", 0) == 0) return {
            L"\u0421\u0442\u043E\u0432\u043F\u0446\u0456 \u25B8", L"\u041F\u043E\u043A\u0430\u0437\u0430\u0442\u0438 \u0432\u0441\u0456 \u0441\u0442\u043E\u0432\u043F\u0446\u0456",
            L"\u0412\u0438\u0431\u0435\u0440\u0456\u0442\u044C \u0441\u0442\u043E\u0432\u043F\u0446\u0456 \u0434\u043B\u044F \u043F\u043E\u043A\u0430\u0437\u0443 \u0432 \u0456\u0441\u0442\u043E\u0440\u0456\u0457 \u0442\u0440\u0430\u0444\u0456\u043A\u0443 (\u0449\u043E\u043D\u0430\u0439\u043C\u0435\u043D\u0448\u0435 \u043E\u0434\u0438\u043D \u0437\u0430\u043B\u0438\u0448\u0430\u0454\u0442\u044C\u0441\u044F \u0432\u0438\u0434\u0438\u043C\u0438\u043C)."
        };
        if (bcp.rfind(L"pl", 0) == 0) return {
            L"Kolumny \u25B8", L"Poka\u017C wszystkie kolumny",
            L"Wybierz kolumny do pokazania lub ukrycia w Historii ruchu (co najmniej jedna pozostanie widoczna)."
        };
        if (bcp.rfind(L"tr", 0) == 0) return {
            L"S\u00FCtunlar \u25B8", L"T\u00FCm s\u00FCtunlar\u0131 g\u00F6ster",
            L"Trafik ge\u00E7mi\u015Finde hangi s\u00FCtunlar\u0131n g\u00F6sterilece\u011Fini se\u00E7in (en az biri g\u00F6r\u00FCn\u00FCr kal\u0131r)."
        };
        if (bcp.rfind(L"hu", 0) == 0) return {
            L"Oszlopok \u25B8", L"Minden oszlop megjelen\u00EDt\u00E9se",
            L"V\u00E1lassza ki a Forgalmi el\u0151zm\u00E9nyek l\u00E1that\u00F3 oszlopait (legal\u00E1bb egy l\u00E1that\u00F3 marad)."
        };
        if (bcp.rfind(L"sl", 0) == 0) return {
            L"Stolpci \u25B8", L"Prika\u017Ei vse stolpce",
            L"Izberite stolpce za prikaz ali skrivanje v zgodovini prometa (vsaj eden ostane viden)."
        };
        if (bcp.rfind(L"he", 0) == 0) return {
            L"\u05E2\u05DE\u05D5\u05D3\u05D5\u05EA \u25B8", L"\u05D4\u05E6\u05D2 \u05D0\u05EA \u05DB\u05DC \u05D4\u05E2\u05DE\u05D5\u05D3\u05D5\u05EA",
            L"\u05D1\u05D7\u05E8 \u05D0\u05D9\u05D6\u05D5 \u05E2\u05DE\u05D5\u05D3\u05D5\u05EA \u05DC\u05D4\u05E6\u05D9\u05D2 \u05D0\u05D5 \u05DC\u05D4\u05E1\u05EA\u05D9\u05E8 (\u05DC\u05E4\u05D7\u05D5\u05EA \u05D0\u05D7\u05EA \u05E0\u05E9\u05D0\u05E8\u05EA \u05D2\u05DC\u05D5\u05D9\u05D4)."
        };
        if (bcp.rfind(L"vi", 0) == 0) return {
            L"C\u1ED9t \u25B8", L"Hi\u1EC7n t\u1EA5t c\u1EA3 c\u00E1c c\u1ED9t",
            L"Ch\u1ECDn c\u1ED9t hi\u1EC3n th\u1ECB ho\u1EB7c \u1EA9n trong L\u1ECBch s\u1EED l\u01B0u l\u01B0\u1EE3ng (\u00EDt nh\u1EA5t m\u1ED9t c\u1ED9t lu\u00F4n hi\u1EC3n th\u1ECB)."
        };
        if (bcp.rfind(L"ja", 0) == 0) return {
            L"\u5217 \u25B8", L"\u3059\u3079\u3066\u306E\u5217\u3092\u8868\u793A",
            L"\u901A\u4FE1\u5C65\u6B74\u3067\u8868\u793A/\u975E\u8868\u793A\u306B\u3059\u308B\u5217\u3092\u9078\u629E\u3057\u307E\u3059\uFF08\u6700\u4F4E 1 \u5217\u306F\u8868\u793A\uFF09\u3002"
        };
        if (bcp.rfind(L"ko", 0) == 0) return {
            L"\uC5F4 \u25B8", L"\uBAA8\uB4E0 \uC5F4 \uD45C\uC2DC",
            L"\uD2B8\uB798\uD53D \uAE30\uB85D\uC5D0\uC11C \uD45C\uC2DC\uD558\uAC70\uB098 \uC228\uAE38 \uC5F4\uC744 \uC120\uD0DD\uD569\uB2C8\uB2E4(\uCD5C\uC18C 1\uAC1C \uC720\uC9C0)."
        };
        if (bcp == L"zh-CN") return {
            L"\u5217 \u25B8", L"\u663E\u793A\u6240\u6709\u5217",
            L"\u9009\u62E9\u5728\u5386\u53F2\u6D41\u91CF\u4E2D\u663E\u793A\u6216\u9690\u85CF\u7684\u5217\uFF08\u81F3\u5C11\u4FDD\u7559\u4E00\u5217\u53EF\u89C1\uFF09\u3002"
        };
        if (bcp == L"zh-TW") return {
            L"\u6B04 \u25B8", L"\u986F\u793A\u6240\u6709\u6B04",
            L"\u9078\u64C7\u5728\u6B77\u53F2\u6D41\u91CF\u4E2D\u986F\u793A\u6216\u96B1\u85CF\u7684\u6B04\uFF08\u81F3\u5C11\u4FDD\u7559\u4E00\u6B04\u53EF\u898B\uFF09\u3002"
        };
        return {
            L"Columns \u25B8", L"Show all columns",
            L"Choose which columns to show or hide in Traffic History (at least one remains visible)."
        };
    }

    struct HistoryCalendarStatsTexts
    {
        const wchar_t* title_summary;
        const wchar_t* lbl_active_days;
        const wchar_t* lbl_daily_avg;
        const wchar_t* lbl_peak_day;
        const wchar_t* lbl_low_day;
        const wchar_t* lbl_prev_month;
        const wchar_t* word_days;
        const wchar_t* tip_line;
    };

    inline HistoryCalendarStatsTexts GetHistoryCalendarStatsTexts()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR" || bcp == L"pt-PT") return {
            L"Resumo do M\u00EAs", L"Dias ativos:", L"M\u00E9dia di\u00E1ria:", L"Dia de pico:", L"Menor dia:", L"M\u00EAs anterior:", L"dias",
            L"\u2022 Dica: Passe o mouse sobre um dia para ver detalhes, use \u2190/\u2192 ou a roda do mouse para mudar de m\u00EAs e \u2261 para voltar a hoje."
        };
        if (bcp.rfind(L"es", 0) == 0) return {
            L"Resumen del Mes", L"D\u00EDas activos:", L"Promedio diario:", L"D\u00EDa pico:", L"Menor d\u00EDa:", L"Mes anterior:", L"d\u00EDas",
            L"\u2022 Consejo: Pasa el cursor por un d\u00EDa para detalles, usa \u2190/\u2192 o la rueda del rat\u00F3n para cambiar de mes y \u2261 para ir a hoy."
        };
        if (bcp.rfind(L"fr", 0) == 0) return {
            L"R\u00E9sum\u00E9 du Mois", L"Jours actifs :", L"Moy. journali\u00E8re :", L"Jour de pic :", L"Jour min. :", L"Mois pr\u00E9c. :", L"j",
            L"\u2022 Astuce : Survolez un jour pour les d\u00E9tails, utilisez \u2190/\u2192 ou la molette pour changer de mois et \u2261 pour revenir \u00E0 aujourd'hui."
        };
        if (bcp.rfind(L"de", 0) == 0) return {
            L"Monats\u00FCbersicht", L"Aktive Tage:", L"Tagesdurchschnitt:", L"Spitzentag:", L"Niedrigster Tag:", L"Vormonat:", L"T.",
            L"\u2022 Tipp: Maus \u00FCber einen Tag f\u00FCr Details, \u2190/\u2192 oder Mausrad zum Monatswechsel, \u2261 f\u00FCr heute."
        };
        if (bcp.rfind(L"it", 0) == 0) return {
            L"Riepilogo del Mese", L"Giorni attivi:", L"Media giornaliera:", L"Giorno di picco:", L"Giorno min.:", L"Mese prec.:", L"gg",
            L"\u2022 Suggerimento: Passa il mouse su un giorno per i dettagli, usa \u2190/\u2192 o la rotellina per cambiare mese e \u2261 per tornare a oggi."
        };
        if (bcp.rfind(L"nl", 0) == 0) return {
            L"Maandoverzicht", L"Actieve dagen:", L"Daggemiddelde:", L"Piekdag:", L"Laagste dag:", L"Vorige maand:", L"d",
            L"\u2022 Tip: Beweeg over een dag voor details, gebruik \u2190/\u2192 of het muiswiel voor andere maanden en \u2261 voor vandaag."
        };
        if (bcp.rfind(L"ru", 0) == 0) return {
            L"\u0421\u0432\u043E\u0434\u043A\u0430 \u0437\u0430 \u043C\u0435\u0441\u044F\u0446", L"\u0410\u043A\u0442\u0438\u0432\u043D\u044B\u0445 \u0434\u043D\u0435\u0439:", L"\u0412 \u0441\u0440\u0435\u0434\u043D\u0435\u043C/\u0434\u0435\u043D\u044C:", L"\u041F\u0438\u043A\u043E\u0432\u044B\u0439 \u0434\u0435\u043D\u044C:", L"\u041C\u0438\u043D. \u0434\u0435\u043D\u044C:", L"\u041F\u0440\u043E\u0448\u043B\u044B\u0439 \u043C\u0435\u0441.:", L"\u0434\u043D.",
            L"\u2022 \u0421\u043E\u0432\u0435\u0442: \u041D\u0430\u0432\u0435\u0434\u0438\u0442\u0435 \u043D\u0430 \u0434\u0435\u043D\u044C \u0434\u043B\u044F \u043F\u043E\u0434\u0440\u043E\u0431\u043D\u043E\u0441\u0442\u0435\u0439, \u0438\u0441\u043F\u043E\u043B\u044C\u0437\u0443\u0439\u0442\u0435 \u2190/\u2192 \u0438\u043B\u0438 \u043A\u043E\u043B\u0435\u0441\u043E \u043C\u044B\u0448\u0438 \u0438 \u2261 \u0434\u043B\u044F \u043F\u0435\u0440\u0435\u0445\u043E\u0434\u0430 \u043A \u0441\u0435\u0433\u043E\u0434\u043D\u044F."
        };
        if (bcp.rfind(L"uk", 0) == 0) return {
            L"\u041F\u0456\u0434\u0441\u0443\u043C\u043E\u043A \u043C\u0456\u0441\u044F\u0446\u044F", L"\u0410\u043A\u0442\u0438\u0432\u043D\u0438\u0445 \u0434\u043D\u0456\u0432:", L"\u0421\u0435\u0440\u0435\u0434\u043D\u0454/\u0434\u0435\u043D\u044C:", L"\u041F\u0456\u043A\u043E\u0432\u0438\u0439 \u0434\u0435\u043D\u044C:", L"\u041C\u0456\u043D. \u0434\u0435\u043D\u044C:", L"\u041F\u043E\u043F. \u043C\u0456\u0441\u044F\u0446\u044C:", L"\u0434\u043D.",
            L"\u2022 \u041F\u0456\u0434\u043A\u0430\u0437\u043A\u0430: \u041D\u0430\u0432\u0435\u0434\u0456\u0442\u044C \u043D\u0430 \u0434\u0435\u043D\u044C \u0434\u043B\u044F \u0434\u0435\u0442\u0430\u043B\u0435\u0439, \u0432\u0438\u043A\u043E\u0440\u0438\u0441\u0442\u043E\u0432\u0443\u0439\u0442\u0435 \u2190/\u2192 \u0430\u0431\u043E \u043A\u043E\u043B\u0435\u0441\u043E \u0442\u0430 \u2261 \u0434\u043B\u044F \u0441\u044C\u043E\u0433\u043E\u0434\u043D\u0456."
        };
        if (bcp.rfind(L"pl", 0) == 0) return {
            L"Podsumowanie Miesi\u0105ca", L"Aktywne dni:", L"\u015Arednia dzienna:", L"Szczytowy dzie\u0144:", L"Najmniejszy dzie\u0144:", L"Poprz. mies.:", L"dni",
            L"\u2022 Wskaz\u00F3wka: Najed\u017A na dzie\u0144 po szczeg\u00F3\u0142y, u\u017Cyj \u2190/\u2192 lub k\u00F3\u0142ka myszy do zmiany miesi\u0105ca i \u2261 aby wr\u00F3ci\u0107 do dzi\u015B."
        };
        if (bcp.rfind(L"tr", 0) == 0) return {
            L"Ayl\u0131k \u00D6zet", L"Aktif g\u00FCn:", L"G\u00FCnl\u00FCk ort.:", L"Zirve g\u00FCn:", L"En d\u00FC\u015F\u00FCk g\u00FCn:", L"\u00D6nceki ay:", L"g\u00FCn",
            L"\u2022 \u0130pucu: Ayr\u0131nt\u0131lar i\u00E7in g\u00FCn\u00FCn \u00FCzerine gelin, ay de\u011Fi\u015Ftirmek i\u00E7in \u2190/\u2192 veya fare tekerle\u011Fini, bug\u00FCn i\u00E7in \u2261 kullan\u0131n."
        };
        if (bcp.rfind(L"hu", 0) == 0) return {
            L"Havi \u00D6sszegz\u00E9s", L"Akt\u00EDv napok:", L"Napi \u00E1tlag:", L"Cs\u00FAcsnap:", L"Legalacsonyabb:", L"El\u0151z\u0151 h\u00F3nap:", L"nap",
            L"\u2022 Tipp: Vigye az egeret egy nap f\u00F6l\u00E9 a r\u00E9szletek\u00E9rt, haszn\u00E1lja a \u2190/\u2192 vagy g\u00F6rg\u0151t, \u00E9s a \u2261 gombot a mai naphoz."
        };
        if (bcp.rfind(L"sl", 0) == 0) return {
            L"Mese\u010Dni Povzetek", L"Aktivni dnevi:", L"Dnevno povpr.:", L"Najvi\u0161ji dan:", L"Najni\u017Eji dan:", L"Prej\u0161nji mesec:", L"dni",
            L"\u2022 Namig: Z mi\u0161ko nad dnevom za podrobnosti, \u2190/\u2192 ali kolesce za menjavo meseca in \u2261 za skok na danes."
        };
        if (bcp.rfind(L"he", 0) == 0) return {
            L"\u05E1\u05D9\u05DB\u05D5\u05DD \u05D7\u05D5\u05D3\u05E9\u05D9", L"\u05D9\u05DE\u05D9\u05DD \u05E4\u05E2\u05D9\u05DC\u05D9\u05DD:", L"\u05DE\u05DE\u05D5\u05E6\u05E2 \u05D9\u05D5\u05DE\u05D9:", L"\u05D9\u05D5\u05DD \u05E9\u05D9\u05D0:", L"\u05D9\u05D5\u05DD \u05E0\u05DE\u05D5\u05DA:", L"\u05D7\u05D5\u05D3\u05E9 \u05E7\u05D5\u05D3\u05DD:", L"\u05D9\u05DE\u05D9\u05DD",
            L"\u2022 \u05E2\u05E6\u05D4: \u05E8\u05D7\u05E3 \u05DE\u05E2\u05DC \u05D9\u05D5\u05DD \u05DC\u05E4\u05E8\u05D8\u05D9\u05DD, \u05D4\u05E9\u05EA\u05DE\u05E9 \u05D1-\u2190/\u2192 \u05D0\u05D5 \u05D1\u05D2\u05DC\u05D2\u05DC\u05EA \u05D5\u05D1-\u2261 \u05DC\u05DE\u05E2\u05D1\u05E8 \u05DC\u05D4\u05D9\u05D5\u05DD."
        };
        if (bcp.rfind(L"vi", 0) == 0) return {
            L"T\u1ED5ng quan Th\u00E1ng", L"Ng\u00E0y ho\u1EA1t \u0111\u1ED9ng:", L"Trung b\u00ECnh/ng\u00E0y:", L"Ng\u00E0y cao nh\u1EA5t:", L"Ng\u00E0y th\u1EA5p nh\u1EA5t:", L"Th\u00E1ng tr\u01B0\u1EDBc:", L"ng\u00E0y",
            L"\u2022 M\u1EB9o: Di chu\u1ED9t v\u00E0o ng\u00E0y \u0111\u1EC3 xem chi ti\u1EBFt, d\u00F9ng \u2190/\u2192 ho\u1EB7c con l\u0103n \u0111\u1EC3 \u0111\u1ED5i th\u00E1ng v\u00E0 \u2261 v\u1EC1 h\u00F4m nay."
        };
        if (bcp.rfind(L"ja", 0) == 0) return {
            L"\u6708\u9593\u30B5\u30DE\u30EA\u30FC", L"\u8A18\u9332\u65E5\u6570:", L"1\u65E5\u5E73\u5747:", L"\u30D4\u30FC\u30AF\u65E5:", L"\u6700\u5C0F\u65E5:", L"\u524D\u6708\u6BD4:", L"\u65E5",
            L"\u2022 \u30D2\u30F3\u30C8: \u65E5\u4ED8\u306B\u30DE\u30A6\u30B9\u3092\u5408\u308F\u305B\u308B\u3068\u8A73\u7D30\u8868\u793A\u3002\u2190/\u2192 \u3084\u30DB\u30A4\u30FC\u30EB\u3067\u6708\u3092\u5207\u308A\u66FF\u3048\u3001\u2261 \u3067\u4ECA\u65E5\u3078\u623B\u308C\u307E\u3059\u3002"
        };
        if (bcp.rfind(L"ko", 0) == 0) return {
            L"\uC6D4\uAC04 \uC694\uC57D", L"\uAE30\uB85D \uC77C\uC218:", L"\uC77C \uD3C9\uADE0:", L"\uCD5C\uACE0 \uC77C:", L"\uCD5C\uC800 \uC77C:", L"\uC804\uC6D4 \uB300\uBE44:", L"\uC77C",
            L"\u2022 \uD301: \uB0A0\uC9DC\uC5D0 \uB9C8\uC6B0\uC2A4\uB97C \uC62C\uB824 \uC0C1\uC138 \uC815\uBCF4\uB97C \uBCF4\uACE0, \u2190/\u2192 \uB610\uB294 \uD720\uB85C \uC6D4 \uC774\uB3D9, \u2261 \uB85C \uC624\uB298\uB85C \uC774\uB3D9\uD569\uB2C8\uB2E4."
        };
        if (bcp == L"zh-CN") return {
            L"\u672C\u6708\u6458\u8981", L"\u6D3B\u8DC3\u5929\u6570\uFF1A", L"\u65E5\u5747\u6D41\u91CF\uFF1A", L"\u5CF0\u503C\u65E5\u671F\uFF1A", L"\u6700\u4F4E\u65E5\u671F\uFF1A", L"\u8F83\u4E0A\u6708\uFF1A", L"\u5929",
            L"\u2022 \u63D0\u793A\uFF1A\u60AC\u505C\u5728\u65E5\u671F\u4E0A\u67E5\u770B\u8BE6\u60C5\uFF0C\u4F7F\u7528 \u2190/\u2192 \u6216\u6EDA\u8F6E\u5207\u6362\u6708\u4EFD\uFF0C\u70B9\u51FB \u2261 \u8FD4\u56DE\u4ECA\u5929\u3002"
        };
        if (bcp == L"zh-TW") return {
            L"\u672C\u6708\u6458\u8981", L"\u6D3B\u8E8D\u5929\u6578\uFF1A", L"\u65E5\u5747\u6D41\u91CF\uFF1A", L"\u5CF0\u503C\u65E5\u671F\uFF1A", L"\u6700\u4F4E\u65E5\u671F\uFF1A", L"\u8F03\u4E0A\u6708\uFF1A", L"\u5929",
            L"\u2022 \u63D0\u793A\uFF1A\u61F8\u505C\u5728\u65E5\u671F\u4E0A\u6AA2\u8996\u8A73\u60C5\uFF0C\u4F7F\u7528 \u2190/\u2192 \u6216\u6EFE\u8F2A\u5207\u63DB\u6708\u4EFD\uFF0C\u9EDE\u9078 \u2261 \u8FD4\u56DE\u4ECA\u5929\u3002"
        };
        return {
            L"Month Summary", L"Active days:", L"Daily avg:", L"Peak day:", L"Lowest day:", L"Prev month:", L"days",
            L"\u2022 Tip: Hover a day for details, use \u2190/\u2192 or the mouse wheel to switch months, and \u2261 to jump to today."
        };
    }

    struct AutoRunTips
    {
        const wchar_t* chk_autorun;
        const wchar_t* btn_reset;
        const wchar_t* radio_registry;
        const wchar_t* radio_task;
    };

    inline AutoRunTips GetAutoRunTips()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR" || bcp == L"pt-PT") return {
            L"Inicia o MetricsMonitor automaticamente ao entrar no Windows.",
            L"Remove e recria a entrada de inicializa\u00E7\u00E3o autom\u00E1tica do Windows usando o caminho atual do execut\u00E1vel (\u00FAtil se voc\u00EA moveu a pasta ou se o app deixou de iniciar com o sistema).",
            L"Usa a chave Run do Registro do Windows (sem privil\u00E9gios de administrador). Fica desabilitado automaticamente na edi\u00E7\u00E3o com temperaturas quando o UAC est\u00E1 ativo, pois o Windows bloqueia programas elevados pelo Registro.",
            L"Usa o Agendador de Tarefas do Windows com permiss\u00E3o elevada para iniciar o MetricsMonitor e os sensores de temperatura automaticamente ao entrar no Windows, sem aviso de UAC."
        };
        if (bcp.rfind(L"es", 0) == 0) return {
            L"Inicia MetricsMonitor autom\u00E1ticamente al iniciar sesi\u00F3n en Windows.",
            L"Elimina y vuelve a crear la entrada de inicio autom\u00E1tico usando la ruta actual del ejecutable (\u00FAtil si moviste la carpeta o dej\u00F3 de iniciar solo).",
            L"Usa el Registro de Windows (sin permisos de administrador). Se desactiva autom\u00E1ticamente cuando UAC est\u00E1 activo en la edici\u00F3n con temperaturas.",
            L"Usa el Programador de tareas con privilegios elevados para iniciar sensores de temperatura autom\u00E1ticamente sin aviso de UAC."
        };
        if (bcp.rfind(L"fr", 0) == 0) return {
            L"Lance MetricsMonitor automatiquement \u00E0 l'ouverture de session Windows.",
            L"Supprime puis recr\u00E9e l'entr\u00E9e de d\u00E9marrage automatique avec le chemin actuel de l'ex\u00E9cutable (utile apr\u00E8s un d\u00E9placement de dossier).",
            L"Utilise le Registre Windows (sans droits administrateur). D\u00E9sactiv\u00E9 automatiquement lorsque l'UAC est actif dans l'\u00E9dition avec temp\u00E9ratures.",
            L"Utilise le Planificateur de t\u00E2ches avec droits \u00E9lev\u00E9s pour lancer les capteurs de temp\u00E9rature sans invite UAC."
        };
        if (bcp.rfind(L"de", 0) == 0) return {
            L"Startet MetricsMonitor automatisch bei der Windows-Anmeldung.",
            L"Entfernt den Autostart-Eintrag und legt ihn mit dem aktuellen Programmpfad neu an (hilfreich nach dem Verschieben des Ordners).",
            L"Verwendet die Windows-Registrierung (ohne Adminrechte). Bei aktivem UAC in der Version mit Temperaturen automatisch deaktiviert.",
            L"Verwendet die Aufgabenplanung mit erh\u00F6hten Rechten, um Temperatursensoren ohne UAC-Abfrage automatisch zu starten."
        };
        if (bcp.rfind(L"it", 0) == 0) return {
            L"Avvia automaticamente MetricsMonitor all'accesso a Windows.",
            L"Rimuove e ricrea la voce di avvio automatico usando il percorso attuale dell'eseguibile (utile se hai spostato la cartella).",
            L"Usa il Registro di Windows (senza diritti di amministratore). Disabilitato automaticamente quando UAC \u00E8 attivo nell'edizione con temperature.",
            L"Usa l'Utilit\u00E0 di pianificazione con privilegi elevati per avviare i sensori di temperatura senza richiesta UAC."
        };
        if (bcp.rfind(L"nl", 0) == 0) return {
            L"Start MetricsMonitor automatisch bij het aanmelden bij Windows.",
            L"Verwijdert de opstartvermelding en maakt deze opnieuw aan met het huidige pad (handig na het verplaatsen van de map).",
            L"Gebruikt het Windows-register (zonder beheerdersrechten). Automatisch uitgeschakeld wanneer UAC actief is in de editie met temperaturen.",
            L"Gebruikt de Windows Taakplanner met verhoogde rechten om temperatuursensoren zonder UAC-melding te starten."
        };
        if (bcp.rfind(L"ru", 0) == 0) return {
            L"\u0410\u0432\u0442\u043E\u043C\u0430\u0442\u0438\u0447\u0435\u0441\u043A\u0438 \u0437\u0430\u043F\u0443\u0441\u043A\u0430\u0442\u044C MetricsMonitor \u043F\u0440\u0438 \u0432\u0445\u043E\u0434\u0435 \u0432 Windows.",
            L"\u0423\u0434\u0430\u043B\u044F\u0435\u0442 \u0438 \u0437\u0430\u043D\u043E\u0432\u043E \u0441\u043E\u0437\u0434\u0430\u0451\u0442 \u0437\u0430\u043F\u0438\u0441\u044C \u0430\u0432\u0442\u043E\u0437\u0430\u043F\u0443\u0441\u043A\u0430 \u0441 \u0442\u0435\u043A\u0443\u0449\u0438\u043C \u043F\u0443\u0442\u0451\u043C (\u043F\u043E\u043B\u0435\u0437\u043D\u043E \u043F\u043E\u0441\u043B\u0435 \u043F\u0435\u0440\u0435\u043D\u043E\u0441\u0430 \u043F\u0430\u043F\u043A\u0438).",
            L"\u0418\u0441\u043F\u043E\u043B\u044C\u0437\u0443\u0435\u0442 \u0440\u0435\u0435\u0441\u0442\u0440 Windows (\u0431\u0435\u0437 \u043F\u0440\u0430\u0432 \u0430\u0434\u043C\u0438\u043D\u0438\u0441\u0442\u0440\u0430\u0442\u043E\u0440\u0430). \u041E\u0442\u043A\u043B\u044E\u0447\u0430\u0435\u0442\u0441\u044F \u043F\u0440\u0438 \u0432\u043A\u043B\u044E\u0447\u0451\u043D\u043D\u043E\u043C UAC \u0432 \u0432\u0435\u0440\u0441\u0438\u0438 \u0441 \u0442\u0435\u043C\u043F\u0435\u0440\u0430\u0442\u0443\u0440\u0430\u043C\u0438.",
            L"\u0418\u0441\u043F\u043E\u043B\u044C\u0437\u0443\u0435\u0442 \u041F\u043B\u0430\u043D\u0438\u0440\u043E\u0432\u0449\u0438\u043A \u0437\u0430\u0434\u0430\u043D\u0438\u0439 Windows \u0441 \u043F\u043E\u0432\u044B\u0448\u0435\u043D\u043D\u044B\u043C\u0438 \u043F\u0440\u0430\u0432\u0430\u043C\u0438 \u0434\u043B\u044F \u0437\u0430\u043F\u0443\u0441\u043A\u0430 \u0434\u0430\u0442\u0447\u0438\u043A\u043E\u0432 \u0442\u0435\u043C\u043F\u0435\u0440\u0430\u0442\u0443\u0440\u044B \u0431\u0435\u0437 \u0437\u0430\u043F\u0440\u043E\u0441\u0430 UAC."
        };
        if (bcp.rfind(L"uk", 0) == 0) return {
            L"\u0410\u0432\u0442\u043E\u043C\u0430\u0442\u0438\u0447\u043D\u043E \u0437\u0430\u043F\u0443\u0441\u043A\u0430\u0442\u0438 MetricsMonitor \u043F\u0456\u0434 \u0447\u0430\u0441 \u0432\u0445\u043E\u0434\u0443 \u0432 Windows.",
            L"\u0412\u0438\u0434\u0430\u043B\u044F\u0454 \u0442\u0430 \u0437\u0430\u043D\u043E\u0432\u043E \u0441\u0442\u0432\u043E\u0440\u044E\u0454 \u0437\u0430\u043F\u0438\u0441 \u0430\u0432\u0442\u043E\u0437\u0430\u043F\u0443\u0441\u043A\u0443 \u0437 \u043F\u043E\u0442\u043E\u0447\u043D\u0438\u043C \u0448\u043B\u044F\u0445\u043E\u043C (\u043A\u043E\u0440\u0438\u0441\u043D\u043E \u043F\u0456\u0441\u043B\u044F \u043F\u0435\u0440\u0435\u043C\u0456\u0449\u0435\u043D\u043D\u044F \u0442\u0435\u043A\u0438).",
            L"\u0412\u0438\u043A\u043E\u0440\u0438\u0441\u0442\u043E\u0432\u0443\u0454 \u0440\u0435\u0454\u0441\u0442\u0440 Windows (\u0431\u0435\u0437 \u043F\u0440\u0430\u0432 \u0430\u0434\u043C\u0456\u043D\u0456\u0441\u0442\u0440\u0430\u0442\u043E\u0440\u0430). \u0412\u0438\u043C\u043A\u043D\u0435\u043D\u043E \u043F\u0440\u0438 \u0443\u0432\u0456\u043C\u043A\u043D\u0435\u043D\u043E\u043C\u0443 UAC \u0443 \u0432\u0435\u0440\u0441\u0456\u0457 \u0437 \u0442\u0435\u043C\u043F\u0435\u0440\u0430\u0442\u0443\u0440\u0430\u043C\u0438.",
            L"\u0412\u0438\u043A\u043E\u0440\u0438\u0441\u0442\u043E\u0432\u0443\u0454 \u041F\u043B\u0430\u043D\u0443\u0432\u0430\u043B\u044C\u043D\u0438\u043A \u0437\u0430\u0432\u0434\u0430\u043D\u044C Windows \u0437 \u043F\u0440\u0430\u0432\u0430\u043C\u0438 \u0430\u0434\u043C\u0456\u043D\u0456\u0441\u0442\u0440\u0430\u0442\u043E\u0440\u0430 \u0434\u043B\u044F \u0437\u0430\u043F\u0443\u0441\u043A\u0443 \u0434\u0430\u0442\u0447\u0438\u043A\u0456\u0432 \u0431\u0435\u0437 UAC."
        };
        if (bcp.rfind(L"pl", 0) == 0) return {
            L"Uruchamia MetricsMonitor automatycznie po zalogowaniu do systemu Windows.",
            L"Usuwa i ponownie tworzy wpis autostartu z bie\u017C\u0105c\u0105 \u015Bcie\u017Ck\u0105 programu (przydatne po przeniesieniu folderu).",
            L"U\u017Cywa rejestru Windows (bez uprawnie\u0144 administratora). Automatycznie wy\u0142\u0105czone przy w\u0142\u0105czonym UAC w wersji z temperaturami.",
            L"U\u017Cywa Harmonogramu zada\u0144 Windows z uprawnieniami administratora, aby uruchamia\u0107 czujniki temperatur bez okna UAC."
        };
        if (bcp.rfind(L"tr", 0) == 0) return {
            L"Windows oturumu a\u00E7\u0131ld\u0131\u011F\u0131nda MetricsMonitor'u otomatik ba\u015Flat\u0131r.",
            L"Mevcut uygulama yolunu kullanarak Windows otomatik ba\u015Flatma kayd\u0131n\u0131 kald\u0131r\u0131r ve yeniden olu\u015Fturur (klas\u00F6r ta\u015F\u0131nd\u0131ysa faydal\u0131d\u0131r).",
            L"Windows Kay\u0131t Defteri'ni kullan\u0131r (y\u00F6netici yetkisiz). S\u0131cakl\u0131k s\u00FCr\u00FCm\u00FCnde UAC a\u00E7\u0131kken otomatik olarak devre d\u0131\u015F\u0131 b\u0131rak\u0131l\u0131r.",
            L"S\u0131cakl\u0131k sens\u00F6rlerini UAC uyar\u0131s\u0131 olmadan ba\u015Flatmak i\u00E7in y\u00FCkseltilmi\u015F Windows G\u00F6rev Zamanlay\u0131c\u0131s\u0131 kullan\u0131r."
        };
        if (bcp.rfind(L"hu", 0) == 0) return {
            L"Automatikusan elind\u00EDtja a MetricsMonitor programot Windows bejelentkez\u00E9skor.",
            L"Elt\u00E1vol\u00EDtja \u00E9s \u00FAjra l\u00E9trehozza az automatikus ind\u00EDt\u00E1st a jelenlegi el\u00E9r\u00E9si \u00FAtvonallal (mappa \u00E1thelyez\u00E9se ut\u00E1n hasznos).",
            L"A Windows be\u00E1ll\u00EDt\u00E1sjegyz\u00E9ket haszn\u00E1lja (rendszergazdai jog n\u00E9lk\u00FCl). Bekapcsolt UAC mellett a h\u0151m\u00E9rs\u00E9kletes verzi\u00F3ban le van tiltva.",
            L"A Windows Feladat\u00FCtemez\u0151t haszn\u00E1lja emelt joggal, hogy a h\u0151m\u00E9rs\u00E9klet-szenzorok UAC k\u00E9rd\u00E9s n\u00E9lk\u00FCl induljanak."
        };
        if (bcp.rfind(L"sl", 0) == 0) return {
            L"Samodejno za\u017Eene MetricsMonitor ob prijavi v Windows.",
            L"Odstrani in znova ustvari vnos za samodejni zagon s trenutno potjo programa (koristno po premiku mape).",
            L"Uporablja register Windows (brez skrbni\u0161kih pravic). Samodejno onemogo\u010Deno, ko je UAC vklopljen v razli\u010Dici s temperaturami.",
            L"Uporablja Razporejevalnik opravil Windows s povi\u0161animi pravicami za zagon senzorjev temperatur brez poziva UAC."
        };
        if (bcp.rfind(L"he", 0) == 0) return {
            L"\u05DE\u05E4\u05E2\u05D9\u05DC \u05D0\u05EA MetricsMonitor \u05D0\u05D5\u05D8\u05D5\u05DE\u05D8\u05D9\u05EA \u05D1\u05DB\u05E0\u05D9\u05E1\u05D4 \u05DC-Windows.",
            L"\u05DE\u05E1\u05D9\u05E8 \u05D5\u05D9\u05D5\u05E6\u05E8 \u05DE\u05D7\u05D3\u05E9 \u05D0\u05EA \u05E8\u05E9\u05D5\u05DE\u05EA \u05D4\u05D4\u05E4\u05E2\u05DC\u05D4 \u05D4\u05D0\u05D5\u05D8\u05D5\u05DE\u05D8\u05D9\u05EA \u05E2\u05DD \u05D4\u05E0\u05EA\u05D9\u05D1 \u05D4\u05E0\u05D5\u05DB\u05D7\u05D9.",
            L"\u05DE\u05E9\u05EA\u05DE\u05E9 \u05D1\u05E8\u05D9\u05E9\u05D5\u05DD Windows (\u05DC\u05DC\u05D0 \u05D4\u05E8\u05E9\u05D0\u05D5\u05EA \u05DE\u05E0\u05D4\u05DC). \u05DE\u05D5\u05E9\u05D1\u05EA \u05D0\u05D5\u05D8\u05D5\u05DE\u05D8\u05D9\u05EA \u05DB\u05E9-UAC \u05E4\u05E2\u05D9\u05DC \u05D1\u05D2\u05E8\u05E1\u05D4 \u05E2\u05DD \u05D8\u05DE\u05E4\u05E8\u05D8\u05D5\u05E8\u05D5\u05EA.",
            L"\u05DE\u05E9\u05EA\u05DE\u05E9 \u05D1\u05DE\u05EA\u05D6\u05DE\u05DF \u05D4\u05DE\u05E9\u05D9\u05DE\u05D5\u05EA \u05E9\u05DC Windows \u05E2\u05DD \u05D4\u05E8\u05E9\u05D0\u05D5\u05EA \u05DE\u05E0\u05D4\u05DC \u05DC\u05D4\u05E4\u05E2\u05DC\u05EA \u05D7\u05D9\u05D9\u05E9\u05E0\u05D9 \u05D8\u05DE\u05E4\u05E8\u05D8\u05D5\u05E8\u05D4 \u05DC\u05DC\u05D0 \u05D4\u05EA\u05E8\u05D0\u05EA UAC."
        };
        if (bcp.rfind(L"vi", 0) == 0) return {
            L"T\u1EF1 \u0111\u1ED9ng ch\u1EA1y MetricsMonitor khi \u0111\u0103ng nh\u1EADp Windows.",
            L"X\u00F3a v\u00E0 t\u1EA1o l\u1EA1i m\u1EE5c kh\u1EDFi \u0111\u1ED9ng c\u00F9ng Windows b\u1EB1ng \u0111\u01B0\u1EDDng d\u1EABn hi\u1EC7n t\u1EA1i (h\u1EEFu \u00EDch sau khi di chuy\u1EC3n th\u01B0 m\u1EE5c).",
            L"D\u00F9ng Registry c\u1EE7a Windows (kh\u00F4ng c\u1EA7n quy\u1EC1n qu\u1EA3n tr\u1ECB). T\u1EF1 \u0111\u1ED9ng t\u1EAFt khi UAC b\u1EADt \u1EDF b\u1EA3n c\u00F3 theo d\u00F5i nhi\u1EC7t \u0111\u1ED9.",
            L"D\u00F9ng Task Scheduler v\u1EDBi quy\u1EC1n qu\u1EA3n tr\u1ECB \u0111\u1EC3 ch\u1EA1y c\u1EA3m bi\u1EBFn nhi\u1EC7t \u0111\u1ED9 m\u00E0 kh\u00F4ng hi\u1EC7n h\u1ED9p tho\u1EA1i UAC."
        };
        if (bcp.rfind(L"ja", 0) == 0) return {
            L"Windows \u30B5\u30A4\u30F3\u30A4\u30F3\u6642\u306B MetricsMonitor \u3092\u81EA\u52D5\u8D77\u52D5\u3057\u307E\u3059\u3002",
            L"\u73FE\u5728\u306E\u5B9F\u884C\u30D5\u30A1\u30A4\u30EB\u306E\u30D1\u30B9\u3067\u81EA\u52D5\u8D77\u52D5\u767B\u9332\u3092\u524A\u9664\u30FB\u518D\u4F5C\u6210\u3057\u307E\u3059\uFF08\u30D5\u30A9\u30EB\u30C0\u30FC\u79FB\u52D5\u5F8C\u306B\u4FBF\u5229\uFF09\u3002",
            L"Windows \u30EC\u30B8\u30B9\u30C8\u30EA\u3092\u4F7F\u7528\u3057\u307E\u3059\uFF08\u7BA1\u7406\u8005\u6A29\u9650\u306A\u3057\uFF09\u3002\u6E29\u5EA6\u76E3\u8996\u7248\u3067 UAC \u304C\u6709\u52B9\u306A\u5834\u5408\u306F\u81EA\u52D5\u7684\u306B\u7121\u52B9\u306B\u306A\u308A\u307E\u3059\u3002",
            L"\u7BA1\u7406\u8005\u6A29\u9650\u306E\u30BF\u30B9\u30AF \u30B9\u30B1\u30B8\u30E5\u30FC\u30E9\u3092\u4F7F\u3044\u3001UAC \u78BA\u8A8D\u306A\u3057\u3067\u6E29\u5EA6\u30BB\u30F3\u30B5\u30FC\u3092\u81EA\u52D5\u8D77\u52D5\u3057\u307E\u3059\u3002"
        };
        if (bcp.rfind(L"ko", 0) == 0) return {
            L"Windows \uB85C\uADF8\uC778 \uC2DC MetricsMonitor\uB97C \uC790\uB3D9 \uC2E4\uD589\uD569\uB2C8\uB2E4.",
            L"\uD604\uC7AC \uC2E4\uD589 \uD30C\uC77C \uACBD\uB85C\uB85C \uC790\uB3D9 \uC2E4\uD589 \uD56D\uBAA9\uC744 \uC81C\uAC70 \uD6C4 \uB2E4\uC2DC \uB4F1\uB85D\uD569\uB2C8\uB2E4(\uD3F4\uB354 \uC774\uB3D9 \uD6C4 \uC720\uC6A9).",
            L"Windows \uB808\uC9C0\uC2A4\uD2B8\uB9AC\uB97C \uC0AC\uC6A9\uD569\uB2C8\uB2E4(\uAD00\uB9AC\uC790 \uAD8C\uD55C \uC5C6\uC74C). \uC628\uB3C4 \uC9C0\uC6D0 \uBC84\uC804\uC5D0\uC11C UAC\uAC00 \uCF1C\uC838 \uC788\uC73C\uBA74 \uC790\uB3D9 \uBE44\uD65C\uC131\uD654\uB429\uB2C8\uB2E4.",
            L"UAC \uCC3D \uC5C6\uC774 \uC628\uB3C4 \uC13C\uC11C\uB97C \uC790\uB3D9 \uC2E4\uD589\uD558\uAE30 \uC704\uD574 \uAD00\uB9AC\uC790 \uAD8C\uD55C Windows \uC791\uC5C5 \uC2A4\uCF00\uC904\uB7EC\uB97C \uC0AC\uC6A9\uD569\uB2C8\uB2E4."
        };
        if (bcp == L"zh-CN") return {
            L"\u5728\u767B\u5F55 Windows \u65F6\u81EA\u52A8\u542F\u52A8 MetricsMonitor\u3002",
            L"\u4F7F\u7528\u5F53\u524D\u7A0B\u5E8F\u8DEF\u5F84\u5220\u9664\u5E76\u91CD\u65B0\u521B\u5EFA\u5F00\u673A\u81EA\u542F\u52A8\u9879\uFF08\u79FB\u52A8\u6587\u4EF6\u5939\u540E\u5F88\u6709\u7528\uFF09\u3002",
            L"\u4F7F\u7528 Windows \u6CE8\u518C\u8868\u542F\u52A8\uFF08\u65E0\u9700\u7BA1\u7406\u5458\u6743\u9650\uFF09\u3002\u5E26\u6E29\u5EA6\u7248\u672C\u5728 UAC \u5F00\u542F\u65F6\u4F1A\u81EA\u52A8\u7981\u7528\u3002",
            L"\u4F7F\u7528\u7BA1\u7406\u5458\u6743\u9650\u7684 Windows \u4EFB\u52A1\u8BA1\u5212\u7A0B\u5E8F\uFF0C\u5728\u65E0 UAC \u63D0\u793A\u60C5\u51B5\u4E0B\u81EA\u52A8\u542F\u52A8\u6E29\u5EA6\u76D1\u63A7\u3002"
        };
        if (bcp == L"zh-TW") return {
            L"\u5728\u767B\u5165 Windows \u6642\u81EA\u52D5\u555F\u52D5 MetricsMonitor\u3002",
            L"\u4F7F\u7528\u76EE\u524D\u7A0B\u5F0F\u8DEF\u5F91\u79FB\u9664\u4E26\u91CD\u65B0\u5EFA\u7ACB\u958B\u6A5F\u81EA\u52D5\u555F\u52D5\u9805\uFF08\u79FB\u52D5\u8CC7\u6599\u593E\u5F8C\u5F88\u5BE6\u7528\uFF09\u3002",
            L"\u4F7F\u7528 Windows \u767B\u9304\u6A94\u555F\u52D5\uFF08\u7121\u9700\u7BA1\u7406\u54E1\u6B0A\u9650\uFF09\u3002\u542B\u6EAB\u5EA6\u7248\u672C\u5728 UAC \u958B\u555F\u6642\u6703\u81EA\u52D5\u505C\u7528\u3002",
            L"\u4F7F\u7528\u5177\u7BA1\u7406\u54E1\u6B0A\u9650\u7684 Windows \u5DE5\u4F5C\u6392\u7A0B\u5668\uFF0C\u5728\u7121 UAC \u63D0\u793A\u4E0B\u81EA\u52D5\u555F\u52D5\u6EAB\u5EA6\u76E3\u63A7\u3002"
        };
        return {
            L"Automatically launches MetricsMonitor when you sign in to Windows.",
            L"Removes and recreates the Windows auto-start entry using the current executable path (useful after moving the folder or if auto-start stops working).",
            L"Uses the Windows Registry Run key (no admin rights). Automatically disabled in the temperature-enabled edition when UAC is on because Windows blocks elevated Registry startup.",
            L"Uses Windows Task Scheduler with elevated privileges so temperature sensors start automatically at logon without a UAC prompt."
        };
    }
}
