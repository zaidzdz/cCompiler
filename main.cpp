#include "ast.h"

int main()
{
    /*

    FILE* file = openFile("HelloWorld.c");
    if (file)
    {
        //Turn files into tokens
        TokenList tokenList = lexFile(file);
        ast
        fclose(file);
        //Construct AST from tokens

    }
    *
    */
    Error err(MISSING_SEMICOLON,0,0);
    err.print();
    return 0;
}
