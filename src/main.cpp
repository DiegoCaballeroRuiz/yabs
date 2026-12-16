#include <iostream>

#include "Args.h"

int main(int argc, char **argv) {
    yabs::Args args(argc, argv);

    while(!args.empty()) {
        std::string arg = args.next().value;
        std::cout << arg << "\n";
    }
}
