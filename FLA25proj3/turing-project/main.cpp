#include "turing_machine.h"

#include <iostream>
#include <string>

using namespace std;

int main(int argc, char *argv[])
{
    bool verbose = false;

    string tmPath;
    string input;


    if (string(argv[1]) == "-v" || string(argv[1]) == "--verbose")
    {
        verbose = true;
        tmPath = argv[2];
        input = argv[3];
    }
    else
    {
        tmPath = argv[1];
        input = argv[2];
    }

    TuringMachine machine;

    if (!machine.LoadFromFile(tmPath)) return 1;
    

    char illegalChar = '\0';
    size_t illegalPos = 0;
    if (!machine.ValidateInput(input, illegalChar, illegalPos))
    {
        if (verbose)
        {
            cout << "Input: " << input << '\n';
            cout << "==================== ERR ====================\n";
            cout << "error: '" << illegalChar
                 << "' was not declared in the set of input symbols\n";
            cout << "Input: " << input << '\n';
            cout << string(string("Input: ").size() + illegalPos, ' ') << "^\n";
            cout << "==================== END ====================\n";
        }
        else
        {
            cout << "illegal_input\n";
        }
        return 0;
    }

    if (verbose)
    {
        cout << "Input: " << input << '\n';
        cout << "==================== RUN ====================\n";
    }

    string result = machine.Run(input, verbose);

    if (verbose) 
    {
        cout << "Result: " << result << '\n';
        cout << "==================== END ====================\n";
    }
    else
    {
        cout << result << '\n';
    }
    return 0;
}
