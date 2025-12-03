# Compilador IoT - Guía de Uso con Docker

Este documento explica cómo usar el compilador IoT en un contenedor Docker.

## Construcción de la Imagen

Para construir la imagen Docker del compilador IoT:

```bash
docker build -t iot-compiler:latest .
```

Este comando:
- Usa Ubuntu 22.04 como base
- Instala todas las dependencias necesarias (flex, bison, g++, make)
- Compila el proyecto automáticamente
- Crea una imagen optimizada de aproximadamente 570MB

## Ejecución Básica

### Ejecutar con el archivo de prueba incluido

El contenedor ejecuta por defecto el archivo `test.iot`:

```bash
docker run --rm iot-compiler:latest
```

### Ejecutar con un archivo personalizado

Para ejecutar con tu propio archivo `.iot`:

```bash
docker run --rm -v $(pwd)/mi_archivo.iot:/app/mi_archivo.iot iot-compiler:latest mi_archivo.iot
```

**Ejemplo:**
```bash
# Crear un archivo personalizado
echo "WHEN temperature > 30 THEN turn_on(fan)" > custom.iot

# Ejecutarlo en el contenedor
docker run --rm -v $(pwd)/custom.iot:/app/custom.iot iot-compiler:latest custom.iot
```

### Modo interactivo (Bash)

Para explorar el contenedor o ejecutar comandos manualmente:

```bash
docker run --rm -it --entrypoint /bin/bash iot-compiler:latest
```

Una vez dentro del contenedor:
```bash
# Ejecutar el compilador
./iot_compiler test.iot

# Ver los archivos disponibles
ls -la

# Editar archivos con vim
vim test.iot
```

## Uso con Múltiples Archivos

Si necesitas trabajar con múltiples archivos, monta un directorio completo:

```bash
docker run --rm -v $(pwd)/mis_scripts:/app/scripts iot-compiler:latest scripts/mi_script.iot
```

## Comandos Útiles

### Ver imágenes Docker disponibles
```bash
docker images | grep iot-compiler
```

### Ver información de la imagen
```bash
docker inspect iot-compiler:latest
```

### Eliminar la imagen
```bash
docker rmi iot-compiler:latest
```

### Reconstruir la imagen sin caché
```bash
docker build --no-cache -t iot-compiler:latest .
```

## Publicar en Docker Hub

### 1. Iniciar sesión en Docker Hub
```bash
docker login
```

### 2. Etiquetar la imagen con tu usuario
```bash
docker tag iot-compiler:latest tu_usuario/iot-compiler:latest
docker tag iot-compiler:latest tu_usuario/iot-compiler:1.0
```

### 3. Subir la imagen
```bash
docker push tu_usuario/iot-compiler:latest
docker push tu_usuario/iot-compiler:1.0
```

### 4. Descargar desde Docker Hub
Otros usuarios pueden descargar y usar tu imagen:
```bash
docker pull tu_usuario/iot-compiler:latest
docker run --rm tu_usuario/iot-compiler:latest
```

## Ejemplo Completo de Uso

```bash
# 1. Construir la imagen
docker build -t iot-compiler:latest .

# 2. Crear un archivo IoT personalizado
cat > home_automation.iot << 'EOF'
// Control de temperatura
WHEN temperature > 25 THEN turn_on(air_conditioner)
WHEN temperature < 18 THEN turn_on(heater)

// Control de iluminación
WHEN light_level < 200 THEN turn_on(lights)
EOF

# 3. Ejecutar el compilador
docker run --rm -v $(pwd)/home_automation.iot:/app/home_automation.iot \
  iot-compiler:latest home_automation.iot

# 4. Modo interactivo para desarrollo
docker run --rm -it -v $(pwd):/workspace \
  --entrypoint /bin/bash iot-compiler:latest
```

## Solución de Problemas

### Error: "No such file or directory"
Asegúrate de que la ruta del archivo montado sea correcta y use rutas absolutas:
```bash
docker run --rm -v /ruta/absoluta/archivo.iot:/app/archivo.iot iot-compiler:latest archivo.iot
```

### Error: "Permission denied"
En sistemas Unix/Linux, verifica los permisos del archivo:
```bash
chmod 644 mi_archivo.iot
```

### La imagen es muy grande
La imagen base incluye herramientas de desarrollo. Para producción, considera:
- Usar multi-stage builds
- Usar imágenes alpine más pequeñas
- Eliminar dependencias de desarrollo después de compilar

## Notas Técnicas

- **Imagen base:** Ubuntu 22.04
- **Compilador:** g++ con C++17
- **Tamaño:** ~570MB (comprimido ~145MB)
- **Arquitectura:** Compatible con arm64 (Apple Silicon) y amd64 (Intel/AMD)
- **Punto de entrada:** `/app/iot_compiler`

## Siguiente Paso: CI/CD

Para integrar este contenedor en un pipeline de CI/CD, consulta la documentación de:
- GitHub Actions
- GitLab CI
- Jenkins
- CircleCI
