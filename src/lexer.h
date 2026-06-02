#include <cstdio>
#include <cctype>
#include <cstring>
#include <iostream>
#include <vector>

/*
TODO:
Add comments to lexer

*/

enum TokenType
{

    // special
    TOKEN_EOF,
    TOKEN_ERROR,

    // identifiers + keywords
    TOKEN_IDENTIFIER,
    TOKEN_KEYWORD,

    // literals
    TOKEN_NUMBER,
    TOKEN_STRING,
    TOKEN_CHAR,

    // operators
    TOKEN_OP,        // +

    TOKEN_EQUAL,       // =
    TOKEN_EQUAL_EQUAL, // ==
    TOKEN_LESS,        // <
    TOKEN_GREATER,     // >
    TOKEN_DOT,         // .
    TOKEN_ARROW,       // ->

    // punctuation / separators
    TOKEN_LPAREN,    // (
    TOKEN_RPAREN,    // )
    TOKEN_LBRACE,    // {
    TOKEN_RBRACE,    // }
    TOKEN_LBRACKET,  // [
    TOKEN_RBRACKET,  // ]
    TOKEN_COMMA,     // ,
    TOKEN_SEMICOLON, // ;
    TOKEN_COLON,     // :
    TOKEN_HASH,      // #
    TOKEN_PREPROCESSOR

};

const char* keywords[] = {
    "if",
    "else",
    "for",
    "while",
    "return",
    "int",
    "float",
    "char",
    "void"
};

constexpr int KEYWORD_COUNT = sizeof(keywords) / sizeof(keywords[0]);

struct Token
{
    TokenType type;
    const char* lexeme;
};

struct TokenList
{
    std::vector<Token> data;
};



void addToken(TokenList* list, Token token)
{
    list->data.push_back(token);
}

bool isKeyword(const char* word)
{
    for (int i = 0; i < KEYWORD_COUNT; i++)
    {
        if (strcmp(word, keywords[i]) == 0)
        {
            return true;
        }
    }
    return false;
}

FILE* openFile(const char* fileName)
{
    FILE* file = fopen(fileName, "r");
    if (file)
    {
        std::cout << "File " << fileName << " opened successfully\n";
    }
    else
    {
        std::cout << "Failed to open file " << fileName << "\n";
    }
    return file;
}

TokenList lexFile(FILE* file)
{
    char lexemeBuffer[64];
    int length = 0;
    int c;
    Token currentToken;
    TokenList tokenList;

    while ((c = fgetc(file)) != EOF)
    {

        if (isspace(c))
            continue;

        // ==========================================================
        //                          STRINGS
        // ==========================================================
        if (c == '"')
        {
            length = 0;
            c = fgetc(file);

            while (c != '"' && c != EOF)
            {
                lexemeBuffer[length++] = static_cast<char>(c);
                c = fgetc(file);
            }

            lexemeBuffer[length] = '\0';

            currentToken.lexeme = strdup(lexemeBuffer);
            currentToken.type = TOKEN_STRING;

            addToken(&tokenList, currentToken);
            continue;
        }

        // ==========================================================
        //                  IDENTIFIERS & KEYWORDS
        // ==========================================================
        if (isalpha(c) || c == '_')
        {
            length = 0;

            while (isalnum(c) || c == '_')
            {
                lexemeBuffer[length++] = static_cast<char>(c);
                c = fgetc(file);
            }
            ungetc(c, file);

            lexemeBuffer[length] = '\0';
            currentToken.lexeme = strdup(lexemeBuffer);

            if (isKeyword(lexemeBuffer))
                currentToken.type = TOKEN_KEYWORD;
            else
                currentToken.type = TOKEN_IDENTIFIER;

            addToken(&tokenList, currentToken);
            continue;
        }

        // ==========================================================
        //                          NUMBERS
        // ==========================================================
        if (isdigit(c))
        {
            length = 0;

            while (isdigit(c))
            {
                lexemeBuffer[length++] = static_cast<char>(c);
                c = fgetc(file);
            }

            lexemeBuffer[length] = '\0';

            currentToken.type = TOKEN_NUMBER;
            currentToken.lexeme = strdup(lexemeBuffer);

            ungetc(c, file);

            addToken(&tokenList, currentToken);
            continue;
        }

        // ==========================================================
        //                      PREPROCESSOR
        // ==========================================================
        if (c == '#')
        {
            length = 0;

            c = fgetc(file);
            while (isalpha(c))
            {
                lexemeBuffer[length++] = static_cast<char>(c);
                c = fgetc(file);
            }

            lexemeBuffer[length] = '\0';
            ungetc(c, file);

            currentToken.type = TOKEN_PREPROCESSOR;
            currentToken.lexeme = strdup(lexemeBuffer);

            addToken(&tokenList, currentToken);
            continue;
        }

        // ==========================================================
        //                          SYMBOLS
        // ==========================================================
        currentToken.lexeme = nullptr;

        int next;

        switch (c)
        {
        case '+':
            currentToken.type = TOKEN_OP;
            currentToken.lexeme = "+";
            break;

        case '-':
            next = fgetc(file);
            if (next == '>')
                currentToken.type = TOKEN_ARROW;
            else
            {
                currentToken.type = TOKEN_OP;
                currentToken.lexeme = "-";
                ungetc(next, file);
            }
            break;

        case '*':
            currentToken.type = TOKEN_OP;
            currentToken.lexeme = "*";
            break;

        case '/':
            currentToken.type = TOKEN_OP;
            currentToken.lexeme = "/";
            break;

        case '=':
            next = fgetc(file);
            if (next == '=')
                currentToken.type = TOKEN_EQUAL_EQUAL;
            else
            {
                currentToken.type = TOKEN_EQUAL;
                ungetc(next, file);
            }
            break;

        case '<':
            currentToken.type = TOKEN_LESS;
            break;

        case '>':
            currentToken.type = TOKEN_GREATER;
            break;

        case '.':
            currentToken.type = TOKEN_DOT;
            break;

        case '(':
            currentToken.type = TOKEN_LPAREN;
            break;

        case ')':
            currentToken.type = TOKEN_RPAREN;
            break;

        case '{':
            currentToken.type = TOKEN_LBRACE;
            break;

        case '}':
            currentToken.type = TOKEN_RBRACE;
            break;

        case '[':
            currentToken.type = TOKEN_LBRACKET;
            break;

        case ']':
            currentToken.type = TOKEN_RBRACKET;
            break;

        case ',':
            currentToken.type = TOKEN_COMMA;
            break;

        case ';':
            currentToken.type = TOKEN_SEMICOLON;
            break;

        case ':':
            currentToken.type = TOKEN_COLON;
            break;

        default:
            continue; // ignore unknown chars
        }

        addToken(&tokenList, currentToken);
    }
    return tokenList;
}
