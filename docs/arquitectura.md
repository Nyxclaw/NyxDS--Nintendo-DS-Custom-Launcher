# Arquitectura aprobada · revisión 1

## Plataforma y alcance

Nintendo DSi XL, R4 SDHC Dual-Core Smart Update 2023 de r4isdhc.com.cn, microSD de 32 GB. El respaldo incluye documentación de Wood 1.62. La versión instalada sigue sin confirmarse. Foundation 0.3 arrancó y completó una prueba en la DSi XL. El bloqueo en «Cargando…» observado con juegos sigue en investigación.

NyxDS será una aplicación homebrew NyxDS.nds lanzada inicialmente desde Wood. Mantener el menú de Nintendo, _DSMENU.DAT, __rpg y las partidas .nds.sav intactos. Evaluar arranque directo solo tras probar ejecución y recuperación. El primer arranque directo garantizable por diseño es la biblioteca al entrar en NyxDS. No prometer control sobre la pantalla previa de Wood.

## Componentes y dependencias

| Ruta objetivo | Decisión |
|---|---|
| core/ | C++17 portable, catálogo, filtros, navegación, preferencias y acciones. Sin dependencias de gráficos, FAT ni Windows. Evitar excepciones, RTTI y asignaciones por fotograma. |
| platform/nds/ | devkitARM, libnds y Make. Adaptadores de entrada, reloj, almacenamiento FAT, render 2D y lanzamiento. Confirmar versiones al compilar y fijarlas en la guía. |
| companion/ | HTML, CSS y JS locales. Mantener la versión portátil. Separar módulos al crecer. Añadir escritura voluntaria en carpeta con exportación manual de respaldo. Posponer empaquetado de escritorio hasta validar el flujo. |
| tests/ | CMake y CTest para núcleo en PC. Fixtures sintéticos compartidos con JS. Playwright para navegador. melonDS para validar interfaz nativa. |
| assets/ | Originales propios y conversión en PC. Tema de emergencia incorporado en el ejecutable. |

Una sola escena activa. Cada cuadro recoge entrada, traduce acciones, avanza trabajo acotado y actualiza gráficos al sincronizar la pantalla. Escanear por lotes. Conservar solo filas visibles, claves e índices compactos. Cargar una portada a la vez. Objetivo de 60 FPS y 4 MiB de RAM de diseño en modo DS. Medir tiempo por cuadro y memoria máxima con 1, 100 y 1 000 entradas. Si se excede el presupuesto, retirar fondos y animaciones antes de sacrificar entrada o legibilidad.

### Foundation 0.3 · Superficies y entrada

`platform/nds/main.cpp` configura el motor principal arriba y el secundario abajo. Cada uno usa un fondo BG3 de 256 × 256 píxeles de 16 bits. Los bancos A y C reservan 128 KiB de VRAM cada uno. Solo se dibujan las 192 filas visibles. La aplicación no duplica esas superficies en RAM principal. El adaptador espera el inicio del borrado vertical, lee las teclas y traduce los datos del lápiz a coordenadas de pantalla.

`display.cpp` contiene una escena de diagnóstico independiente del catálogo. Conserva por separado los botones pulsados, los ya comprobados y los puntos alcanzados. Al soltar el lápiz mantiene la última posición y retira la cruz. El paisaje se dibuja al iniciar. Después solo se actualizan los botones, cifras y regiones del panel que cambian. La rutina de dibujo usa escrituras de 16 bits y se prueba en PC con dos arreglos equivalentes.

Los contadores y el tipo de letra de esta prueba son específicos del diagnóstico. La tipografía completa, el foco de navegación y la medición de cuadros pertenecen a Eclipse. El diagnóstico no inicializa un explorador ni escribe en la tarjeta.

### Eclipse 0.4 · Biblioteca de muestra

`core/library.cpp` toma un inventario en orden de presentación y espacio para un índice entero por juego. Mantiene un cursor y la primera fila visible por colección. Cambiar de colección o quitar un favorito de la lista filtrada reconstruye los índices. Mover el foco y consultar una fila cuestan tiempo constante. Si se elimina el favorito de una ficha filtrada, se cierra la ficha y se selecciona el vecino válido. La biblioteca vacía no tiene entrada seleccionada.

`platform/nds/demo.hpp` contiene solo doce nombres ficticios. El orden de esta muestra es fijo. Al incorporar el lector de catálogo, mantener aparte el inventario ordenado por bytes que requiere la importación. Las etiquetas de dos cifras y la composición de los títulos de 0.4 se diseñaron para la muestra. Adaptar ambas a nombres largos e inventarios mayores en Archive.

