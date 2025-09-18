//
// Created by darko on 12.8.2025..
//

#ifndef TRCOMMAND_H
#define TRCOMMAND_H

#include "../Command.h"

class TrCommand : public Command{
public:
    void init(const ParsedCommand& parsedCommand) override;
    void execute(std::istream& in, std::ostream& out) override;
private:
    std::string what;
    std::string with;
};



#endif //TRCOMMAND_H
