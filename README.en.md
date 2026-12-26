# vMAR.LSS.EN

[Español](README.md) · [English](README.en.md)

## Purpose

Provides the initial English profile.

## Flow

```mermaid
flowchart TD
  n0["English profile"]
  n1["multilingual engine"]
  n2["analysis"]
  n0 --> n1 --> n2
```

## Dependencies

- [vMAR.LSS.Multilingue](https://github.com/RubenMoreValencia/vMAR.LSS.Multilingue)

Place LSS repositories in sibling directories with the names shown. Transitive dependencies are required. External revisions are pinned in the existing contracts and lock files. Record LSS commits after publication.

## Python

Requires Python 3.10+, CMake 3.21+ and a C23 compiler. The interface runs the C engine without additional Python packages. Run from the project root.

```bash
python3 python/vmar_lss_en.py build
python3 python/vmar_lss_en.py run -- 'Evidence confirms improvement.' 'What evidence confirms improvement?'
```

```python
from vmar_lss_en import analyze
result = analyze('Evidence confirms improvement.', 'What evidence confirms improvement?')
```

From the project root, run examples with PYTHONPATH=python to enable imports.

## Validation and publication

See RELEASE_ID.json for historical status and docs/VALIDACION_PUBLICACION.md for current checks. Preserve contracts and R references. Publish this directory as the repository root. The owner manages commits and publication.

H22 adds contextual contracts and pilot validation. See docs/VALIDACION_H22.md and docs/CONTRATO_H22.md.
