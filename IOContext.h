//
// Created by user on 24.8.2025..
//

#ifndef IOCONTEXT_H
#define IOCONTEXT_H

#include <iosfwd>
#include <memory>
#include "Parser.h"


class IOContext {
public:
    IOContext();
    IOContext(std::istream& defaultIn, std::ostream& defaultOut);

    void setupRedirection(const ParsedCommand& command);

    std::istream& getInputStream();
    std::ostream& getOutputStream();

private:
    std::unique_ptr<std::ifstream> inputFileStream;
    std::unique_ptr<std::ofstream> outputFileStream;

    std::istream* currentInputStream;
    std::ostream* currentOutputStream;
};



#endif //IOCONTEXT_H
