#include "interpreter.h"
#include <iostream>
#include <stdexcept>

bool Interpreter::evaluateCondition(ASTNode* node) {
    if (node->type == NodeType::BINARY_OP) {
        BinaryOpNode* binOp = dynamic_cast<BinaryOpNode*>(node);
        
        switch(binOp->op) {
            case Operator::LOG_AND:
                return evaluateCondition(binOp->left.get()) &&
                       evaluateCondition(binOp->right.get());

            case Operator::LOG_OR:
                return evaluateCondition(binOp->left.get()) ||
                       evaluateCondition(binOp->right.get());
                       
            case Operator::GREATER: {
                int left = evaluateExpression(binOp->left.get());
                int right = evaluateExpression(binOp->right.get());
                return left > right;
            }
            
            case Operator::LESS: {
                int left = evaluateExpression(binOp->left.get());
                int right = evaluateExpression(binOp->right.get());
                return left < right;
            }
            
            case Operator::EQUAL: {
                int left = evaluateExpression(binOp->left.get());
                int right = evaluateExpression(binOp->right.get());
                return left == right;
            }
        }
    }
    
    return false;
}

int Interpreter::evaluateExpression(ASTNode* node) {
    if (node->type == NodeType::NUMBER_NODE) {
        NumberNode* num = dynamic_cast<NumberNode*>(node);
        return num->value;
    }

    if (node->type == NodeType::IDENTIFIER_NODE) {
        IdentifierNode* id = dynamic_cast<IdentifierNode*>(node);
        Sensor* sensor = deviceManager.getSensor(id->name);
        return sensor->read();
    }

    throw std::runtime_error("No se puede evaluar expresión");
}

void Interpreter::executeAction(ActionNode* action) {
    Device* device = deviceManager.getDevice(action->device_name);
    
    std::cout << "Ejecutando: " << action->action_type 
              << "(" << action->device_name << ")";
    
    if (action->duration > 0) {
        std::cout << " por " << action->duration << " segundos";
    }
    std::cout << std::endl;
    
    if (action->action_type == "turn_on") {
        device->turnOn();
    } else if (action->action_type == "turn_off") {
        device->turnOff();
    } else if (action->action_type == "toggle") {
        device->toggle();
    }
}

void Interpreter::executeRule(RuleNode* rule) {
    if (evaluateCondition(rule->condition.get())) {
        ActionNode* action = dynamic_cast<ActionNode*>(rule->action.get());
        if (action) {
            executeAction(action);
        }
    }
}

void Interpreter::execute(ProgramNode* program) {
    std::cout << "\n=== Ejecutando Programa ===" << std::endl;
    for (const auto& rule : program->rules) {
        executeRule(rule.get());
    }
}