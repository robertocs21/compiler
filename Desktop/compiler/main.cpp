#include <iostream>
#include <fstream>
#include "ast.h"
#include "interpreter.h"
#include "device.h"

extern FILE* yyin;
extern int yyparse();
extern ProgramNode* root;

void setupDevices(DeviceManager& dm) {
    // Crear algunos dispositivos de ejemplo
    dm.addDevice("air_conditioner");
    dm.addDevice("lights");
    dm.addDevice("heater");
    dm.addDevice("fan");
    dm.addDevice("humidifier");
    
    // Crear sensores con valores iniciales
    dm.addSensor("temperature", 26);
    dm.addSensor("humidity", 45);
    dm.addSensor("light_level", 300);
    dm.addSensor("motion", 0);
}

void printHelp() {
    std::cout << "=== Compilador IoT ===" << std::endl;
    std::cout << "Uso: ./iot_compiler [archivo.iot]" << std::endl;
    std::cout << "\nComandos interactivos:" << std::endl;
    std::cout << "  help     - Mostrar esta ayuda" << std::endl;
    std::cout << "  status   - Mostrar estado de dispositivos" << std::endl;
    std::cout << "  set <sensor> <valor> - Cambiar valor de sensor" << std::endl;
    std::cout << "  run      - Ejecutar reglas" << std::endl;
    std::cout << "  exit     - Salir" << std::endl;
}

void interactiveMode(DeviceManager& dm, Interpreter& interpreter) {
    std::string command;
    
    std::cout << "\nModo interactivo. Escribe 'help' para ayuda.\n" << std::endl;
    
    while (true) {
        std::cout << "iot> ";
        std::getline(std::cin, command);
        
        if (command == "exit" || command == "quit") {
            break;
        } else if (command == "help") {
            printHelp();
        } else if (command == "status") {
            dm.printStatus();
        } else if (command == "run") {
            if (root) {
                interpreter.execute(root);
                dm.printStatus();
            } else {
                std::cout << "No hay programa cargado." << std::endl;
            }
        } else if (command.substr(0, 3) == "set") {
            // Parsear: set sensor_name value
            size_t pos1 = command.find(' ');
            size_t pos2 = command.find(' ', pos1 + 1);
            
            if (pos1 != std::string::npos && pos2 != std::string::npos) {
                std::string sensor = command.substr(pos1 + 1, pos2 - pos1 - 1);
                int value = std::stoi(command.substr(pos2 + 1));
                
                Sensor* s = dm.getSensor(sensor);
                s->setValue(value);
                std::cout << "Sensor '" << sensor << "' = " << value << std::endl;
            } else {
                std::cout << "Uso: set <sensor> <valor>" << std::endl;
            }
        } else if (!command.empty()) {
            std::cout << "Comando desconocido. Escribe 'help' para ayuda." << std::endl;
        }
    }
}

int main(int argc, char** argv) {
    std::cout << "=== Compilador de Lenguaje IoT ===" << std::endl;
    
    // Configurar dispositivos
    DeviceManager deviceManager;
    setupDevices(deviceManager);
    
    // Cargar programa si se proporciona archivo
    if (argc > 1) {
        std::string filename = argv[1];
        yyin = fopen(filename.c_str(), "r");
        
        if (!yyin) {
            std::cerr << "Error: No se pudo abrir el archivo '" << filename << "'" << std::endl;
            return 1;
        }
        
        std::cout << "Compilando '" << filename << "'..." << std::endl;
        
        // Parsear el archivo
        int parseResult = yyparse();
        fclose(yyin);
        
        if (parseResult != 0) {
            std::cerr << "Error: Falló la compilación" << std::endl;
            return 1;
        }
        
        std::cout << "✓ Compilación exitosa" << std::endl;
        
        // Mostrar AST
        if (root) {
            std::cout << "\n=== Árbol Sintáctico Abstracto ===" << std::endl;
            root->print();
        }
        
        // Ejecutar
        Interpreter interpreter(deviceManager);
        std::cout << "\n=== Estado Inicial ===" << std::endl;
        deviceManager.printStatus();
        
        interpreter.execute(root);
        
        std::cout << "\n=== Estado Final ===" << std::endl;
        deviceManager.printStatus();
        
        // Modo interactivo opcional
        std::cout << "\n¿Entrar en modo interactivo? (s/n): ";
        char response;
        std::cin >> response;
        std::cin.ignore();
        
        if (response == 's' || response == 'S') {
            interactiveMode(deviceManager, interpreter);
        }
        
    } else {
        std::cout << "No se especificó archivo de entrada." << std::endl;
        std::cout << "Iniciando en modo interactivo..." << std::endl;
        
        Interpreter interpreter(deviceManager);
        interactiveMode(deviceManager, interpreter);
    }
    
    std::cout << "\nGracias por usar el compilador IoT!" << std::endl;
    
    // Limpiar
    if (root) {
        delete root;
    }
    
    return 0;
}