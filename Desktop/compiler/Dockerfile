# Dockerfile para el compilador IoT
FROM ubuntu:22.04

# Información del contenedor
LABEL maintainer="Roberto Castro"
LABEL description="Compilador IoT para automatización de dispositivos inteligentes"
LABEL version="1.0"

# Evitar prompts interactivos durante la instalación
ENV DEBIAN_FRONTEND=noninteractive

# Actualizar sistema e instalar dependencias
RUN apt-get update && apt-get install -y \
    build-essential \
    flex \
    bison \
    g++ \
    make \
    vim \
    && rm -rf /var/lib/apt/lists/*

# Crear directorio de trabajo
WORKDIR /app

# Copiar archivos del proyecto (primero los que cambian menos para aprovechar cache)
COPY makefile ./
COPY *.y ./
COPY *.l ./
COPY *.h ./
COPY *.cpp ./
COPY test.iot ./

# Compilar el proyecto
RUN make clean && make

# Verificar que el compilador se compiló correctamente
RUN test -f iot_compiler && echo "Compilador IoT construido exitosamente"

# Establecer el punto de entrada
ENTRYPOINT ["/app/iot_compiler"]

# Por defecto, ejecutar el archivo test.iot
CMD ["test.iot"]