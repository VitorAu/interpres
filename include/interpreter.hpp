#ifndef INTERPRETER_HPP
#define INTERPRETER_HPP

#include "expr.hpp"

class Interpreter : public ExprVisitor<Object>
{
  private:
    Object Evaluate(Expr &expr);

    bool IsTruthy(const Object &obj);
    bool IsEqual(const Object &objA, const Object &objB);

    void CheckNumberOperand(const Token &tok, const Object &obj);
    void CheckNumberOperands(const Token &tok, const Object &left, const Object &right);
    std::string Stringify(const Object &obj);

  public:
    Interpreter();
    ~Interpreter();

    void Interpret(Expr &expr);

    Object VisitLiteralExpr(const Literal &expr) override;
    Object VisitGroupingExpr(const Grouping &expr) override;
    Object VisitUnaryExpr(const Unary &expr) override;
    Object VisitBinaryExpr(const Binary &expr) override;
};

#endif // INTERPRETER_HPP
