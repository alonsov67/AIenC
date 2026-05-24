# C++ Workspace (Fortran + C + C++)

Repositorio base para practicar programacion con tres lenguajes en el mismo entorno:

- Fortran (`gfortran`)
- C (`clang`)
- C++ (`clang++`)

Este entorno esta pensado para macOS Apple Silicon (M1/M2/M3/M4), Visual Studio Code y compilacion local con `make`.

Nota: el `Makefile` ya incorpora la deteccion del SDK de macOS para Fortran (`xcrun --show-sdk-path`), evitando el error de enlace `ld: library 'System' not found` en versiones nuevas de macOS.

## 1) Requisitos previos

En macOS, instala primero las herramientas de compilacion de Apple:

```bash
xcode-select --install
```

Instala Homebrew si no lo tienes:

```bash
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
```

Instala Fortran:

```bash
brew install gcc
```

Verifica herramientas:

```bash
clang --version
clang++ --version
gfortran --version
make --version
lldb --version
```

### Entorno local observado (Alonso)

Este proyecto tambien funciona en tu configuracion actual con:

- Anaconda instalado en macOS
- Terminal integrada de VS Code inicializada con `conda`
- Entorno activo: `salud_ai`

Verificaciones sugeridas:

```bash
conda info --envs
echo $CONDA_DEFAULT_ENV
which python
which clang
which gfortran
```

Nota:
- La compilacion C/C++/Fortran del proyecto depende de `clang/clang++/gfortran` y `make`.
- El entorno `conda` puede convivir con estas herramientas sin conflicto.

## 2) Clonar el proyecto desde GitHub

```bash
git clone <URL_DEL_REPO> CppWorkspace
cd CppWorkspace
```

## 3) Estructura del proyecto

```text
.vscode/
  launch.json
  tasks.json
src/
  fortran/
    main.f90
  c/
    main.c
  cpp/
    main.cpp
Makefile
README.md
```

## 4) Compilacion y ejecucion

Compilar todo:

```bash
make all
```

Compilar por lenguaje:

```bash
make fortran
make c
make cpp
```

Ejecutar por lenguaje:

```bash
make run-fortran
make run-c
make run-cpp
```

Compilar un solo archivo segun extension (deja ejecutable en `bin/`):

```bash
make build-src SRC=src/cpp/hello_world.cpp
```

Compilar y ejecutar ese mismo archivo:

```bash
make run-src SRC=src/cpp/hello_world.cpp
```

Limpiar artefactos:

```bash
make clean
```

## 5) Salida de binarios

Los ejecutables quedan en:

- `bin/fortran_app`
- `bin/c_app`
- `bin/cpp_app`
- `bin/<nombre_del_fuente>` cuando uses `build-src` o `run-src`

Objetos y dependencias:

- `obj/`
- `dep/`

## 6) Flujo recomendado en VS Code

1. Abre la carpeta del proyecto en VS Code.
2. Instala extensiones:
   - C/C++ (Microsoft)
   - Modern Fortran
3. Usa `Terminal > Run Task...` para compilar o ejecutar.
4. Usa `Run and Debug` y elige una configuracion:
   - `(lldb) Fortran`
   - `(lldb) C`
   - `(lldb) C++`
5. Para compilar el archivo abierto por extension:
   - `Build Current Source`
   - `Build+Run Current Source`

`launch.json` ya esta configurado para correr cada binario y lanzar su tarea de build antes de depurar.

## 7) Proceso de desarrollo (Capitulo 1)

Para reforzar fases del desarrollo de programas:

1. Analisis del problema.
2. Diseno del algoritmo.
3. Codificacion en el lenguaje objetivo.
4. Compilacion y enlazado (`make`).
5. Ejecucion y pruebas.
6. Mantenimiento/refactor.

Puedes implementar cada ejercicio del libro en tres versiones:

- `src/fortran/ejercicio_X.f90`
- `src/c/ejercicio_X.c`
- `src/cpp/ejercicio_X.cpp`

Si agregas nuevos archivos, extiende el `Makefile` con nuevos targets o integra un esquema de multiples programas por carpeta.

## 8) Problemas comunes

- `gfortran: command not found`:
  - Ejecuta `brew install gcc`
  - Cierra y abre terminal para refrescar `PATH`

- `Operation not permitted` en carpetas protegidas:
  - Verifica permisos de la carpeta
  - Evita compilar en rutas con restricciones del sistema

- `ld: library 'System' not found` al compilar Fortran:
  - Usa este `Makefile` sin quitar `SDKROOT` y `FLDFLAGS`
  - Verifica que `xcrun --show-sdk-path` devuelve una ruta valida

- VS Code no encuentra el binario al depurar:
  - Ejecuta antes `make all`
  - Revisa que exista `bin/fortran_app`, `bin/c_app` o `bin/cpp_app`

## 9) Comandos rapidos

```bash
make info
make all
make run-cpp
make build-src SRC=src/c/main.c
make run-src SRC=src/cpp/hello_world.cpp
make clean
```

## 10) Referencia de comandos `make` (funcion + ejemplo)

- `make info`
  - Funcion: muestra ayuda de targets disponibles en el `Makefile`.
  - Ejemplo:
    ```bash
    make info
    ```

- `make fortran`
  - Funcion: compila el proyecto Fortran en `bin/fortran_app`.
  - Ejemplo:
    ```bash
    make fortran
    ./bin/fortran_app
    ```

- `make c`
  - Funcion: compila el proyecto C en `bin/c_app`.
  - Ejemplo:
    ```bash
    make c
    ./bin/c_app
    ```

- `make cpp`
  - Funcion: compila el proyecto C++ en `bin/cpp_app`.
  - Ejemplo:
    ```bash
    make cpp
    ./bin/cpp_app
    ```

- `make all`
  - Funcion: compila Fortran, C y C++ en un solo paso.
  - Ejemplo:
    ```bash
    make all
    ```

- `make run-fortran`
  - Funcion: compila (si hace falta) y ejecuta `bin/fortran_app`.
  - Ejemplo:
    ```bash
    make run-fortran
    ```

- `make run-c`
  - Funcion: compila (si hace falta) y ejecuta `bin/c_app`.
  - Ejemplo:
    ```bash
    make run-c
    ```

- `make run-cpp`
  - Funcion: compila (si hace falta) y ejecuta `bin/cpp_app`.
  - Ejemplo:
    ```bash
    make run-cpp
    ```

- `make build-src SRC=<ruta_fuente>`
  - Funcion: compila un archivo individual segun su extension y crea `bin/<nombre_archivo>`.
  - Extensiones soportadas: `.c`, `.cpp`, `.cc`, `.cxx`, `.f90`, `.f95`, `.f03`, `.f08`.
  - Ejemplos:
    ```bash
    make build-src SRC=src/c/main.c
    make build-src SRC=src/cpp/hello_world.cpp
    make build-src SRC=src/fortran/main.f90
    ```

- `make run-src SRC=<ruta_fuente>`
  - Funcion: compila por extension y ejecuta el binario generado en `bin/`.
  - Ejemplo:
    ```bash
    make run-src SRC=src/cpp/hello_world.cpp
    ```

- `make clean`
  - Funcion: limpia artefactos de compilacion (`bin/`, `obj/`, `dep/` y archivos heredados).
  - Ejemplo:
    ```bash
    make clean
    ```
