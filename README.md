# GIEIA-Informatica-I

Repositorio de prácticas y trabajos académicos para la asignatura **Informática I (237)** del Grado en Ingeniería Electrónica e Industrial Aplicada (GIEIA).

## 📚 Estructura del Proyecto

### Prácticas Guiadas
Conjunto de ejercicios progresivos realizados durante el curso:

- **`Practica 1/`** - Introducción a VCL y controles básicos de interfaz
- **`Practica 2/`** - Continuación de conceptos básicos de GUI
- **`Practica 3/`** - Desarrollo avanzado de formularios
- **`Practica 4/`** - Programación orientada a objetos (clases `circulo` y `rect`)
- **`Practica 5/`** - Integración con hardware NI DAQmx (adquisición de datos)
- **`Practica 6/`** - Procesamiento avanzado de señales NI DAQmx
- **`Practica 7/`** - Aplicaciones complejas con DAQmx

### Biblioteca Compartida
- **`SimSeny/`** - Librería de utilidades para manejo de dispositivos NI USB-6008, procesamiento de señales y componentes visuales reutilizables

### Trabajos Académicos
Evolución de un proyecto integrador con diferentes versiones:

- **V1 - UI** - Interfaz de usuario inicial
- **V2 - PI** - Integración de controlador PI
- **V3 - DM** - Módulo de datos
- **V4 - SM** - Módulo de seguridad
- **V5 - CM** - Módulo de configuración
- **V6 - Extras** - Características adicionales
- **V7 - SaveConfig** - Persistencia de configuración
- **V8 - Secuenciador** - Secuenciación de procesos
- **V9 - Lorena** - Branch de desarrollo (Lorena)
- **V10 - Lorena2** - Continuación del desarrollo
- **V11 - BugFix** - Corrección de bugs
- **V12 - Idiomas** - Soporte multiidioma
- **V13 - Final** - Versión final

## 🛠️ Tecnologías Utilizadas

- **Lenguaje:** C++ (C++Builder/Embarcadero)
- **Framework GUI:** VCL (Visual Component Library)
- **Hardware:** NI DAQmx (National Instruments Data Acquisition modules)
- **Dispositivos:** NI USB-6008 para adquisición de datos analógica/digital
- **Compilador:** Borland C++ Builder

## 📋 Requisitos

- C++ Builder (Embarcadero RAD Studio) o equivalente
- Drivers NI DAQmx instalados (para practicas 5-7 y trabajos académicos)
- Windows 32-bit o 64-bit

## 🚀 Compilación

Cada carpeta contiene un archivo `.cbproj` (proyecto C++ Builder). Para compilar:

1. Abre el archivo `.cbproj` en C++ Builder
2. Configura el destino (Debug/Release, Win32/Win64)
3. Ejecuta **Build > Build Project** o presiona F9

## 📝 Notas

- Los directorios `__history/` y `__recovery/` contienen archivos de recuperación automática
- El directorio `Win32/` contiene archivos compilados y binarios
- Los archivos `.dfm` son formularios visuales de VCL
- Los archivos `.h` son cabeceras (headers)
- Los archivos `.cpp` contienen la implementación

## 👤 Autor

**neon21cloud**

## 📄 Licencia

Este proyecto es académico. Consulta con el instructor sobre los términos de distribución.

---

*Actualizado: 2026*
