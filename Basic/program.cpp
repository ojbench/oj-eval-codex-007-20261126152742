#include "program.hpp"
#include "Utils/error.hpp"

void Program::clear() { lines.clear(); nextLine = -1; }
void Program::addSourceLine(int number, const std::string &source) {
    lines[number] = Line{source, nullptr};
}
void Program::removeSourceLine(int number) { lines.erase(number); }
std::string Program::getSourceLine(int number) {
    auto it = lines.find(number);
    return it == lines.end() ? "" : it->second.source;
}
void Program::setParsedStatement(int number, Statement *statement) {
    std::unique_ptr<Statement> owned(statement);
    auto it = lines.find(number);
    if (it == lines.end()) error("LINE NUMBER ERROR");
    it->second.statement = std::move(owned);
}
Statement *Program::getParsedStatement(int number) {
    auto it = lines.find(number);
    return it == lines.end() ? nullptr : it->second.statement.get();
}
int Program::getFirstLineNumber() {
    return lines.empty() ? -1 : lines.begin()->first;
}
int Program::getNextLineNumber(int number) {
    auto it = lines.upper_bound(number);
    return it == lines.end() ? -1 : it->first;
}
void Program::jump(int number) {
    if (!lines.count(number)) error("LINE NUMBER ERROR");
    nextLine = number;
}
void Program::run(EvalState &state) {
    nextLine = getFirstLineNumber();
    while (nextLine != -1) {
        int current = nextLine;
        nextLine = getNextLineNumber(current);
        getParsedStatement(current)->execute(state, *this);
    }
}
