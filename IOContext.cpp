//
// Created by user on 24.8.2025..
//

#include "IOContext.h"

#include <fstream>
#include <iostream>

#include "Exceptions/Exception.h"

IOContext::IOContext()
    : IOContext(std::cin, std::cout) {}

IOContext::IOContext(std::istream& defaultIn, std::ostream& defaultOut)
    : currentInputStream(&defaultIn), currentOutputStream(&defaultOut) {}

void IOContext::setupRedirection(const ParsedCommand& command) {

    // Podešavanje ulazne redirekcije

    if (!command.inputRedirection.empty()) {
        auto fileStream = std::make_unique<std::ifstream>(command.inputRedirection);

        if (!fileStream->is_open()) { throw Exception("Could not open input file '" + command.inputRedirection + "'."); }

        inputFileStream = std::move(fileStream);
        currentInputStream = inputFileStream.get();

    }

    // Podešavanje izlazne redirekcije

    if (!command.outputRedirection.empty()) {
        auto mode = command.appendMode ? std::ios::app : std::ios::out;
        auto fileStream = std::make_unique<std::ofstream>(command.outputRedirection, mode);

        if (!fileStream->is_open()) { throw Exception("Could not open output file '" + command.outputRedirection + "'."); }

        outputFileStream = std::move(fileStream);
        currentOutputStream = outputFileStream.get();

    }
}

std::istream& IOContext::getInputStream() {
    return *currentInputStream;
}

std::ostream& IOContext::getOutputStream() {
    return *currentOutputStream;
}