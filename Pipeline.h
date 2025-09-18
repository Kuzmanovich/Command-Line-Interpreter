//
// Created by user on 22.8.2025..
//

#ifndef PIPELINE_H
#define PIPELINE_H

#include <vector>
#include <string>
#include "Interpreter.h"

class Pipeline {
public:
    Pipeline(Interpreter& interpreter, const std::vector<std::string>& commands) : interpreter(interpreter), commands(commands) {}

    void execute();

private:
    Interpreter& interpreter;
    const std::vector<std::string>& commands;
};




#endif //PIPELINE_H
