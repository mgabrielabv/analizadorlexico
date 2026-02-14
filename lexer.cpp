#include "lexer.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cctype>

unordered_map<string, TokenType> Lexer::reservedWords;

void Lexer::loadReservedWords(const string &filename)
{
    ifstream file(filename);
    if (!file)
    {
        cout << "No se pudo abrir el archivo de tokens: " << filename << endl;
        exit(1);
    }

    string line;
    while (getline(file, line))
    {

        if (line.empty() || line[0] == '#')
            continue;

        size_t colonPos = line.find(' ');
        if (colonPos != string::npos)
        {
            string word = line.substr(0, colonPos);
            string type = line.substr(colonPos + 1);

            if (type == "keyword")
                reservedWords[word] = TokenType::Keyword;
            else if (type == "operator")
                reservedWords[word] = TokenType::Operator;
            else if (type == "function")
                reservedWords[word] = TokenType::Function;
            else if (type == "delimiter")
                reservedWords[word] = TokenType::Delimiter;
            else
                reservedWords[word] = TokenType::Unknown;
        }
    }
}

Lexer::Lexer(const string &src) : input(src), pos(0), line(1), column(1) {}

char Lexer::peek() const
{
    return (pos < input.size()) ? input[pos] : '\0';
}

char Lexer::get()
{
    char c = peek();
    pos++;
    if (c == '\n')
    {
        line++;
        column = 1;
    }
    else
    {
        column++;
    }
    return c;
}

void Lexer::skipWhitespace()
{
    while (isspace(peek()))
        get();
}

bool Lexer::isDelimiter(char c) const
{
    string algo(1, c);
    return Lexer::reservedWords.find(algo) != Lexer::reservedWords.end() ? true : false;
}

Token Lexer::nextToken()
{
    skipWhitespace();

    int startLine = line;
    int startColumn = column;

    if (pos >= input.size())
    {
        return {TokenType::EndOfFile, "", startLine, startColumn};
    }

    char c = peek();

    // Comentarios de Pascal
    if (c == '{') {
        get(); // Consumir '{'
        while (peek() != '}' && peek() != '\0') {
            get();
        }
        if (peek() == '}') {
            get(); // Consumir '}'
        }
        return nextToken(); // Volver a empezar para el siguiente token
    }

    if (c == '(' && pos + 1 < input.size() && input[pos + 1] == '*') {
        get(); // Consumir '('
        get(); // Consumir '*'
        while (!(peek() == '*' && pos + 1 < input.size() && input[pos + 1] == ')') && peek() != '\0') {
            get();
        }
        if (peek() == '*') {
            get(); // Consumir '*'
            get(); // Consumir ')'
        }
        return nextToken(); // Volver a empezar
    }

    // Cadenas con comillas simples
    if (c == '\'') {
        string value;
        get(); // Consumir la comilla inicial
        while (peek() != '\'' && peek() != '\0') {
            value += get();
        }
        if (peek() == '\'') {
            get(); // Consumir la comilla final
        }
        return {TokenType::String, value, startLine, startColumn};
    }

    // Operador de asignación :=
    if (c == ':' && pos + 1 < input.size() && input[pos + 1] == '=') {
        get();
        get();
        return {TokenType::Operator, ":=", startLine, startColumn};
    }

    // Cadenas de texto
    if (c == '"')
    {
        string value;
        value += get(); // "
        while (peek() != '"' && peek() != '\0')
        {
            value += get();
        }
        if (peek() == '"')
            value += get(); 
        return {TokenType::String, value, startLine, startColumn};
    }

    // Operadores de varios caracteres (como .., ==, !=, <=, >=, etc.)
    string op_str;
    op_str += c;
    if (pos + 1 < input.size()) {
        op_str += input[pos+1];
    }
    if (pos + 2 < input.size()) {
        op_str += input[pos+2];
    }

    for (int len = 3; len >= 2; --len)
    {
        if (op_str.length() >= (size_t)len)
        {
            string op = op_str.substr(0, len);
            if (reservedWords.count(op))
            {
                for (int k = 0; k < len; ++k)
                    get();
                return {reservedWords[op], op, startLine, startColumn};
            }

        }
    }

    // Delimitadores
    if (isDelimiter(c))
    {
        string value(1, get());
        return {TokenType::Delimiter, value, startLine, startColumn};
    }

    // Operadores de un solo carácter
    if (ispunct(c) && !isalnum(c) && !isDelimiter(c))
    {
        string value(1, get());
        if (reservedWords.count(value))
        {
            return {reservedWords[value], value, startLine, startColumn};
        }
        return {TokenType::Operator, value, startLine, startColumn};
    }

    // Números
    if (isdigit(c))
    {
        string value;
        while (isdigit(peek()))
            value += get();
        return {TokenType::Number, value, startLine, startColumn};
    }

    // Identificadores, funciones, palabras clave
    if (isalpha(c) || c == '_')
    {
        string value;
        while (isalnum(peek()) || peek() == '_' || peek() == '!')
            value += get();

        if (reservedWords.count(value))
        {
            return {reservedWords[value], value, startLine, startColumn};
        }

        return {TokenType::Identifier, value, startLine, startColumn};
    }

    // Caracter desconocido
    string unknown(1, get());
    return {TokenType::Unknown, unknown, startLine, startColumn};
}
