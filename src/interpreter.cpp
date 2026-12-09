#include "interpreter.hpp"

#include "error_handler.hpp"
#include "token_type.hpp"
#include <cstddef>
#include <iostream>
#include <string>
#include <variant>

Interpreter::Interpreter() = default;
Interpreter::~Interpreter() = default;

Object Interpreter::Evaluate(Expr &expr)
{
    Object aux = expr.Accept(*this);
    return aux;
}

bool Interpreter::IsTruthy(const Object &obj)
{
    if (std::holds_alternative<std::nullptr_t>(obj)) return false;
    if (auto aux = std::get_if<bool>(&obj)) return *aux;
    return true;
}

bool Interpreter::IsEqual(const Object &objA, const Object &objB)
{
    if (objA.index() == objB.index()) return objA == objB;
    return false;
}

void Interpreter::CheckNumberOperand(const Token &tok, const Object &obj)
{
    if (std::holds_alternative<long double>(obj)) return;
    throw RuntimeError(tok, "Operand must be a number.");
}

void Interpreter::CheckNumberOperands(const Token &tok, const Object &left, const Object &right)
{
    if (std::holds_alternative<long double>(left) && std::holds_alternative<long double>(right)) return;
    throw RuntimeError(tok, "Operands must be numbers.");
}

std::string Interpreter::Stringify(const Object &obj)
{
    std::string str;
    if (auto aux = std::get_if<std::string>(&obj)) str = *aux;
    else if (auto aux = std::get_if<long double>(&obj))
    {
        str = std::to_string(*aux);
        if (str.ends_with(".0")) str = str.substr(0, str.length() - 2);
    }
    else if (auto aux = std::get_if<bool>(&obj)) *aux ? str = "true" : str = "false";
    else str = "nil";

    return str;
}

void Interpreter::Interpret(Expr &expr)
{
    try
    {
        Object value = this->Evaluate(expr);
        std::cout << this->Stringify(value) << std::endl;
    }
    catch (RuntimeError error)
    {
        ErrorHandler::Error(error);
    }
}

Object Interpreter::VisitLiteralExpr(const Literal &expr)
{
    Object aux = expr.m_value;
    return aux;
}

Object Interpreter::VisitGroupingExpr(const Grouping &expr)
{
    Object aux = this->Evaluate(*expr.m_expression);
    return aux;
}

Object Interpreter::VisitUnaryExpr(const Unary &expr)
{
    Object right = this->Evaluate(*expr.m_right);

    // clang-format off
    switch (expr.m_op.GetTokenType())
    {
      case TokenType::MINUS: 
      this->CheckNumberOperand(expr.m_op, right);
      return -std::get<long double>(right);
      case TokenType::BANG: return !this->IsTruthy(right);
    }
    // clang-format on

    return nullptr;
}

Object Interpreter::VisitBinaryExpr(const Binary &expr)
{
    Object left = Evaluate(*expr.m_left);
    Object right = Evaluate(*expr.m_right);

    // clang-format off
    switch (expr.m_op.GetTokenType())
    {
      case TokenType::GREATER: 
      this->CheckNumberOperands(expr.m_op, left, right);
      return std::get<long double>(left) > std::get<long double>(right);
      case TokenType::GREATER_EQUAL: 
      this->CheckNumberOperands(expr.m_op, left, right);
      return std::get<long double>(left) >= std::get<long double>(right);
      case TokenType::LESS: 
      this->CheckNumberOperands(expr.m_op, left, right);
      return std::get<long double>(left) < std::get<long double>(right);
      case TokenType::LESS_EQUAL: 
      this->CheckNumberOperands(expr.m_op, left, right);
      return std::get<long double>(left) <= std::get<long double>(right);
      case TokenType::BANG_EQUAL: return !IsEqual(left, right);
      case TokenType::EQUAL_EQUAL: return IsEqual(left, right);
      case TokenType::MINUS:
      this->CheckNumberOperands(expr.m_op, left, right);
      return std::get<long double>(left) - std::get<long double>(right);
      case TokenType::PLUS:
      if(std::holds_alternative<long double>(left) && std::holds_alternative<long double>(right)) 
      {
        return std::get<long double>(left) + std::get<long double>(right);
      }
      if(std::holds_alternative<std::string>(left) && std::holds_alternative<std::string>(right)) 
      {
        return std::get<std::string>(left) + std::get<std::string>(right);
      }
      if(std::holds_alternative<std::string>(left) && std::holds_alternative<long double>(right)) 
      {
        return std::get<std::string>(left) + std::to_string(std::get<long double>(right));
      }
      if(std::holds_alternative<long double>(left) && std::holds_alternative<std::string>(right)) 
      {
        return std::to_string(std::get<long double>(left)) + std::get<std::string>(right);
      }
      throw RuntimeError(expr.m_op, "Operands must be two numbers, or two strings.");
      case TokenType::SLASH: 
      this->CheckNumberOperands(expr.m_op, left, right);
      return std::get<long double>(left) / std::get<long double>(right);
      case TokenType::STAR:
      this->CheckNumberOperands(expr.m_op, left, right);
      return std::get<long double>(left) * std::get<long double>(right);
    }
    // clang-format on

    return nullptr;
}
