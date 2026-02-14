#ifndef LEXER_H
#define LEXER_H
#include <string>
#include <unordered_map>

using namespace std;

enum class TokenType
{
    Keyword,
    Operator,
    Function,
    Delimiter,
    Identifier,
    Number,
    String,
    Comment,
    Unknown,
    Type,
    EndOfFile
};

struct Token
{
    TokenType type;
    string value;
    int line;
    int column;
};

class Lexer
{
public:
    Lexer(const string &src);
    Token nextToken();
    static void loadReservedWords(const string &filename);

private:
    string input;
    size_t pos = 0;
    int line = 1, column = 1;

    char peek() const; 
    char get();
    void skipWhitespace();
    bool isDelimiter(char c) const;
    static TokenType stringToTokenType(const string &str);

    static unordered_map<string, TokenType> reservedWords;
};
#endif