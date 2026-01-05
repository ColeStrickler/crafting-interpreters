

#include "common.hpp"
#include "scanner.hpp"
#include "parser.hpp"


#include <fstream>
#include <string>
#include <iostream>

#include "types.hpp"
#include "interpreter.hpp"
#include "chunk.hpp"
#include "vm.hpp"


int main(int argc, char** argv)
{
    assert(argc == 2);
    std::string test_file(argv[1]);



    auto vm = new LoxVM();



    vm->RunFile(test_file);



  }