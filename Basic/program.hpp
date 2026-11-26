#ifndef BASIC_PROGRAM_HPP
#define BASIC_PROGRAM_HPP
#include <map>
#include <memory>
#include <string>
#include "statement.hpp"

class Program {
public:
    void clear();
    void addSourceLine(int number, const std::string &source);
    void removeSourceLine(int number);
    std::string getSourceLine(int number);
    void setParsedStatement(int number, Statement *statement);
    Statement *getParsedStatement(int number);
    int getFirstLineNumber();
    int getNextLineNumber(int number);
    void run(EvalState &state);
    void jump(int number);
    void stop() { nextLine = -1; }
private:
    struct Line {
        std::string source;
        std::unique_ptr<Statement> statement;
    };
    std::map<int, Line> lines;
    int nextLine = -1;
};
#endif
