> **Continuidad H21** · Consulta [el expediente de cierre](docs/CIERRE_H21.md). H20 aprobado por el investigador. H21 pendiente de aceptación local.

# vMAR.LSS.EN

[Español](README.md) · [English](README.en.md)

## Función

Aporta el perfil inglés inicial.

## Flujo

```mermaid
flowchart TD
  n0["Perfil inglés"]
  n1["motor multilingüe"]
  n2["análisis"]
  n0 --> n1 --> n2
```

## Dependencias

- [vMAR.LSS.Multilingue](https://github.com/RubenMoreValencia/vMAR.LSS.Multilingue)

Ubica los repositorios LSS como carpetas hermanas con los nombres indicados. Se requieren las dependencias transitivas. Las revisiones externas se fijan en los contratos y archivos lock existentes. Registra los commits LSS después de publicar.

## Python

Requiere Python 3.10+, CMake 3.21+ y un compilador C23. La interfaz ejecuta el motor C sin paquetes Python adicionales. Ejecuta desde la raíz del proyecto.

```bash
python3 python/vmar_lss_en.py build
python3 python/vmar_lss_en.py run -- 'Evidence confirms improvement.' 'What evidence confirms improvement?'
```

```python
from vmar_lss_en import analyze
result = analyze('Evidence confirms improvement.', 'What evidence confirms improvement?')
```

Desde la raíz, ejecuta los ejemplos con PYTHONPATH=python para habilitar las importaciones.

## Validación y publicación

Consulta RELEASE_ID.json para el estado histórico y docs/VALIDACION_PUBLICACION.md para las comprobaciones actuales. Conserva los contratos y referencias R. Publica el contenido de esta carpeta como raíz del repositorio. Los commits y la publicación corresponden al propietario.


## H19 · Coordinación

`lss_en_analyze` produce el resultado compartido de Multilingue. Las firmas se pueden contrastar con el perfil ES o con la ruta española nativa usando la API de alineación de Multilingue. El vocabulario inglés sigue siendo un piloto curado.

## LSS-H22 · Candidato de validación

La revisión H22 añade contratos contextuales compatibles con las interfaces existentes. Consulte [la validación](docs/VALIDACION_H22.md) para el alcance y las limitaciones.
