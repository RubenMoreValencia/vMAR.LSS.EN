# vMAR.LSS.EN · LSS-H10

Primer perfil inglés C23 sobre vMAR.LSS.Multilingue y los contratos H02. Incluye vocabulario piloto curado, flexión explícita de formas seleccionadas, auxiliares, negación, modalidad, intención, relaciones y evidencia. El paquete no reemplaza los motores españoles H04–H09.

## Directorios

~~~text
vMAR_LSS_Proyecto/
  vMAR.LSS/
  vMAR.LSS.Multilingue/
  vMAR.LSS.EN/
~~~

Extraiga ambos proyectos en el directorio de trabajo. H02 debe estar disponible como fuente hermana o paquete instalado.

## Lion C / macOS

~~~sh
cd /Users/rubenmorevalencia/Desktop/vMAR_LSS_Proyecto/vMAR.LSS.EN
cmake -S . -B build-h10 -DCMAKE_BUILD_TYPE=Debug -DCMAKE_C_COMPILER=clang
cmake --build build-h10 --parallel
ctest --test-dir build-h10 --output-on-failure
./build-h10/lss_en_cli "Evidence may not confirm improvement." "What evidence confirms improvement?"
~~~

La salida JSON incluye el documento H02, intención, alternativas léxicas, métricas y predicados sin resolver. Los índices de alternativas se refieren a las entradas del perfil inglés.

## RStudio

~~~r
setwd("/Users/rubenmorevalencia/Desktop/vMAR_LSS_Proyecto/vMAR.LSS.EN")
source("scripts/validar_H10.R", encoding = "UTF-8")
~~~

El oráculo R implementa las reglas SVO del piloto y compara intención, relaciones y predicados incompletos con C y las anotaciones del banco. Usa los mismos datos léxicos exportados en reference. No requiere paquetes adicionales. La comparación R–C se refiere al nuevo piloto, que todavía no tiene una biblioteca inglesa original en SemLexPLN.

## Evaluación

El banco contiene 14 casos ingleses y 8 españoles, con 4 pares de equivalencia conceptual. Incluye negación, modalidad, desconocidos, separación de cláusulas y predicados incompletos. CTest ejecuta el contraste mediante Python si está disponible. Las pruebas C de contratos se ejecutan siempre.

Los casos fueron construidos para verificar el contrato y las reglas. Los resultados del piloto no estiman rendimiento en corpus independientes. Consulte docs/ALCANCE.md y reference/es_h03_correspondencia.tsv.

## Dependencias e instalación

CMake admite `VMAR_LSS_MLNG_SOURCE_DIR` para otra ruta del núcleo o su paquete instalado mediante `CMAKE_PREFIX_PATH`. Instale primero H02, luego Multilingue y finalmente EN para disponer de los tres paquetes CMake. El paquete EN exporta `vmar_lss_en::vmar_lss_en`.

La aceptación local y la publicación en GitHub quedan bajo control del investigador.

## Corrección R1

Esta revisión corrige la asignación de LSS_PILOT_ES al objetivo lss_en_eval. El evaluador comprueba ahora --profile para ambos ejecutables. Mantenga vMAR.LSS.Multilingue y vMAR.LSS sin cambios. Reconfigure y reconstruya build-h10 antes de ejecutar CTest y RStudio.
