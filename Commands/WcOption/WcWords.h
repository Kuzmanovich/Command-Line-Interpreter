//
// Created by darko on 17.7.2025..
//

#ifndef WCWORDS_H
#define WCWORDS_H

#include "WcOption.h"
#include "../WcCommand.h"

class WcWords : public WcOption {
public:
    int count(std::istream&) override;
};



#endif //WCWORDS_H
