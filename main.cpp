#include "Reader.h"

int main()
{
    Reader reader;

    while (reader.isOkay()) {
        reader.read();
    }

    return 0;
}