#include "error_handler.hpp"

#include "token_type.hpp"
#include <iostream>

RuntimeError::RuntimeError(const Token &token, const std::string &message) : m_token(token), std::runtime_error(message)
{
}
RuntimeError::~RuntimeError() = default;

ErrorHandler::ErrorHandler() = default;
ErrorHandler::~ErrorHandler() = default;

void ErrorHandler::Error(const int line, const std::string &message)
{
    ErrorHandler::ReportError(line, "", message);
}

void ErrorHandler::Error(const Token &token, const std::string &message)
{
    if (token.GetTokenType() == TokenType::INTERPRES_EOF)
        ErrorHandler::ReportError(token.GetLine(), " at end", message);
    else ErrorHandler::ReportError(token.GetLine(), " at '" + token.GetLexeme() + "'", message);
}

void ErrorHandler::Error(const RuntimeError &error)
{
    ErrorHandler::ReportRuntimeError(error.m_token.GetLine(), error.what());
}

void ErrorHandler::ReportError(const int line, const std::string &where, const std::string &message)
{
    std::cerr << "[" << line << "] Error " << where << ": " << message << std::endl;
    ErrorHandler::m_hadError = true;
}

void ErrorHandler::ReportRuntimeError(const int line, const std::string &what)
{
    std::cerr << what << "\n[line " << line << "]\n";
    ErrorHandler::m_hadRunTimeError = true;
}