`controls.cpp` convierte entradas en acciones del núcleo. Las direcciones repiten tras 20 cuadros y luego cada cinco. Al soltar el lápiz se acepta el toque solo si se mantuvo dentro de seis píxeles del origen en ambos ejes. Un arrastre desplaza una fila por cada 28 píxeles verticales. `eclipse.cpp` conserva una vista de cinco rutas y sus indicadores para comparar con el estado anterior. El dibujo reutiliza los glifos de Foundation y añade minúsculas y acentos. El reloj viene de la consola. En DS, los rectángulos de al menos 64 píxeles de ancho se rellenan por DMA con el canal 3 de libnds. Una banda de pantalla completa necesita una sola transferencia. Los glifos y trazos cortos mantienen las escrituras directas de 16 bits. En PC se conserva el dibujo directo como referencia.

`eclipse_main.cpp` mide con los ticks de Calico desde la lectura de entrada hasta el final del dibujo, después de la espera vertical. START muestra los cuadros medidos, los que recibieron una acción, el máximo en microsegundos y cuántos superaron 16 666 µs. Se excluyen el arranque y la estancia en este panel. Los tiempos no miden la frecuencia de presentación del emulador ni la autonomía en una DSi XL.

### Archive 0.5 · Lectura de la R4

El destino `archive` de Make comparte la inicialización de vídeo y el bucle de Eclipse. Solo Archive enlaza `-lfat` del grupo `nds-dev`. En el contenedor fijado, `libfat-nds 2.1.0-4` ofrece la API de compatibilidad sobre libdvm y FatFs. Se incluyen [sus licencias](../platform/nds/ARCHIVE-NOTICES.txt). Tras `fatInitDefault()`, las consultas usan explícitamente `fat:/`, el volumen DLDI de la R4. No se usa la SD lateral como alternativa. La aplicación solo enumera directorios y consulta metadatos. No intenta abrir el contenido de los juegos ni leer el catálogo.

`platform/nds/storage.cpp` recorre en profundidad mediante una pila de directorios. Procesa hasta 16 lecturas por lote, cede el control entre lotes y ordena al terminar. Mantiene hasta 16 niveles contando Juegos y aplica `nyx::validPath`. Al alcanzar un límite o fallar una lectura, se conserva lo encontrado y se advierte que la lista es parcial. El inventario tiene capacidad fija para 1 000 elementos y 1 021 000 bytes de rutas, incluidos los terminadores. La matriz está en almacenamiento estático en DS. Los índices de presentación y de la lista filtrada son independientes del orden por bytes de las rutas, que requiere el contrato v1.

`core/search.cpp` compara el nombre sin la carpeta ni la extensión. Pliega mayúsculas ASCII, las vocales españolas con tilde, ü y ñ para la búsqueda. Compara bloques de cifras sin convertirlos en enteros y desempata por ruta exacta. Para filtrar, se reserva un byte por juego. Cada cuadro examina hasta 100 nombres y detiene el lote tras alcanzar 2 400 bytes de rutas. Los resultados se muestran juntos al finalizar. Cambiar entre Todos y Favoritos reutiliza las coincidencias. La interfaz conserva los nombres originales, abrevia las etiquetas largas por ambos extremos y muestra más texto en la ficha. La fuente cubre el alfabeto español básico. Los caracteres sin glifo propio se representan con un guion.

`keyboard.cpp` mantiene separadas la consulta aplicada y la edición. B cancela la edición sin alterar los resultados. Al cerrar una ficha se conserva la ventana filtrada, y al quitar el filtro se recuperan los cursores anteriores de Todos y Favoritos. `archive.hpp` comprueba la existencia y el tipo del archivo al entrar a una ficha. Una entrada que desaparece conserva su posición y muestra una advertencia hasta volver a examinar la tarjeta al reiniciar. No hay persistencia entre arranques.

### Bridge 0.6 · Preferencias de la R4

El destino `bridge` reutiliza el inventario de Archive y llama a `nyx::importCatalog` una vez antes de crear la vista. La ruta fija es `fat:/NyxDS/catalog.tsv`. No se abre ningún juego del catálogo. Al faltar el archivo se conservan los valores predeterminados. Un error se anuncia junto a su línea. Tras importar, `bridge::Store` conserva un indicador de favorito base y otro de excepción por entrada. El almacenamiento temporal de búsqueda se reutiliza durante la carga. Una excepción solo modifica favorito. Oculto sigue bajo control del PC.

`fat:/NyxDS/user/overrides.tsv` es independiente de v1. Usa UTF-8 sin BOM y LF obligatorio, cabecera `NyxDS-stars-v1` y `star` separados por tabulador. Cada fila contiene la ruta exacta del inventario y un 0 o 1 separados por tabulador. La última fila de cada ruta prevalece. La línea final contiene `End`, tabulador y los ocho dígitos hexadecimales en minúsculas de FNV-1a de 32 bits sobre las filas de datos con sus LF. Este control detecta truncamientos accidentales, incluida la pérdida de filas completas. Companion muestra estas excepciones por separado al abrir el archivo. Se mantienen privadas y fuera de la exportación.

