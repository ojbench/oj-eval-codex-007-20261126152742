#include <cctype>
#include <iostream>
#include <string>
#include "program.hpp"
#include "Utils/error.hpp"

int main() {
    EvalState state;
    Program program;
    std::string line;
    while (std::getline(std::cin, line)) {
        try {
            TokenScanner scanner(line);
            scanner.ignoreWhitespace();
            std::string command = scanner.nextToken();
            if (command.empty()) continue;
            if (std::isdigit(static_cast<unsigned char>(command[0]))) {
                int number = parseLineNumber(command);
                if (!scanner.hasMoreTokens()) { program.removeSourceLine(number); continue; }
                command = scanner.nextToken();
                auto statement = Statement::parse(command, scanner);
                program.addSourceLine(number, line);
                program.setParsedStatement(number, statement.release());
            } else if (command == "LET" || command == "PRINT" || command == "INPUT") {
                Statement::parse(command, scanner)->execute(state, program);
            } else {
                if (scanner.hasMoreTokens()) error("SYNTAX ERROR");
                if (command == "QUIT") break;
                if (command == "RUN") program.run(state);
                else if (command == "CLEAR") { program.clear(); state.Clear(); }
                else if (command == "LIST") {
                    for (int n = program.getFirstLineNumber(); n != -1; n = program.getNextLineNumber(n))
                        std::cout << program.getSourceLine(n) << '\n';
                } else if (command == "HELP") std::cout << "Commands: RUN LIST CLEAR QUIT; statements: LET PRINT INPUT REM END GOTO IF\n";
                else error("SYNTAX ERROR");
            }
        } catch (const ErrorException &ex) {
            std::cout << ex.getMessage() << '\n';
        }
    }
}
