#include <iostream>

#include "Args.h"

using namespace yabs;

int main(int argc, char **argv) {
    Args args(argc, argv);

    Fallible<std::string> arg = args.next();
    while (arg.ok) {
        std::cout << arg.value << "\n";

        arg = args.next();
    }

    std::cout << failure_reason() << '\n';
}
