#ifndef AST_H
#define AST_H

#include <string>
#include <vector>
#include <memory>
#include <map>

// Tipos de nodos
enum class NodeType {
    PROGRAM,
    RULE,
    CONDITION,
    ACTION,
    BINARY_OP,
    IDENTIFIER_NODE,
    NUMBER_NODE,
    TIME_DURATION
};

// Operadores
enum class Operator {
    GREATER,
    LESS,
    EQUAL,
    LOG_AND,
    LOG_OR
};

// Clase base para nodos del AST
class ASTNode {
public:
    NodeType type;
    virtual ~ASTNode() = default;
    virtual void print(int indent = 0) const = 0;
};

// Nodo para números
class NumberNode : public ASTNode {
public:
    int value;
    
    NumberNode(int val) : value(val) {
        type = NodeType::NUMBER_NODE;
    }
    
    void print(int indent = 0) const override;
};

// Nodo para identificadores
class IdentifierNode : public ASTNode {
public:
    std::string name;
    
    IdentifierNode(const std::string& n) : name(n) {
        type = NodeType::IDENTIFIER_NODE;
    }
    
    void print(int indent = 0) const override;
};

// Nodo para operaciones binarias
class BinaryOpNode : public ASTNode {
public:
    Operator op;
    std::unique_ptr<ASTNode> left;
    std::unique_ptr<ASTNode> right;
    
    BinaryOpNode(Operator o, ASTNode* l, ASTNode* r) 
        : op(o), left(l), right(r) {
        type = NodeType::BINARY_OP;
    }
    
    void print(int indent = 0) const override;
};

// Nodo para acciones
class ActionNode : public ASTNode {
public:
    std::string action_type;  // "turn_on", "turn_off", etc.
    std::string device_name;
    int duration;  // en segundos, 0 si no aplica
    
    ActionNode(const std::string& action, const std::string& device, int dur = 0)
        : action_type(action), device_name(device), duration(dur) {
        type = NodeType::ACTION;
    }
    
    void print(int indent = 0) const override;
};

// Nodo para reglas
class RuleNode : public ASTNode {
public:
    std::unique_ptr<ASTNode> condition;
    std::unique_ptr<ASTNode> action;
    
    RuleNode(ASTNode* cond, ASTNode* act) 
        : condition(cond), action(act) {
        type = NodeType::RULE;
    }
    
    void print(int indent = 0) const override;
};

// Nodo para el programa completo
class ProgramNode : public ASTNode {
public:
    std::vector<std::unique_ptr<RuleNode>> rules;
    
    ProgramNode() {
        type = NodeType::PROGRAM;
    }
    
    void addRule(RuleNode* rule) {
        rules.push_back(std::unique_ptr<RuleNode>(rule));
    }
    
    void print(int indent = 0) const override;
};

#endif