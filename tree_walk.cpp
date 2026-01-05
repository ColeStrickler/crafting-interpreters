

#include "common.hpp"
#include "scanner.hpp"
#include "parser.hpp"


#include <fstream>
#include <string>
#include <iostream>

#include "types.hpp"
#include "interpreter.hpp"



int main(int argc, char** argv)
{
    assert(argc == 2);
    std::string test_file(argv[1]);
   // std::string out_file(argv[2]);


    std::string script = FileToString(test_file);

    auto scanner = new lox::Scanner();
    scanner->scanTokens(script);


    auto parser = new lox::Parser(scanner->GetTokens());

    auto prog = parser->Parse();
    printf("Parsed successfully\n");

    auto resolver = lox::LoxResolverPass::build(prog);

    lox::ASTInterpreter::Run(prog, resolver);
    
    //printf("Return value: %.6f\n", type->GetVal());
    
  }