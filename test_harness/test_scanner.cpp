#include "common.hpp"
#include "scanner.hpp"



#include <fstream>
#include <string>
#include <iostream>





/*
    Scanner Test Harness
*/

int main(int argc, char* argv[])
{
    assert(argc == 3);
    std::string test_file(argv[1]);
    std::string out_file(argv[2]);


    std::string script = FileToString(test_file);

    auto scanner = new lox::Scanner();
    scanner->scanTokens(script);
    auto out_string = scanner->dumpTokenString();


    std::ofstream out(out_file);
    if (!out) {
        std::cerr << "Failed to open file for writing\n";
        return 1;
    }

    out << out_string;  // write the whole string to the file
    // or: out.write(text.c_str(), text.size());

    out.close(); // optional, happens automatically when ofstream goes out of scope

    return 0;

}