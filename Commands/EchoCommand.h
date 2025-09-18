//
// Created by darko on 11.7.2025..
//

#ifndef ECHOCOMMAND_H
#define ECHOCOMMAND_H

#include "../Command.h"
#include <iosfwd>


class EchoCommand : public Command {
public:
    ~EchoCommand() override = default;

    void execute(std::istream& in, std::ostream& out) override;
    void init(const ParsedCommand& parsedCommand) override;

};



#endif //ECHOCOMMAND_H
