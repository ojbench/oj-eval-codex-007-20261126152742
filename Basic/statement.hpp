#ifndef BASIC_STATEMENT_HPP
#define BASIC_STATEMENT_HPP
#include <memory>
#include <string>
#include "evalstate.hpp"
#include "exp.hpp"
#include "Utils/tokenScanner.hpp"

class Program;
class Statement {
public:
    virtual ~Statement() = default;
    virtual void execute(EvalState &state, Program &program) = 0;
    static std::unique_ptr<Statement> parse(const std::string &command,
                                          TokenScanner &scanner);
};
bool isVariableName(const std::string &name);
int parseLineNumber(const std::string &token);
#endif
