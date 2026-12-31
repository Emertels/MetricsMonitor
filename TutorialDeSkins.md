# Guia de criação de skins — MetricsMonitor V1.1.0

Cada skin fica em uma subpasta dentro de `skins\` (no mesmo diretório do `MetricsMonitor.exe`). O nome da pasta é o nome exibido na janela **Trocar Skin**.

## Arquivos de uma skin

| Arquivo | Descrição |
| --- | --- |
| `background.png` / `background.bmp` | Fundo do modo compacto (PNG suporta transparência). |
| `background_l.png` / `background_l.bmp` | Fundo do modo expandido ("Mostrar mais informações"). |
| `skin.xml` *(recomendado)* | Configuração completa (suporta GPU, disco, temperatura, frequência e plugins). |
| `skin.ini` | Formato legado (upload, download, CPU e memória). |

## Exemplo mínimo de `skin.xml`

```xml
<root>
	<skin>
		<text_color>16777215,16777215,16777215,16777215,16777215,16777215,16777215,16777215,16777215</text_color>
		<specify_each_item_color>1</specify_each_item_color>
		<font name="Segoe UI" size="10" style="0"/>
	</skin>
	<layout text_height="20" no_label="0">
		<layout_l width="236" height="107">
			<cpu x="14" y="3" width="106" align="0" show="1"/>
			<memory x="88" y="3" width="106" align="0" show="1"/>
			<gpu x="162" y="3" width="106" align="0" show="1"/>
			<up x="14" y="27" width="106" align="0" show="1"/>
			<down x="122" y="27" width="106" align="0" show="1"/>
			<cpu_temperature x="32" y="57" width="94" align="0" show="1"/>
			<gpu_temperature x="32" y="83" width="94" align="0" show="1"/>
			<hdd_temperature x="142" y="57" width="94" align="0" show="1"/>
			<main_board_temperature x="142" y="83" width="94" align="0" show="1"/>
		</layout_l>
		<layout_s width="236" height="50">
			<cpu x="14" y="3" width="106" align="0" show="1"/>
			<memory x="88" y="3" width="106" align="0" show="1"/>
			<gpu x="162" y="3" width="106" align="0" show="1"/>
			<up x="14" y="27" width="106" align="0" show="1"/>
			<down x="122" y="27" width="106" align="0" show="1"/>
		</layout_s>
	</layout>
	<preview width="250" height="170">
		<l x="0" y="0"/>
		<s x="0" y="112"/>
	</preview>
</root>
```

## Dicas

- **Idioma automático dos rótulos:** omita o bloco `<display_text>` para que os rótulos (`UP`, `DOWN`, `MEM`, `GPU`, `DISCO`, `PL.M`, etc.) sigam automaticamente o idioma ativo. Desde a **V1.0.0**, rótulos em chinês presentes em skins de terceiros também são traduzidos automaticamente quando a interface não está em chinês.
- **Modo compacto (`V1.1.0`):** skins com texto suportam opcionalmente `compact_width`, `compact_x`, `supports_compact_text` e `baked_memory_rect_l`; as skins padrão `Skin 00 (Default)` e `Skin 01 (Blue)` usam `236 px` (completo) e `206 px` (abreviado).
- **Cores:** os valores em `<text_color>` são inteiros `COLORREF` (`R + G*256 + B*65536`).
- **Alinhamento (`align`):** `0` = esquerda, `1` = direita, `2` = centralizado, `3` = rótulo à esquerda e valor à direita.
- **Estilo da fonte (`style`):** bitmask — `1` negrito, `2` itálico, `4` sublinhado, `8` tachado.
