//
// Created by darko on 12.7.2025..
//

#ifndef WCCOMMAND_H
#define WCCOMMAND_H

#include "../Command.h"
#include <map>
#include <memory>
#include "./WcOption/WcOption.h"

class WcCommand : public Command{
public:
    WcCommand();
    ~WcCommand() = default;
    void execute(std::istream& in, std::ostream& out) override;
    void init(const ParsedCommand& parsedCommand) override;
    std::map<std::string, std::unique_ptr<WcOption>> options;
};


#endif //WCCOMMAND_H
