#include "ast.h"
#include <iostream>
#include <iomanip>

static void printIndent(int indent) {
    for (int i = 0; i < indent; i++) {
        std::cout << "  ";
    }
}

void NumberNode::print(int indent) const {
    printIndent(indent);
    std::cout << "Number: " << value << std::endl;
}

void IdentifierNode::print(int indent) const {
    printIndent(indent);
    std::cout << "Identifier: " << name << std::endl;
}

void BinaryOpNode::print(int indent) const {
    printIndent(indent);
    std::cout << "BinaryOp: ";
    
    switch(op) {
        case Operator::GREATER: std::cout << ">"; break;
        case Operator::LESS: std::cout << "<"; break;
        case Operator::EQUAL: std::cout << "=="; break;
        case Operator::LOG_AND: std::cout << "AND"; break;
        case Operator::LOG_OR: std::cout << "OR"; break;
    }
    std::cout << std::endl;
    
    left->print(indent + 1);
    right->print(indent + 1);
}

void ActionNode::print(int indent) const {
    printIndent(indent);
    std::cout << "Action: " << action_type << "(" << device_name << ")";
    if (duration > 0) {
        std::cout << " FOR " << duration << "s";
    }
    std::cout << std::endl;
}

void RuleNode::print(int indent) const {
    printIndent(indent);
    std::cout << "Rule:" << std::endl;
    printIndent(indent + 1);
    std::cout << "Condition:" << std::endl;
    condition->print(indent + 2);
    printIndent(indent + 1);
    std::cout << "Action:" << std::endl;
    action->print(indent + 2);
}

void ProgramNode::print(int indent) const {
    printIndent(indent);
    std::cout << "Program (" << rules.size() << " rules):" << std::endl;
    for (const auto& rule : rules) {
        rule->print(indent + 1);
    }
}