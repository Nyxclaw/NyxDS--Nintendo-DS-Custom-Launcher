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
