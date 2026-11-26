#include "parser.hpp"
#include "statement.hpp"
#include <memory>
#include <charconv>

Expression *parseExp(TokenScanner &scanner) {
    std::unique_ptr<Expression> expression(readE(scanner));
    if (scanner.hasMoreTokens()) error("SYNTAX ERROR");
    return expression.release();
}

Expression *readE(TokenScanner &scanner, int prec) {
    std::unique_ptr<Expression> expression;
    std::string first = scanner.nextToken();
    // A leading sign belongs to this additive expression.
    if ((first == "-" || first == "+") && prec == 0) {
        expression.reset(new ConstantExp(0));
        scanner.saveToken(first);
    } else {
        scanner.saveToken(first);
        expression.reset(readT(scanner));
    }
    while (true) {
        std::string op = scanner.nextToken();
        int priority = precedence(op);
        if (priority <= prec) { scanner.saveToken(op); break; }
        std::unique_ptr<Expression> right(readE(scanner, priority));
        expression.reset(new CompoundExp(op, expression.release(), right.release()));
    }
    return expression.release();
}

Expression *readT(TokenScanner &scanner) {
    std::string token = scanner.nextToken();
    if (token == "(") {
        std::unique_ptr<Expression> expression(readE(scanner));
        if (scanner.nextToken() != ")") error("SYNTAX ERROR");
        return expression.release();
    }
    if (!token.empty() && std::isdigit(static_cast<unsigned char>(token[0]))) {
        int value = 0;
        auto result = std::from_chars(token.data(), token.data() + token.size(), value);
        if (result.ec != std::errc() || result.ptr != token.data() + token.size()) error("SYNTAX ERROR");
        return new ConstantExp(value);
    }
    if (isVariableName(token)) return new IdentifierExp(token);
    error("SYNTAX ERROR");
    return nullptr;
}

int precedence(std::string token) {
    if (token == "+" || token == "-") return 1;
    if (token == "*" || token == "/" || token == "%") return 2;
    return 0;
}
