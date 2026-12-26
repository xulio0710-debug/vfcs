# VFCS v1.0.0 by Prod Gebe  (estado: Milestone 01)

## Compilar en Windows
Requisitos: Visual Studio 2022 (Desarrollo para escritorio con C++), CMake 3.22+, Git.

    cmake -B build -G "Visual Studio 17 2022" -A x64
    cmake --build build --config Release
    build\Release\VFCSTests.exe

Copia `build\VFCS_artefacts\Release\VST3\VFCS.vst3` a `C:\Program Files\Common Files\VST3\`
y en FL Studio usa Options > Manage plugins > Find installed plugins.

Sin Visual Studio: sube todo a un repositorio de GitHub (incluida la carpeta .github),
abre Actions y descarga el artefacto VFCS-VST3-Windows-x64.

## Hecho
Proyecto CMake/JUCE 8.0.4, 32 parámetros automatizables, guardado de estado,
interfaz escalable, lectura de BPM y compás. El audio pasa sin procesar.

## Pendiente
Captura y forma de onda (M02), motores DSP (M03-M08), exportación (M09),
presets y ajustes (M10), instalador (M11).
