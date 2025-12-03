#ifndef INTERPRETER_H
#define INTERPRETER_H

#include "ast.h"
#include "device.h"

class Interpreter {
private:
    DeviceManager& deviceManager;
    
    bool evaluateCondition(ASTNode* node);
    int evaluateExpression(ASTNode* node);
    void executeAction(ActionNode* action);
    
public:
    Interpreter(DeviceManager& dm) : deviceManager(dm) {}
    
    void execute(ProgramNode* program);
    void executeRule(RuleNode* rule);
};

#endif