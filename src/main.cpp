#include <iostream>

#include "Args.h"

int main(int argc, char **argv) {
    yabs::Args args(argc, argv);

    while(auto arg = args.next())
        std::cout << *arg << "\n";
}