La DS solo abre archivos para escribir al marcar con X o retirar la excepción desde la ficha. Copia por filas al temporal `overrides.tsv.tmp`, omite el título editado y conserva incluso las rutas no detectadas en este arranque. Agrega el nuevo valor salvo al volver al de PC. Cierra, relee y valida la suma antes de rotar la versión anterior a `overrides.tsv.bak` y promover el temporal. Antes de confirmar el cambio vuelve a leer y verificar el archivo definitivo. Al iniciar, la prioridad es archivo principal válido, respaldo válido y por último temporal completo. La recuperación se aplica en memoria y avisa. Antes de reutilizar un temporal que sea la única copia válida se promueve al nombre principal. Si la lectura falla o no hay copia íntegra de unas preferencias existentes, se evita sobrescribirlas. Un fallo al guardar deja la sesión navegable y bloquea nuevos intentos hasta reiniciar. No se garantiza atomicidad en FAT.

## Catálogo v1

Destino futuro /NyxDS/catalog.tsv. UTF-8 sin BOM, LF o CRLF, cabecera exacta de tres campos NyxDS-v1, star, hidden separados por tabulador. Cada fila lleva ruta relativa, favorito y oculto. Indicadores ASCII 0 o 1. Ocultar prevalece sin borrar favorito. Ejemplo sintético con tabuladores reales.

```tsv
NyxDS-v1	star	hidden
Juegos/RPG/Luna.nds	1	0
Juegos/Demo.nds	0	1
```

- El inventario se obtiene de /Juegos y sus subcarpetas en la microSD de la R4. Aceptar extensión .nds y raíz Juegos sin distinguir mayúsculas ASCII. La clave conserva la ruta exacta del inventario, incluidos acentos y mayúsculas. Distinguir títulos homónimos por ruta. Un cambio de nombre se considera alta nueva.
- Solo separador /. Rechazar rutas absolutas, segmentos vacíos, . y .., dos puntos, barras inversas, controles, UTF-8 inválido y filas mayores de 1 024 bytes sin terminador. El archivo debe tener un nombre antes de .nds. Ignorar líneas vacías. Duplicados exactos válidos conservan la última fila. Cabecera ajena o fila inválida invalida el catálogo completo sin modificar preferencias previas. Validar antes de aplicar. Informar línea y motivo.
- Sin catálogo válido, mostrar inventario local con valores predeterminados y advertencia discreta si hubo error. Omitir referencias ausentes. Confirmar existencia y tipo al abrir. Solo ejecutar entradas descubiertas y validadas por el adaptador de almacenamiento.
- PC es dueño de presentación, temas y valores base. DS guarda exclusivamente sus cambios por campo en /NyxDS/user/overrides.tsv y actividad en /NyxDS/user/history.tsv. Una excepción local prevalece hasta elegir «Usar valor de PC». Companion debe mostrar excepciones antes de editar. Nunca sustituir user/ al importar. Última posición y filtros son locales. Futuras colecciones y títulos se guardarán aparte sin cambiar v1.
- Escrituras futuras limitadas a /NyxDS. Preparar temporal en el mismo directorio, cerrar, releer y validar, conservar anterior como .bak y promover temporal. Si falla, recuperar la última copia válida y avisar. Probar interrupciones en cada etapa. No asumir atomicidad en FAT. El modo de solo lectura sigue permitiendo navegar.

### Integración del lector 0.2.1

El adaptador entrega a `nyx::importCatalog` un lector binario y un inventario de rutas únicas ordenado por bytes UTF-8. Las rutas son vistas de memoria que debe mantener viva el adaptador. El orden de presentación se administra aparte. Una búsqueda binaria vincula cada fila al inventario. Se descartan las referencias ausentes y se mantienen los valores previos de los juegos sin fila.

El llamador aporta un byte temporal por juego. Los bits 0 y 1 contienen favorito y oculto, y el bit 2 indica coincidencia. El lector emplea dos búferes de 512 y 1 025 bytes y no reserva memoria dinámica. Esto no incluye el inventario, la pila restante ni el adaptador de almacenamiento. Solo un fin de archivo correcto permite aplicar los bits. Un error de lectura debe comunicarse con un valor negativo.

La primera línea con contenido debe ser la cabecera. Un archivo sin cabecera se rechaza en la línea 1. Una cabecera sola importa cero preferencias. Se permite omitir el salto de línea final. La ruta admite hasta 1 020 bytes al reservar cuatro para separadores e indicadores. Companion valida ese límite antes de sustituir la biblioteca abierta.

## Ejecución y actividad

Probar una aplicación propia primero. Separar solicitud, error observado y retorno confirmado. No contar un intento como partida. Si se pierde el control al arrancar, dejar sesión sin duración. Nunca sumar hasta el próximo encendido. Habilitar tiempo acumulado solo con un final fiable y reloj coherente. Comprobar apagado, reinicio y cambios de hora. No llamar «tiempo activo» al tiempo transcurrido.

Fuera de 1.0 quedan el escritorio generalista, plugins, red y editor de juegos. Los eventos opcionales se investigarán por separado, con procedencia, compatibilidad, distinción entre distribuido e inédito, copia y restauración verificadas. Sin menú de trucos generales. Los juegos originales propios tendrán proyecto independiente.
