//
// Created by darko on 17.7.2025..
//

#include "TimeCommand.h"

#include <ctime>
#include <ostream>

void TimeCommand::init(const ParsedCommand& parsedCommand)
{

}

void TimeCommand::execute(std::istream& in, std::ostream& out)
{
    std::time_t now = std::time(nullptr);

    std::tm* local_time = std::localtime(&now);

    char buffer[9];
    std::strftime(buffer, sizeof(buffer), "%H:%M:%S", local_time);

    out << std::string(buffer);
}
