# Práctica de Detección de Semáforos con OpenMP y OpenCV

## Estado de Instalación

✅ **Todas las dependencias están instaladas y el programa compila correctamente**

### Dependencias instaladas:
- ✅ g++ 9.4.0
- ✅ OpenCV 4.2.0
- ✅ OpenMP (incluido en g++)
- ✅ pkg-config

## Compilación

### Opción 1: Desde la terminal
```bash
g++ -O3 -fopenmp practica_semaforo.cpp -o practica_semaforo `pkg-config --cflags --libs opencv4`
```

### Opción 2: Desde VS Code
Presiona `Ctrl+Shift+B` y selecciona "Compilar practica_semaforo"

## Ejecución

```bash
./practica_semaforo
```

### Requisitos para ejecutar:
- Una cámara web conectada y funcionando
- Permisos para acceder a la cámara
- Imagen de un semáforo (puedes usar tu celular)

**Nota:** Si estás en WSL2, necesitarás configurar el acceso a la cámara de Windows o usar una imagen/video en lugar de cámara en vivo.

## Modificar para usar imagen en lugar de cámara

Si no tienes acceso a la cámara, modifica la línea 10 de `practica_semaforo.cpp`:

**Cambiar:**
```cpp
VideoCapture cap(0); // Cámara activa
```

**Por:**
```cpp
VideoCapture cap("semaforo.jpg"); // Imagen estática
```

Luego descarga una imagen de semáforo y nómbrala `semaforo.jpg` en el mismo directorio.

## Archivos del proyecto

- `practica_semaforo.cpp` - Código fuente principal
- `practica_semaforo` - Ejecutable compilado
- `RESPUESTAS_EJERCICIO.md` - Documento con respuestas a las preguntas
- `instalar_dependencias.sh` - Script de instalación (por si acaso)
- `.vscode/` - Configuración de VS Code

## Resolución de problemas

### Error: "No se pudo abrir la cámara"
- Verifica que la cámara esté conectada: `ls /dev/video*`
- Si estás en WSL2, usa una imagen en lugar de cámara en vivo

### Errores de include en VS Code (líneas rojas)
- Presiona `Ctrl+Shift+P`
- Escribe "C/C++: Select IntelliSense Configuration"
- Selecciona "Linux"
- Recarga VS Code si es necesario

### Recompilar desde cero
```bash
rm practica_semaforo
g++ -O3 -fopenmp practica_semaforo.cpp -o practica_semaforo `pkg-config --cflags --libs opencv4`
```

## Contacto

Para más información, revisa el documento `RESPUESTAS_EJERCICIO.md`
