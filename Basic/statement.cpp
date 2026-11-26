#include "statement.hpp"
#include "program.hpp"
#include "parser.hpp"
#include <algorithm>
#include <charconv>
#include <cctype>
#include <iostream>
#include <set>

bool isVariableName(const std::string &name) {
    static const std::set<std::string> keywords = {
        "REM", "LET", "PRINT", "INPUT", "END", "GOTO", "IF", "THEN",
        "RUN", "LIST", "CLEAR", "QUIT", "HELP"};
    return !name.empty() && !keywords.count(name) &&
        std::all_of(name.begin(), name.end(), [](unsigned char c) { return std::isalnum(c); });
}
int parseLineNumber(const std::string &token) {
    int value = 0;
    auto result = std::from_chars(token.data(), token.data() + token.size(), value);
    if (token.empty() || result.ec != std::errc() ||
        result.ptr != token.data() + token.size() || value < 0) error("SYNTAX ERROR");
    return value;
}

namespace {
class BasicStatement : public Statement {
public:
    std::string command, variable, comparison;
    std::unique_ptr<Expression> left, right;
    int target = 0;
    void execute(EvalState &state, Program &program) override {
        if (command == "LET") state.setValue(variable, left->eval(state));
        else if (command == "PRINT") std::cout << left->eval(state) << '\n';
        else if (command == "END") program.stop();
        else if (command == "GOTO") program.jump(target);
        else if (command == "IF") {
            int a = left->eval(state), b = right->eval(state);
            if ((comparison == "=" && a == b) || (comparison == "<" && a < b) ||
                (comparison == ">" && a > b)) program.jump(target);
        } else if (command == "INPUT") {
            std::string input;
            while (true) {
                std::cout << " ? " << std::flush;
                if (!std::getline(std::cin, input)) { program.stop(); return; }
                int value = 0;
                auto result = std::from_chars(input.data(), input.data() + input.size(), value);
                if (!input.empty() && result.ec == std::errc() &&
                    result.ptr == input.data() + input.size()) {
                    state.setValue(variable, value);
                    return;
                }
                std::cout << "INVALID NUMBER\n";
            }
        }
    }
};
}

std::unique_ptr<Statement> Statement::parse(const std::string &command, TokenScanner &scanner) {
    auto result = std::make_unique<BasicStatement>();
    result->command = command;
    if (command == "REM") return result;
    if (command == "LET" || command == "INPUT") {
        result->variable = scanner.nextToken();
        if (!isVariableName(result->variable)) error("SYNTAX ERROR");
        if (command == "LET") {
            if (scanner.nextToken() != "=") error("SYNTAX ERROR");
            result->left.reset(parseExp(scanner));
        }
    } else if (command == "PRINT") result->left.reset(parseExp(scanner));
    else if (command == "GOTO") result->target = parseLineNumber(scanner.nextToken());
    else if (command == "IF") {
        result->left.reset(readE(scanner));
        result->comparison = scanner.nextToken();
        if (result->comparison != "=" && result->comparison != "<" && result->comparison != ">")
            error("SYNTAX ERROR");
        result->right.reset(readE(scanner));
        if (scanner.nextToken() != "THEN") error("SYNTAX ERROR");
        result->target = parseLineNumber(scanner.nextToken());
    } else if (command != "END") error("SYNTAX ERROR");
    if (scanner.hasMoreTokens()) error("SYNTAX ERROR");
    return result;
}
