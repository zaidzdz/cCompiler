#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
/*
TODO:
Add comments to lexer

*/

typedef enum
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
    TOKEN_PLUS,        // +
    TOKEN_MINUS,       // -
    TOKEN_STAR,        // *
    TOKEN_SLASH,       // /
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

} TokenType;
const char *keywords[] = {
    "if",
    "else",
    "for",
    "while",
    "return",
    "int",
    "float",
    "char",
    "void"};

#define KEYWORD_COUNT (sizeof(keywords) / sizeof(keywords[0]))

typedef struct
{
    TokenType type;
    const char *lexeme;
} Token;
typedef struct
{
    Token *data;
    int count;
    int capacity;
} TokenList;
TokenList tokenList;
void initTokenList(TokenList *list)
{
    list->count = 0;
    list->capacity = 32; // start small
    list->data = malloc(sizeof(Token) * list->capacity);
}
void addToken(TokenList *list, Token token)
{

    // expand size by 2 if to full
    if (list->count >= list->capacity)
    {
        list->capacity *= 2;
        list->data = realloc(list->data,
                             sizeof(Token) * list->capacity);
    }

    list->data[list->count++] = token;
}

int isKeyword(const char *word)
{
    for (int i = 0; i < KEYWORD_COUNT; i++)
    {
        if (strcmp(word, keywords[i]) == 0)
        {
            return 1;
        }
    }
    return 0;
}

FILE *openFile(const char *fileName)
{
    FILE *file = fopen(fileName, "r");
    if (file)
    {
        printf("File %s opened successfully\n", fileName);
    }
    else
    {
        printf("Failed to open file %s\n", fileName);
    }
    return file;
}
#include <ctype.h>

void parseFile(FILE *file)
{
    char lexemeBuffer[64];
    int length = 0;
    int c;
    Token currentToken;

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
                lexemeBuffer[length++] = (char)c;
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
                lexemeBuffer[length++] = (char)c;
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
                lexemeBuffer[length++] = (char)c;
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
                lexemeBuffer[length++] = (char)c;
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
        currentToken.lexeme = NULL; // symbols don't need strings

        int next;

        switch (c)
        {
        case '+':
            currentToken.type = TOKEN_PLUS;
            break;

        case '-':
            next = fgetc(file);
            if (next == '>')
                currentToken.type = TOKEN_ARROW;
            else
            {
                currentToken.type = TOKEN_MINUS;
                ungetc(next, file);
            }
            break;

        case '*':
            currentToken.type = TOKEN_STAR;
            break;

        case '/':
            currentToken.type = TOKEN_SLASH;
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
}

int main()
{
    initTokenList(&tokenList);
    FILE *file = openFile("HelloWorld.c");
    if (file)
    {
        parseFile(file);
        fclose(file);
        for (int i = 0; i < tokenList.count; i++)
        {
            Token t = tokenList.data[i];

            if (t.lexeme)
                printf("Token[%d] Type=%d  Lexeme=%s\n", i, t.type, t.lexeme);
            else
                printf("Token[%d] Type=%d  Lexeme=(symbol)\n", i, t.type);
        }
    }

    return 0;
}
