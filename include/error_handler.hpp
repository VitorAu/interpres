#ifndef ERROR_HANDLER_HPP
#define ERROR_HANDLER_HPP

#include "token.hpp"
#include <stdexcept>
#include <string>

class RuntimeError : public std::runtime_error
{
  public:
    RuntimeError(const Token &token, const std::string &message);
    ~RuntimeError();

    const Token m_token;
};

class ErrorHandler
{
  public:
    ErrorHandler();
    ~ErrorHandler();

    inline static bool m_hadError = false;
    inline static bool m_hadRunTimeError = false;

    static void Error(const int line, const std::string &message);
    static void Error(const Token &token, const std::string &message);
    static void Error(const RuntimeError &error);
    static void ReportError(const int line, const std::string &where, const std::string &message);
    static void ReportRuntimeError(const int line, const std::string &what);
};

#endif // ERROR_HANDLER_HPP
