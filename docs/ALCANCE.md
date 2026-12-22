# Evaluación de generalidad H10

## Alcance experimental

El perfil EN es una ampliación curada para el piloto. Los conceptos compartidos y las clases de relación son alineaciones manuales contextualizadas. No se presupone equivalencia universal de palabras entre idiomas.

El contraste ES usa un subconjunto de formas H03 con anotaciones de prueba y adiciones del piloto. La tabla de correspondencia identifica formas, lemas, variantes y adiciones. No se modifica el diccionario H03. Los identificadores de H03 son referencias de procedencia.

Los ejemplos de referencia en R son un oráculo independiente de la ejecución C y comparten las tablas léxicas exportadas. Los archivos entries.tsv y cues.tsv se generan con tests/export_profiles.c y se conservan para inspección. Los casos anotados de tests/pilot.tsv se comparan por separado. Los pares de tests/pairs.tsv verifican acuerdo conceptual de intención y relaciones.

## Resultados a verificar localmente

El banco contiene 14 casos EN y 8 ES. Las métricas de precisión y exhaustividad se calculan por coincidencia de relaciones completas, incluyendo tipo, polaridad y modalidad. La intención se mide por caso. Se informa también el acuerdo de predicados incompletos. Los pares miden consistencia bajo traducciones seleccionadas.

Los casos y reglas se diseñaron conjuntamente. Se requiere un corpus independiente con anotadores, particiones por documento y análisis de errores antes de inferir generalización fuera del banco.

## Límites

Se prueban oraciones simples SVO. Negación y modalidad usan marcadores dentro de una ventana previa al predicado. No se modelan alcance lógico, voz pasiva, construcciones subordinadas completas, referencia pronominal, sujeto tácito o concordancia general. Los auxiliares modales se agrupan como posibilidad en este piloto. Los desconocidos no se convierten en predicados por inferencia.

Los contratos SOV y VSO se prueban con símbolos sintéticos. Francés y otros idiomas requieren perfiles, datos y evaluación específicos. La expansión a todos los motores españoles y los experimentos aprendidos permanecen en la ruta posterior del Plan Maestro.
