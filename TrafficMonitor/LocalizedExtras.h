#pragma once
#include <string>
#include <afxstr.h>
#include "TrafficMonitor.h"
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
        if (bcp == L"pt-BR") return L"Dicas rápidas";
        if (bcp == L"pt-PT") return L"Dicas rápidas";
        if (bcp.rfind(L"es", 0) == 0) return L"Consejos rápidos";
        if (bcp.rfind(L"fr", 0) == 0) return L"Astuces rapides";
        if (bcp.rfind(L"de", 0) == 0) return L"Schnelltipps";
        if (bcp.rfind(L"it", 0) == 0) return L"Suggerimenti rapidi";
        if (bcp.rfind(L"nl", 0) == 0) return L"Snelle tips";
        if (bcp.rfind(L"ru", 0) == 0) return L"Полезные советы";
        if (bcp.rfind(L"uk", 0) == 0) return L"Корисні поради";
        if (bcp.rfind(L"pl", 0) == 0) return L"Szybkie wskazówki";
        if (bcp.rfind(L"tr", 0) == 0) return L"Hızlı ipuçları";
        if (bcp.rfind(L"hu", 0) == 0) return L"Gyors tippek";
        if (bcp.rfind(L"sl", 0) == 0) return L"Hitri nasveti";
        if (bcp.rfind(L"he", 0) == 0) return L"טיפים מהירים";
        if (bcp.rfind(L"vi", 0) == 0) return L"Mẹo nhanh";
        if (bcp.rfind(L"ja", 0) == 0) return L"クイックヒント";
        if (bcp.rfind(L"ko", 0) == 0) return L"빠른 팁";
        if (bcp == L"zh-CN") return L"快速提示";
        if (bcp == L"zh-TW") return L"快速提示";
        return L"Quick tips";
    }

    inline CString GetQuickTipsBody()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR")
            return L"\u2022 Clique com o botão direito na janela flutuante ou no ícone da bandeja para abrir Opções, Skins, Histórico e Detalhes (mesmo com outras janelas abertas).\r\n"
                   L"\u2022 Todas as alterações e trocas entre os 21 idiomas são salvas e aplicadas em tempo real, sem reiniciar o programa.\r\n"
                   L"\u2022 Arraste a janela flutuante livremente; ative Travar Posição, Ignorar Cliques do Mouse ou ajuste a Opacidade da Janela.\r\n"
                   L"\u2022 Personalize fontes, cores individuais por item, gráficos na barra de tarefas (Barras ou Contínuo) e espaçamento dos Widgets no Windows 11.\r\n"
                   L"\u2022 Minimizar (-) envia Opções para a barra de tarefas; o botão Fechar (×) é configurável em Janela Principal \u2192 Outras Funções (bandeja por padrão ou sair).\r\n"
                   L"\u2022 Salvar na pasta do programa é o padrão portátil, com gravação atômica, recuperação automática (.bak) e botão Restaurar padrões com backup em config-backup\\.\r\n"
                   L"\u2022 Clique em qualquer item em Textos das Métricas ou Métricas Exibidas para piscar a linha correspondente em Configurações de Cor; clique uma vez na cor para alterá-la.\r\n"
                   L"\u2022 Use Janela Principal \u2192 Outras Funções \u2192 Backup... para criar e agendar backups completos (backup.env) com restauração seletiva por janela, histórico e plugins.\r\n"
                   L"\u2022 Sensores usam LibreHardwareMonitor 0.9.6.0 (sem drivers antigos bloqueados pelo Defender); instale o driver assinado opcional PawnIO para CPU/placa-mãe.\r\n"
                   L"\u2022 Escolha os adaptadores em Selecionar Conexões de Rede e instale ou crie temas (.ini / .xml) dentro da pasta skins\\.";
        if (bcp == L"pt-PT")
            return L"\u2022 Clique com o botão direito na janela flutuante ou no ícone da área de notificação para abrir Opções, Temas, Histórico e Detalhes (mesmo com outras janelas abertas).\r\n"
                   L"\u2022 Todas as definições e alterações entre os 21 idiomas são guardadas e aplicadas em tempo real, sem reiniciar a aplicação.\r\n"
                   L"\u2022 Arraste a janela flutuante livremente; ative Bloquear Posição, Ignorar Cliques do Rato ou ajuste a Opacidade da Janela.\r\n"
                   L"\u2022 Personalize tipos de letra, cores individuais por item, gráficos na barra de tarefas (Barras ou Contínuo) e espaçamento dos Widgets no Windows 11.\r\n"
                   L"\u2022 Minimizar (-) envia Opções para a barra de tarefas; o botão Fechar (×) é configurável em Janela Principal \u2192 Outras Funções (área de notificação por predefinição ou sair).\r\n"
                   L"\u2022 Guardar na pasta do programa é a predefinição portátil, com gravação atómica, recuperação automática (.bak) e Repor predefinições com cópia em config-backup\\.\r\n"
                   L"\u2022 Clique num item em Textos das Métricas ou Métricas Exibidas para piscar a linha correspondente em Definições de Cor; clique uma vez na cor para a alterar.\r\n"
                   L"\u2022 Utilize Janela Principal \u2192 Outras Funções \u2192 Cópia de segurança... para agendar cópias completas (backup.env) com restauro seletivo.\r\n"
                   L"\u2022 Os sensores utilizam LibreHardwareMonitor 0.9.6.0 (sem controladores antigos bloqueados pelo Defender); instale o controlador assinado opcional PawnIO para CPU/motherboard.\r\n"
                   L"\u2022 Selecione os adaptadores em Selecionar Ligações de Rede e instale ou crie temas (.ini / .xml) na pasta skins\\.";
        if (bcp.rfind(L"es", 0) == 0)
            return L"\u2022 Haz clic derecho en la ventana flotante o en la bandeja para abrir Opciones, Temas, Historial y Detalles (incluso con otras ventanas abiertas).\r\n"
                   L"\u2022 Todos los ajustes y los 21 idiomas se guardan y aplican en tiempo real, sin reiniciar.\r\n"
                   L"\u2022 Arrastra la ventana libremente; activa Bloquear posición, Ignorar clics o ajusta la opacidad.\r\n"
                   L"\u2022 Personaliza fuentes, colores por elemento, gráficos en la barra de tareas y el espacio de Widgets en Windows 11.\r\n"
                   L"\u2022 Minimizar (-) envía Opciones a la barra de tareas; el botón Cerrar (×) se configura en Ventana principal \u2192 Otras funciones.\r\n"
                   L"\u2022 Guardar en la carpeta del programa es el modo portátil predeterminado, con guardado atómico (.bak) y restablecimiento con copia en config-backup\\.\r\n"
                   L"\u2022 Haz clic en un elemento de Textos de métricas o Métricas mostradas para resaltar su fila de color; un solo clic abre el selector.\r\n"
                   L"\u2022 Usa Ventana principal \u2192 Otras funciones \u2192 Copia de seguridad... para programar copias completas (backup.env) con restauración selectiva.\r\n"
                   L"\u2022 Los sensores usan LibreHardwareMonitor 0.9.6.0 (sin controladores antiguos bloqueados por Defender); PawnIO opcional para CPU/placa base.\r\n"
                   L"\u2022 Elige adaptadores en Seleccionar conexiones de red y añade temas (.ini / .xml) en la carpeta skins\\.";
        if (bcp.rfind(L"fr", 0) == 0)
            return L"\u2022 Clic droit sur la fenêtre flottante ou l'icône système pour ouvrir Options, Thèmes, Historique et Détails (même avec d'autres fenêtres ouvertes).\r\n"
                   L"\u2022 Tous les paramètres et les 21 langues s'appliquent en temps réel sans redémarrage.\r\n"
                   L"\u2022 Déplacez librement la fenêtre ; activez Verrouiller la position, Ignorer les clics ou réglez l'opacité.\r\n"
                   L"\u2022 Personnalisez polices, couleurs par élément, graphiques de la barre des tâches et espacement des Widgets Windows 11.\r\n"
                   L"\u2022 Réduire (-) envoie Options dans la barre des tâches ; le bouton Fermer (×) se règle dans Fenêtre principale \u2192 Autres fonctions.\r\n"
                   L"\u2022 Le dossier du programme est le stockage portable par défaut avec sauvegarde atomique (.bak) et réinitialisation dans config-backup\\.\r\n"
                   L"\u2022 Cliquez sur un élément dans Textes ou Métriques affichées pour faire clignoter sa couleur ; un seul clic ouvre le sélecteur.\r\n"
                   L"\u2022 Utilisez Fenêtre principale \u2192 Autres fonctions \u2192 Sauvegarde... pour planifier des sauvegardes complètes (backup.env) sélectives.\r\n"
                   L"\u2022 Les capteurs utilisent LibreHardwareMonitor 0.9.6.0 (sans pilotes bloqués par Defender) ; PawnIO optionnel pour CPU/carte mère.\r\n"
                   L"\u2022 Sélectionnez les adaptateurs réseau et placez vos thèmes (.ini / .xml) dans le dossier skins\\.";
        if (bcp.rfind(L"de", 0) == 0)
            return L"\u2022 Rechtsklicken Sie auf das schwebende Fenster oder Tray-Symbol für Optionen, Designs, Verlauf und Details (auch bei offenen Fenstern).\r\n"
                   L"\u2022 Alle Einstellungen und 21 Sprachen werden sofort ohne Neustart gespeichert und übernommen.\r\n"
                   L"\u2022 Verschieben Sie das Fenster frei; nutzen Sie Position sperren, Mausklicks durchlassen oder Transparenz.\r\n"
                   L"\u2022 Passen Sie Schriftarten, Einzelfarben, Taskleistendiagramme und Windows-11-Widget-Abstände an.\r\n"
                   L"\u2022 Minimieren (-) legt Optionen in der Taskleiste ab; Schließen (×) ist unter Hauptfenster \u2192 Weitere Funktionen konfigurierbar.\r\n"
                   L"\u2022 Programmordner-Speicherung ist Standard (portabel) mit atomaren (.bak)-Sicherungen und Reset nach config-backup\\.\r\n"
                   L"\u2022 Ein Klick in Texte oder Angezeigte Metriken lässt die passende Farbzeile aufblinken; ein Klick öffnet den Farbwähler.\r\n"
                   L"\u2022 Über Hauptfenster \u2192 Weitere Funktionen \u2192 Sicherung... planen Sie vollständige Sicherungen (backup.env) mit Auswahlwiederherstellung.\r\n"
                   L"\u2022 Sensoren nutzen LibreHardwareMonitor 0.9.6.0 (ohne von Defender blockierte Alttreiber); optionales PawnIO für CPU/Mainboard.\r\n"
                   L"\u2022 Wählen Sie Netzwerkadapter gezielt aus und legen Sie eigene Designs (.ini / .xml) in skins\\ ab.";
        if (bcp.rfind(L"it", 0) == 0)
            return L"\u2022 Clic destro sulla finestra mobile o sull'icona nella barra per Opzioni, Temi, Cronologia e Dettagli (anche con altre finestre aperte).\r\n"
                   L"\u2022 Tutte le impostazioni e le 21 lingue si salvano e si applicano in tempo reale senza riavviare.\r\n"
                   L"\u2022 Trascina la finestra ovunque; attiva Blocca posizione, Ignora clic del mouse o regola l'opacità.\r\n"
                   L"\u2022 Personalizza caratteri, colori per elemento, grafici nella barra delle applicazioni e spazio Widget di Windows 11.\r\n"
                   L"\u2022 Riduci a icona (-) minimizza Opzioni nella barra; Chiudi (×) è configurabile in Finestra principale \u2192 Altre funzioni.\r\n"
                   L"\u2022 La cartella del programma è predefinita (portatile) con salvataggio atomico (.bak) e ripristino con backup in config-backup\\.\r\n"
                   L"\u2022 Clicca una riga in Testi o Metriche visualizzate per far lampeggiare il colore corrispondente; un clic apre il selettore.\r\n"
                   L"\u2022 Usa Finestra principale \u2192 Altre funzioni \u2192 Backup... per pianificare backup completi (backup.env) con ripristino selettivo.\r\n"
                   L"\u2022 I sensori usano LibreHardwareMonitor 0.9.6.0 (nessun driver bloccato da Defender); PawnIO opzionale per CPU/scheda madre.\r\n"
                   L"\u2022 Seleziona gli adattatori di rete e aggiungi temi (.ini / .xml) nella cartella skins\\.";
        if (bcp.rfind(L"nl", 0) == 0)
            return L"\u2022 Klik met rechts op het zwevende venster of systeemvakpictogram voor Opties, Thema's, Geschiedenis en Details.\r\n"
                   L"\u2022 Alle instellingen en 21 talen worden direct opgeslagen en toegepast zonder herstart.\r\n"
                   L"\u2022 Sleep het venster vrij; gebruik Positie vergrendelen, Muisklikken negeren of stel de doorzichtigheid in.\r\n"
                   L"\u2022 Pas lettertypen, kleuren per item, taakbalkgrafieken en Windows 11 Widget-ruimte aan.\r\n"
                   L"\u2022 Minimaliseren (-) zet Opties op de taakbalk; Sluitknop (×) is instelbaar bij Hoofdvenster \u2192 Overige functies.\r\n"
                   L"\u2022 Opslaan in programmamap is standaard (draagbaar) met atomaire (.bak)-opslag en herstel via config-backup\\.\r\n"
                   L"\u2022 Klik een rij in Teksten of Weergegeven metrieken om de bijbehorende kleurrij te laten knipperen; één klik opent de kleurkiezer.\r\n"
                   L"\u2022 Gebruik Hoofdvenster \u2192 Overige functies \u2192 Back-up... voor automatische volledige back-ups (backup.env) met selectief herstel.\r\n"
                   L"\u2022 Sensoren gebruiken LibreHardwareMonitor 0.9.6.0 (zonder oude drivers); optionele PawnIO voor CPU/moederbord.\r\n"
                   L"\u2022 Kies specifieke netwerkadapters en plaats eigen thema's (.ini / .xml) in skins\\.";
        if (bcp.rfind(L"ru", 0) == 0)
            return L"\u2022 Нажмите ПКМ по окну или значку в трее для доступа к Параметрам, Скинам, Истории и Деталям (даже при открытых окнах).\r\n"
                   L"\u2022 Все настройки и 21 язык сохраняются и применяются мгновенно без перезапуска.\r\n"
                   L"\u2022 Перетаскивайте окно свободно; используйте Закрепить положение, Пропускать клики и настройку прозрачности.\r\n"
                   L"\u2022 Настраивайте шрифты, цвета каждого элемента, графики на панели задач и отступ для виджетов Windows 11.\r\n"
                   L"\u2022 Свернуть (-) убирает Параметры на панель задач; кнопка Закрыть (×) настраивается в Главное окно \u2192 Другие функции.\r\n"
                   L"\u2022 Папка программы используется по умолчанию с атомарным (.bak) сохранением и сбросом с копией в config-backup\\.\r\n"
                   L"\u2022 Кликните строку в Тексты метрик или Отображаемые метрики, чтобы подсветить её цвет; выбор цвета — одним кликом.\r\n"
                   L"\u2022 В разделе Главное окно \u2192 Другие функции \u2192 Резервная копия... доступно автокопирование (backup.env) и выборочное восстановление.\r\n"
                   L"\u2022 Датчики используют LibreHardwareMonitor 0.9.6.0 (без драйверов, блокируемых Defender); PawnIO — по желанию.\r\n"
                   L"\u2022 Выбирайте сетевые адаптеры и добавляйте скины (.ini / .xml) в папку skins\\.";
        if (bcp.rfind(L"uk", 0) == 0)
            return L"\u2022 Клацніть ПКМ по вікну або значку в треї, щоб відкрити Параметри, Скіни, Історію та Деталі (навіть з відкритими вікнами).\r\n"
                   L"\u2022 Усі налаштування та 21 мова зберігаються й застосовуються миттєво без перезапуску.\r\n"
                   L"\u2022 Перетягуйте вікно вільно; використовуйте Зафіксувати позицію, Ігнорувати кліки та прозорість.\r\n"
                   L"\u2022 Налаштовуйте шрифти, кольори для кожного пункту, графіки на панелі завдань і відступ для віджетів Windows 11.\r\n"
                   L"\u2022 Згорнути (-) ховає Параметри на панель завдань; кнопка Закрити (×) налаштовується в Головне вікно \u2192 Інші функції.\r\n"
                   L"\u2022 Тека програми — стандартний портативний режим з атомарним (.bak) збереженням та скиданням у config-backup\\.\r\n"
                   L"\u2022 Клацніть рядок у Тексти метрик або Показані метрики, щоб підсвітити її колір; палітра відкривається одним кліком.\r\n"
                   L"\u2022 У розділі Головне вікно \u2192 Інші функції \u2192 Резервна копія... доступне автокопіювання (backup.env) і вибіркове відновлення.\r\n"
                   L"\u2022 Датчики використовують LibreHardwareMonitor 0.9.6.0 (без заблокованих Defender драйверів); PawnIO — за потреби.\r\n"
                   L"\u2022 Обирайте мережеві адаптери та додавайте власні скіни (.ini / .xml) у теку skins\\.";
        if (bcp.rfind(L"pl", 0) == 0)
            return L"\u2022 Kliknij prawym przyciskiem okno lub ikonę w zasobniku: Opcje, Motywy, Historia i Szczegóły (także przy otwartych oknach).\r\n"
                   L"\u2022 Wszystkie ustawienia i 21 języków zapisują się i działają od razu, bez restartu.\r\n"
                   L"\u2022 Przeciągaj okno swobodnie; włącz Zablokuj pozycję, Przenikanie myszy lub ustaw przezroczystość.\r\n"
                   L"\u2022 Dostosuj czcionki, kolory elementów, wykresy na pasku zadań oraz odstęp od widżetów Windows 11.\r\n"
                   L"\u2022 Minimalizuj (-) chowa Opcje na pasek zadań; przycisk Zamknij (×) ustawisz w Okno główne \u2192 Inne funkcje.\r\n"
                   L"\u2022 Folder programu jest domyślnym trybem przenośnym z atomowym zapisem (.bak) i resetem do config-backup\\.\r\n"
                   L"\u2022 Kliknij wiersz w Teksty metryk lub Wyświetlane metryki, aby zamigał odpowiedni kolor; jedno kliknięcie otwiera paletę.\r\n"
                   L"\u2022 W Okno główne \u2192 Inne funkcje \u2192 Kopia zapasowa... zaplanujesz pełne kopie (backup.env) z wybiórczym przywracaniem.\r\n"
                   L"\u2022 Czujniki używają LibreHardwareMonitor 0.9.6.0 (bez sterowników blokowanych przez Defender); opcjonalny PawnIO.\r\n"
                   L"\u2022 Wybieraj karty sieciowe i umieszczaj własne motywy (.ini / .xml) w folderze skins\\.";
        if (bcp.rfind(L"tr", 0) == 0)
            return L"\u2022 Seçenekler, Temalar, Geçmiş ve Ayrıntılar için pencereye veya tepsi simgesine sağ tıklayın.\r\n"
                   L"\u2022 Tüm ayarlar ve 21 dil yeniden başlatmadan anında kaydedilir ve uygulanır.\r\n"
                   L"\u2022 Pencereyi serbestçe sürükleyin; Konumu Kilitle, Fare Geçirgenliği ve opaklık ayarlarını kullanın.\r\n"
                   L"\u2022 Yazı tiplerini, öğe renklerini, görev çubuğu grafiklerini ve Windows 11 widget boşluğunu özelleştirin.\r\n"
                   L"\u2022 Simge durumuna küçült (-) görev çubuğuna indirir; Kapat (×) Ana Pencere \u2192 Diğer İşlevler altında seçilir.\r\n"
                   L"\u2022 Program klasörü varsayılan taşınabilir moddur; atomik (.bak) kayıt ve config-backup\\ yedeği ile sıfırlama sunar.\r\n"
                   L"\u2022 İlgili renk satırını yanıp söndürmek için metin veya metrik listesinden tıklayın; tek tık renk seçiciyi açar.\r\n"
                   L"\u2022 Ana Pencere \u2192 Diğer İşlevler \u2192 Yedekleme... ile zamanlanmış tam yedek (backup.env) ve seçmeli geri yükleme yapabilirsiniz.\r\n"
                   L"\u2022 Sensörler LibreHardwareMonitor 0.9.6.0 kullanır (Defender engeli yoktur); CPU/anakart için isteğe bağlı PawnIO.\r\n"
                   L"\u2022 Ağ bağdaştırıcılarını seçin ve temalarınızı (.ini / .xml) skins\\ klasörüne ekleyin.";
        if (bcp.rfind(L"hu", 0) == 0)
            return L"\u2022 Jobb kattintással a lebegő ablakon vagy tálcaikonon elérhetők a Beállítások, Témák, Előzmények és Részletek.\r\n"
                   L"\u2022 Minden beállítás és mind a 21 nyelv azonnal, újraindítás nélkül mentésre és alkalmazásra kerül.\r\n"
                   L"\u2022 Húzza szabadon az ablakot; használja a Pozíció zárolását, az Átkattinthatóságot vagy az áttetszőséget.\r\n"
                   L"\u2022 Személyre szabhatja a betűtípusokat, egyedi színeket, tálcagrafikonokat és a Windows 11 widget-távolságot.\r\n"
                   L"\u2022 A Kis méret (-) a tálcára teszi az ablakot; a Bezárás (×) a Főablak \u2192 Egyéb funkciók részben állítható.\r\n"
                   L"\u2022 A program mappa az alapértelmezett hordozható tárolás, atomi (.bak) mentéssel és config-backup\\ visszaállítással.\r\n"
                   L"\u2022 A Szövegek vagy Megjelenített metrikák soraira kattintva felvillan a hozzájuk tartozó színsor; egy kattintás megnyitja a színválasztót.\r\n"
                   L"\u2022 A Főablak \u2192 Egyéb funkciók \u2192 Biztonsági mentés... alatt ütemezett teljes mentés (backup.env) és szelektív visszaállítás érhető el.\r\n"
                   L"\u2022 A szenzorok a LibreHardwareMonitor 0.9.6.0 könyvtárat használják; CPU/alaplap esetén opcionális PawnIO.\r\n"
                   L"\u2022 Válassza ki a hálózati kártyákat és helyezze a témákat (.ini / .xml) a skins\\ mappába.";
        if (bcp.rfind(L"sl", 0) == 0)
            return L"\u2022 Desno kliknite okno ali ikono v vrstici za Možnosti, Preobleke, Zgodovino in Podrobnosti.\r\n"
                   L"\u2022 Vse nastavitve in vseh 21 jezikov se shranijo ter uporabijo v realnem času brez ponovnega zagona.\r\n"
                   L"\u2022 Okno prosto povlecite; vklopite Zakleni položaj, Prepusti klike miške ali prilagodite prosojnost.\r\n"
                   L"\u2022 Prilagodite pisave, barve postavk, grafe v opravilni vrstici in razmik pripomočkov Windows 11.\r\n"
                   L"\u2022 Minimiraj (-) pošlje Možnosti v opravilno vrstico; gumb Zapri (×) je nastavljiv v Glavno okno \u2192 Druge funkcije.\r\n"
                   L"\u2022 Mapa programa je privzeti prenosni način z atomskim (.bak) shranjevanjem in ponastavitvijo v config-backup\\.\r\n"
                   L"\u2022 Kliknite vrstico v Besedila ali Prikazane meritve, da utripne ustrezna barvna vrstica; en klik odpre izbirnik barv.\r\n"
                   L"\u2022 V Glavno okno \u2192 Druge funkcije \u2192 Varnostna kopija... lahko načrtujete popolne kopije (backup.env) in izbirno obnovitev.\r\n"
                   L"\u2022 Senzorji uporabljajo LibreHardwareMonitor 0.9.6.0; za CPU/matično ploščo je na voljo izbirni PawnIO.\r\n"
                   L"\u2022 Izberite omrežne vmesnike in dodajte teme (.ini / .xml) v mapo skins\\.";
        if (bcp.rfind(L"he", 0) == 0)
            return L"\u2022 לחץ לחיצה ימנית על החלון או על סמל המגש עבור אפשרויות, ערכות עיצוב, היסטוריה ופרטים.\r\n"
                   L"\u2022 כל ההגדרות וכל 21 השפות נשמרות ומוחלות בזמן אמת ללא הפעלה מחדש.\r\n"
                   L"\u2022 גרור את החלון לכל מקום; הפעל נעילת מיקום, מעבר לחיצות עכבר או שקיפות.\r\n"
                   L"\u2022 התאם גופנים, צבעים לכל פריט, גרפים בשורת המשימות וריווח מווידג'טים ב-Windows 11.\r\n"
                   L"\u2022 מזער (-) מעביר לשורת המשימות; לחצן סגירה (×) מוגדר תחת חלון ראשי \u2192 פונקציות נוספות.\r\n"
                   L"\u2022 שמירה בתיקיית התוכנה היא ברירת המחדל הניידת עם גיבוי אטומי (.bak) ואיפוס ל-config-backup\\.\r\n"
                   L"\u2022 לחיצה על פריט בטקסטים או מדדים מוצגים מהבהבת את שורת הצבע המתאימה; לחיצה אחת פותחת את בורר הצבעים.\r\n"
                   L"\u2022 תחת חלון ראשי \u2192 פונקציות נוספות \u2192 גיבוי... ניתן לתזמן גיבוי מלא (backup.env) ושחזור סלקטיבי.\r\n"
                   L"\u2022 החיישנים משתמשים ב-LibreHardwareMonitor 0.9.6.0; ניתן להתקין PawnIO אופציונלי למעבד/לוח אם.\r\n"
                   L"\u2022 בחר מתאמי רשת והוסף ערכות עיצוב (.ini / .xml) בתיקיית skins\\.";
        if (bcp.rfind(L"vi", 0) == 0)
            return L"\u2022 Nhấp chuột phải vào cửa sổ nổi hoặc biểu tượng khay để mở Cài đặt, Giao diện, Lịch sử và Chi tiết.\r\n"
                   L"\u2022 Mọi tùy chỉnh và 21 ngôn ngữ đều được lưu và áp dụng ngay lập tức mà không cần khởi động lại.\r\n"
                   L"\u2022 Kéo thả cửa sổ tự do; bật Khóa vị trí, Xuyên chuột hoặc điều chỉnh độ mờ.\r\n"
                   L"\u2022 Tùy chỉnh phông chữ, màu từng mục, biểu đồ thanh tác vụ và khoảng cách Widget Windows 11.\r\n"
                   L"\u2022 Thu nhỏ (-) đưa cửa sổ xuống thanh tác vụ; nút Đóng (×) tùy chọn ở Cửa sổ chính \u2192 Chức năng khác.\r\n"
                   L"\u2022 Lưu trong thư mục chương trình là mặc định (di động) với sao lưu nguyên tử (.bak) và khôi phục vào config-backup\\.\r\n"
                   L"\u2022 Nhấp vào mục trong Văn bản hoặc Chỉ số hiển thị để làm nhấp nháy dòng màu tương ứng; một cú nhấp mở bảng màu.\r\n"
                   L"\u2022 Dùng Cửa sổ chính \u2192 Chức năng khác \u2192 Sao lưu... để lên lịch sao lưu đầy đủ (backup.env) và khôi phục tùy chọn.\r\n"
                   L"\u2022 Cảm biến dùng LibreHardwareMonitor 0.9.6.0 (không bị Defender chặn); hỗ trợ PawnIO tùy chọn cho CPU/bo mạch.\r\n"
                   L"\u2022 Chọn bộ điều hợp mạng và thêm giao diện (.ini / .xml) vào thư mục skins\\.";
        if (bcp.rfind(L"ja", 0) == 0)
            return L"\u2022 ウィンドウまたはトレイアイコンを右クリックして設定、スキン、履歴、詳細を開けます。\r\n"
                   L"\u2022 すべての設定と21言語の切り替えは再起動なしでリアルタイムに保存・反映されます。\r\n"
                   L"\u2022 ウィンドウを自由にドラッグし、位置のロック・マウス透過・不透明度を調整できます。\r\n"
                   L"\u2022 フォント、項目別カラー、タスクバーグラフ、Windows 11 ウィジェット間隔を調整可能です。\r\n"
                   L"\u2022 最小化 (-) はタスクバーへ、閉じる (×) はメインウィンドウ \u2192 その他の機能で設定できます。\r\n"
                   L"\u2022 プログラムフォルダ保存が標準のポータブルモードです（アトミック保存と config-backup\\ 復元対応）。\r\n"
                   L"\u2022 項目テキストや表示項目をクリックすると対応する色設定行が点滅し、シングルクリックで色を選択できます。\r\n"
                   L"\u2022 メインウィンドウ \u2192 その他の機能 \u2192 バックアップ... で自動完全バックアップ (backup.env) と選択復元が可能です。\r\n"
                   L"\u2022 センサーは LibreHardwareMonitor 0.9.6.0 を使用し、CPU/マザーボードには任意の PawnIO を利用できます。\r\n"
                   L"\u2022 ネットワーク接続アダプターを選択し、skins\\ フォルダに .ini / .xml スキンを追加できます。";
        if (bcp.rfind(L"ko", 0) == 0)
            return L"\u2022 플로팅 창이나 트레이 아이콘을 우클릭해 옵션, 스킨, 기록, 연결 정보를 열 수 있습니다.\r\n"
                   L"\u2022 모든 설정과 21개 언어 전환이 재시작 없이 실시간으로 저장 및 적용됩니다.\r\n"
                   L"\u2022 창을 자유롭게 이동하고 위치 잠금, 마우스 통과, 투명도를 설정할 수 있습니다.\r\n"
                   L"\u2022 글꼴, 항목별 색상, 작업 표시줄 그래프, Windows 11 위젯 여백을 맞춤 설정할 수 있습니다.\r\n"
                   L"\u2022 최소화 (-)는 작업 표시줄로 이동하며 닫기 (×) 동작은 메인 창 \u2192 기타 기능에서 선택합니다.\r\n"
                   L"\u2022 프로그램 폴더 저장이 기본 포터블 모드이며 원자적 (.bak) 복구와 config-backup\\ 초기화를 지원합니다.\r\n"
                   L"\u2022 텍스트 또는 표시 항목을 클릭하면 해당 색상 행이 깜박이며, 한 번 클릭으로 색상을 변경할 수 있습니다.\r\n"
                   L"\u2022 메인 창 \u2192 기타 기능 \u2192 백업... 에서 자동 전체 백업(backup.env)과 선택 복원을 설정할 수 있습니다.\r\n"
                   L"\u2022 센서는 LibreHardwareMonitor 0.9.6.0을 사용하며 CPU/메인보드는 선택적 PawnIO를 지원합니다.\r\n"
                   L"\u2022 네트워크 어댑터를 선택하고 skins\\ 폴더에 .ini / .xml 스킨을 추가할 수 있습니다.";
        if (bcp == L"zh-CN")
            return L"\u2022 右键点击悬浮窗或托盘图标即可打开选项、皮肤、历史流量和连接详情（打开其他窗口时同样可用）。\r\n"
                   L"\u2022 所有设置与 21 种语言切换均会实时保存并生效，无需重启程序。\r\n"
                   L"\u2022 可自由拖动悬浮窗，并启用锁定位置、鼠标穿透或调整透明度。\r\n"
                   L"\u2022 支持自定义字体、单项颜色、任务栏图表（柱状/折线）以及 Windows 11 小组件间距。\r\n"
                   L"\u2022 最小化 (-) 收至任务栏；关闭按钮 (×) 可在主窗口 \u2192 其他功能中选择最小化到托盘或退出程序。\r\n"
                   L"\u2022 默认保存到程序目录（便携模式），支持原子写入 (.bak) 自动恢复与 config-backup\\ 出厂重置备份。\r\n"
                   L"\u2022 点击指标文本或显示项目中的任意行，对应颜色行会闪烁提示，单击色块即可修改颜色。\r\n"
                   L"\u2022 通过主窗口 \u2192 其他功能 \u2192 备份... 可计划完整备份 (backup.env) 并按范围选择性恢复。\r\n"
                   L"\u2022 硬件传感器使用 LibreHardwareMonitor 0.9.6.0（无旧版驱动误报），CPU/主板温度可选安装 PawnIO。\r\n"
                   L"\u2022 可在选择网络连接中指定网卡，并在 skins\\ 文件夹中添加 .ini / .xml 皮肤。";
        if (bcp == L"zh-TW")
            return L"\u2022 右鍵點擊浮動視窗或系統匣圖示即可開啟選項、面板、歷史流量與連線詳細資料。\r\n"
                   L"\u2022 所有設定與 21 種語言切換都會即時儲存並套用，無需重新啟動程式。\r\n"
                   L"\u2022 可自由拖曳浮動視窗，並開啟鎖定位置、滑鼠穿透或調整透明度。\r\n"
                   L"\u2022 支援自訂字型、單項色彩、工作列圖表（長條/連續）及 Windows 11 小工具間距。\r\n"
                   L"\u2022 最小化 (-) 收至工作列；關閉按鈕 (×) 可在主視窗 \u2192 其他功能中選擇最小化至系統匣或結束程式。\r\n"
                   L"\u2022 預設儲存至程式資料夾（可攜模式），支援原子寫入 (.bak) 自動復原與 config-backup\\ 還原備份。\r\n"
                   L"\u2022 點擊指標文字或顯示項目的任一列，對應色彩列會閃爍提示，單擊色塊即可更改色彩。\r\n"
                   L"\u2022 透過主視窗 \u2192 其他功能 \u2192 備份... 可排程完整備份 (backup.env) 並依範圍選擇還原。\r\n"
                   L"\u2022 硬體感測器使用 LibreHardwareMonitor 0.9.6.0（無舊版驅動程式誤判），CPU/主機板溫度可選裝 PawnIO。\r\n"
                   L"\u2022 可在選擇網路連線中指定介面卡，並在 skins\\ 資料夾新增 .ini / .xml 面板。";
        return L"\u2022 Right-click the floating window or tray icon to open Options, Skins, Traffic History, and Connection Details (even with other dialogs open).\r\n"
               L"\u2022 All settings and switches across all 21 languages save and apply in real time without restarting.\r\n"
               L"\u2022 Drag the floating window freely; enable Lock Window Position, Mouse Penetrate, or adjust opacity.\r\n"
               L"\u2022 Customize fonts, per-item colors, taskbar usage graphs (Bars or Continuous), and Windows 11 Widgets spacing.\r\n"
               L"\u2022 Minimize (-) sends Options to the taskbar; Close (×) is configurable in Main Window \u2192 Other Functions (tray by default or exit).\r\n"
               L"\u2022 Save to program directory is the portable default with atomic (.bak) recovery and factory reset backups in config-backup\\.\r\n"
               L"\u2022 Click any row in Metric Texts or Displayed Metrics to flash its matching row in Color Settings; single-click any swatch to edit it.\r\n"
               L"\u2022 Use Main Window \u2192 Other Functions \u2192 Backup... to schedule full-app backups (backup.env) with selective per-window restore.\r\n"
               L"\u2022 Hardware sensors use LibreHardwareMonitor 0.9.6.0 (no legacy drivers flagged by Defender); optional signed PawnIO for CPU/motherboard.\r\n"
               L"\u2022 Pick specific adapters under Select Network Connections and place custom .ini / .xml skins inside skins\\.";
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
        if (bcp == L"pt-BR" || bcp == L"pt-PT") { showCompact = L"Mostrar Texto Compacto"; showExpanded = L"Mostrar Texto Completo"; checkboxLabel = L"Abreviar nomes das métricas no widget"; }
        else if (bcp.rfind(L"es", 0) == 0) { showCompact = L"Mostrar Texto Compacto"; showExpanded = L"Mostrar Texto Completo"; checkboxLabel = L"Abreviar nombres de métricas en el widget"; }
        else if (bcp.rfind(L"fr", 0) == 0) { showCompact = L"Afficher Le Texte Compact"; showExpanded = L"Afficher Le Texte Complet"; checkboxLabel = L"Abréger les noms des métriques sur le widget"; }
        else if (bcp.rfind(L"de", 0) == 0) { showCompact = L"Kompakten Text Anzeigen"; showExpanded = L"Vollständigen Text Anzeigen"; checkboxLabel = L"Messwertnamen im Widget abkürzen"; }
        else if (bcp.rfind(L"it", 0) == 0) { showCompact = L"Mostra Testo Compatto"; showExpanded = L"Mostra Testo Completo"; checkboxLabel = L"Abbrevia nomi delle metriche nel widget"; }
        else if (bcp.rfind(L"nl", 0) == 0) { showCompact = L"Compacte Tekst Tonen"; showExpanded = L"Volledige Tekst Tonen"; checkboxLabel = L"Metrieknamen in widget afkorten"; }
        else if (bcp.rfind(L"ru", 0) == 0) { showCompact = L"Компактный Текст"; showExpanded = L"Полный Текст"; checkboxLabel = L"Сокращать названия метрик в виджете"; }
        else if (bcp.rfind(L"uk", 0) == 0) { showCompact = L"Компактний Текст"; showExpanded = L"Повний Текст"; checkboxLabel = L"Скорочувати назви метрик у віджеті"; }
        else if (bcp.rfind(L"pl", 0) == 0) { showCompact = L"Pokaż Krótki Tekst"; showExpanded = L"Pokaż Pełny Tekst"; checkboxLabel = L"Skracaj nazwy metryk w widżecie"; }
        else if (bcp.rfind(L"tr", 0) == 0) { showCompact = L"Kısa Metin Göster"; showExpanded = L"Tam Metin Göster"; checkboxLabel = L"Widget'ta ölçüm adlarını kısalt"; }
        else if (bcp.rfind(L"hu", 0) == 0) { showCompact = L"Tömör Szöveg Megjelenítése"; showExpanded = L"Teljes Szöveg Megjelenítése"; checkboxLabel = L"Mérőszámnevek rövidítése a widgeten"; }
        else if (bcp.rfind(L"sl", 0) == 0) { showCompact = L"Prikaži Kratko Besedilo"; showExpanded = L"Prikaži Polno Besedilo"; checkboxLabel = L"Skrajšaj imena meritev v pripomočku"; }
        else if (bcp.rfind(L"he", 0) == 0) { showCompact = L"הצג טקסט קצר"; showExpanded = L"הצג טקסט מלא"; checkboxLabel = L"קצר שמות מדדים בווידג'ט"; }
        else if (bcp.rfind(L"vi", 0) == 0) { showCompact = L"Hiện Chữ Rút Gọn"; showExpanded = L"Hiện Chữ Đầy Đủ"; checkboxLabel = L"Viết tắt tên chỉ số trên widget"; }
        else if (bcp.rfind(L"ja", 0) == 0) { showCompact = L"短縮テキストを表示"; showExpanded = L"完全テキストを表示"; checkboxLabel = L"ウィジェットの指標名を短縮表示"; }
        else if (bcp.rfind(L"ko", 0) == 0) { showCompact = L"짧은 텍스트 표시"; showExpanded = L"전체 텍스트 표시"; checkboxLabel = L"위젯의 지표 이름 줄이기"; }
        else if (bcp == L"zh-CN") { showCompact = L"显示简短文本"; showExpanded = L"显示完整文本"; checkboxLabel = L"在小组件中缩写指标名称"; }
        else if (bcp == L"zh-TW") { showCompact = L"顯示簡短文字"; showExpanded = L"顯示完整文字"; checkboxLabel = L"在小工具中縮寫指標名稱"; }
        else { showCompact = L"Show Compact Text"; showExpanded = L"Show Full Text"; checkboxLabel = L"Abbreviate metric names on widget"; }
    }

    inline std::wstring GetShortMetricLabel(DisplayItem item)
    {
        const std::wstring bcp = CurrentBcp47();
        if (item == TDI_MEMORY)
        {
            if (bcp == L"nl") return L"GEH: ";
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
            if (bcp == L"nl") return L"SCH: ";
            if (bcp.rfind(L"ru", 0) == 0 || bcp.rfind(L"uk", 0) == 0) return L"ДСК: ";
            if (bcp.rfind(L"sl", 0) == 0) return L"TD: ";
            if (bcp.rfind(L"he", 0) == 0) return L"דיסק: ";
            if (bcp == L"zh-CN") return L"硬盘: ";
            if (bcp == L"zh-TW") return L"硬碟: ";
            return L"HDD: ";
        }
        if (item == TDI_MAIN_BOARD_TEMP)
        {
            if (bcp == L"pt-BR" || bcp == L"pt-PT") return L"PL.M: ";
            if (bcp.rfind(L"fr", 0) == 0) return L"CM: ";
            if (bcp.rfind(L"ru", 0) == 0 || bcp.rfind(L"uk", 0) == 0) return L"МП: ";
            if (bcp.rfind(L"sl", 0) == 0) return L"MP: ";
            if (bcp.rfind(L"vi", 0) == 0) return L"MB: ";
            if (bcp.rfind(L"he", 0) == 0) return L"לוח אם: ";
            if (bcp.rfind(L"ja", 0) == 0 || bcp.rfind(L"ko", 0) == 0) return L"MB: ";
            if (bcp == L"zh-CN") return L"主板: ";
            if (bcp == L"zh-TW") return L"主機板: ";
            return L"MBD: ";
        }
        return CommonDisplayItem(item).DefaultString(true);
    }

    inline const wchar_t* GetWindowColorMenuLabel()
    {
        const std::wstring bcp = CurrentBcp47();
        if (bcp == L"pt-BR") return L"Configurações de Cor da Janela...";
        if (bcp == L"pt-PT") return L"Definições de Cor da Janela...";
        if (bcp.rfind(L"es", 0) == 0) return L"Configuración de Color de Ventana...";
        if (bcp.rfind(L"fr", 0) == 0) return L"Couleurs de la Fenêtre...";
        if (bcp.rfind(L"de", 0) == 0) return L"Fensterfarbeinstellungen...";
        if (bcp.rfind(L"it", 0) == 0) return L"Impostazioni Colore Finestra...";
        if (bcp.rfind(L"nl", 0) == 0) return L"Vensterkleurinstellingen...";
        if (bcp.rfind(L"ru", 0) == 0) return L"Настройки Цвета Окна...";
        if (bcp.rfind(L"uk", 0) == 0) return L"Налаштування Кольору Вікна...";
        if (bcp.rfind(L"pl", 0) == 0) return L"Ustawienia Koloru Okna...";
        if (bcp.rfind(L"tr", 0) == 0) return L"Pencere Renk Ayarları...";
        if (bcp.rfind(L"hu", 0) == 0) return L"Ablak Színbeállításai...";
        if (bcp.rfind(L"sl", 0) == 0) return L"Nastavitve Barve Okna...";
        if (bcp.rfind(L"he", 0) == 0) return L"הגדרות צבע חלון...";
        if (bcp.rfind(L"vi", 0) == 0) return L"Cài Đặt Màu Cửa Sổ...";
        if (bcp == L"zh-CN") return L"窗口颜色设置...";
        if (bcp == L"zh-TW") return L"視窗色彩設定...";
        if (bcp.rfind(L"ja", 0) == 0) return L"ウィンドウ色の設定...";
        if (bcp.rfind(L"ko", 0) == 0) return L"창 색상 설정...";
        return L"Window Color Settings...";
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
            L"Escopo do Backup (janelas e dados)", L"Janela Principal", L"Barra de Tarefas",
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
            L"Âmbito da Cópia (janelas e dados)", L"Janela Principal", L"Barra de Tarefas",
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
            L"Backup Scope (windows & data)", L"Main Window", L"Taskbar",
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
            return shown ? L"Ocultar Widgets do Ambiente de Trabalho" : L"Mostrar Widgets no Ambiente de Trabalho";
        if (bcp == L"pt-BR" || bcp.rfind(L"pt", 0) == 0)
            return shown ? L"Ocultar Widgets da Área de Trabalho" : L"Mostrar Widgets na Área de Trabalho";
        if (bcp.rfind(L"zh-TW", 0) == 0 || bcp.rfind(L"zh-HK", 0) == 0 || bcp.rfind(L"zh-Hant", 0) == 0)
            return shown ? L"隱藏桌面小工具" : L"顯示桌面小工具";
        if (bcp.rfind(L"zh", 0) == 0)
            return shown ? L"隐藏桌面小组件" : L"显示桌面小组件";
        if (bcp.rfind(L"es", 0) == 0)
            return shown ? L"Ocultar Widgets del Escritorio" : L"Mostrar Widgets en el Escritorio";
        if (bcp.rfind(L"fr", 0) == 0)
            return shown ? L"Masquer les Widgets du Bureau" : L"Afficher les Widgets sur le Bureau";
        if (bcp.rfind(L"de", 0) == 0)
            return shown ? L"Desktop-Widgets ausblenden" : L"Desktop-Widgets anzeigen";
        if (bcp.rfind(L"it", 0) == 0)
            return shown ? L"Nascondi Widget dal Desktop" : L"Mostra Widget sul Desktop";
        if (bcp.rfind(L"nl", 0) == 0)
            return shown ? L"Bureaubladwidgets verbergen" : L"Bureaubladwidgets tonen";
        if (bcp.rfind(L"ru", 0) == 0)
            return shown ? L"Скрыть виджеты с рабочего стола" : L"Показать виджеты на рабочем столе";
        if (bcp.rfind(L"uk", 0) == 0)
            return shown ? L"Приховати віджети з робочого столу" : L"Показати віджети на робочому столі";
        if (bcp.rfind(L"pl", 0) == 0)
            return shown ? L"Ukryj widżety z pulpitu" : L"Pokaż widżety na pulpicie";
        if (bcp.rfind(L"tr", 0) == 0)
            return shown ? L"Masaüstü Widget'larını Gizle" : L"Masaüstü Widget'larını Göster";
        if (bcp.rfind(L"hu", 0) == 0)
            return shown ? L"Asztali widgetek elrejtése" : L"Asztali widgetek megjelenítése";
        if (bcp.rfind(L"sl", 0) == 0)
            return shown ? L"Skrij gradnike z namizja" : L"Prikaži gradnike na namizju";
        if (bcp.rfind(L"he", 0) == 0)
            return shown ? L"הסתר ווידג'טים משולחן העבודה" : L"הצג ווידג'טים בשולחן העבודה";
        if (bcp.rfind(L"vi", 0) == 0)
            return shown ? L"Ẩn tiện ích khỏi màn hình nền" : L"Hiện tiện ích trên màn hình nền";
        if (bcp.rfind(L"ja", 0) == 0)
            return shown ? L"デスクトップウィジェットを非表示" : L"デスクトップウィジェットを表示";
        if (bcp.rfind(L"ko", 0) == 0)
            return shown ? L"바탕 화면 위젯 숨기기" : L"바탕 화면 위젯 표시";
        return shown ? L"Hide Desktop Widgets" : L"Show Desktop Widgets";
    }
}
