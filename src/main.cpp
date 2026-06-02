#include "ast.h"

int main()
{

    FILE* file = openFile("Test.c");
    if (file)
    {
        //Turn files into tokens
        TokenList tokenList = lexFile(file);
        fclose(file);
        //Construct AST from tokens

    }


    Error err(MISSING_SEMICOLON,0,0);
    err.print();
    return 0;
}
