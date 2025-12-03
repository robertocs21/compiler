#!/bin/bash
# Script de ayuda para ejecutar el compilador IoT en Docker

set -e

# Colores para output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Función para mostrar ayuda
show_help() {
    echo "Uso: ./docker-run.sh [OPCIÓN] [ARCHIVO]"
    echo ""
    echo "Opciones:"
    echo "  build          Construir la imagen Docker"
    echo "  run [archivo]  Ejecutar el compilador con un archivo .iot"
    echo "  test           Ejecutar el compilador con test.iot"
    echo "  interactive    Entrar en modo interactivo (bash)"
    echo "  clean          Eliminar la imagen Docker"
    echo "  help           Mostrar esta ayuda"
    echo ""
    echo "Ejemplos:"
    echo "  ./docker-run.sh build"
    echo "  ./docker-run.sh test"
    echo "  ./docker-run.sh run custom.iot"
    echo "  ./docker-run.sh interactive"
}

# Función para construir la imagen
build_image() {
    echo -e "${YELLOW}Construyendo imagen Docker...${NC}"
    docker build -t iot-compiler:latest .
    echo -e "${GREEN}✓ Imagen construida exitosamente${NC}"
}

# Función para ejecutar con test.iot
run_test() {
    echo -e "${YELLOW}Ejecutando compilador con test.iot...${NC}"
    docker run --rm iot-compiler:latest
}

# Función para ejecutar con archivo personalizado
run_file() {
    local file=$1
    if [ ! -f "$file" ]; then
        echo -e "${RED}Error: El archivo '$file' no existe${NC}"
        exit 1
    fi

    echo -e "${YELLOW}Ejecutando compilador con $file...${NC}"
    docker run --rm -v "$(pwd)/$file:/app/$file" iot-compiler:latest "$file"
}

# Función para modo interactivo
run_interactive() {
    echo -e "${YELLOW}Iniciando modo interactivo...${NC}"
    docker run --rm -it --entrypoint /bin/bash iot-compiler:latest
}

# Función para limpiar
clean() {
    echo -e "${YELLOW}Eliminando imagen Docker...${NC}"
    docker rmi iot-compiler:latest
    echo -e "${GREEN}✓ Imagen eliminada${NC}"
}

# Verificar si Docker está instalado
if ! command -v docker &> /dev/null; then
    echo -e "${RED}Error: Docker no está instalado${NC}"
    exit 1
fi

# Verificar argumentos
if [ $# -eq 0 ]; then
    show_help
    exit 0
fi

# Procesar comando
case "$1" in
    build)
        build_image
        ;;
    test)
        run_test
        ;;
    run)
        if [ -z "$2" ]; then
            echo -e "${RED}Error: Especifica un archivo .iot${NC}"
            exit 1
        fi
        run_file "$2"
        ;;
    interactive)
        run_interactive
        ;;
    clean)
        clean
        ;;
    help|--help|-h)
        show_help
        ;;
    *)
        echo -e "${RED}Error: Opción desconocida '$1'${NC}"
        echo ""
        show_help
        exit 1
        ;;
esac
