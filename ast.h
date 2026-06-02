#pragma once
#include "lexer.h"
#include <string>
#include "error.h"
class Node
{
public:
    Node* rightNode = nullptr;
    Node* leftNode = nullptr;
};
class ast {
    public:
    Node* rootNode;
    int currentToken = 0;
    TokenList tokens;
    ast(TokenList tokens){
        this->tokens = tokens;
        buildAST();
    }
    void buildAST(){
        while (currentToken<tokens.data.size()) { //stop once reaches end


        }
    };
    //GETS NEXT TOKEN AND RETURNS IT
    Token consumeToken(){
        currentToken +=1;
        return tokens.data[currentToken];
    }
    Token consumeManyToken(const int howmany){
        currentToken +=howmany;
        return tokens.data[currentToken];
    }

    //LOOK WITHOUT GOING TO NEXT TOKEN
    Token peakToken(){
        return tokens.data[currentToken+1];
    }
    //LOOK WITHOUT MANY TIMES WITHOUT GOING TO NEXT TOKEN
    Token peakManyToken(const int howmany){
        return tokens.data[currentToken+howmany];
    }
};


class ParseStatement {
    ParseStatement(){

    }
    void expect(TokenType t){

    }

};
class BinaryExpression : public Node {
    public:
        Token op;
        BinaryExpression(Token op, Node* leftNode, Node* rightNode){
            this->op = op;
            this->leftNode = leftNode;
            this->rightNode = rightNode;
        }
};
