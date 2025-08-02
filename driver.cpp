/* This flex/bison example is provided to you as a starting point for your
 * assignment. You are free to use its code in your project.
 *
 * This example implements a simple calculator. You can use the '-l' flag to
 * list all the tokens found in the source file, and the '-p' flag (or no flag)
 * to parse the file and to compute the result.
 *
 * Also, if you have any suggestions for improvements, please let us know.
 */

#include <iostream>
#include <string>
#include <map>

#include "driver.hpp"
#include "parser.hpp"
#include "EvalVisitor.hpp"

using namespace std;
using namespace VSOP;


/**
 * @brief Map a token type to a string.
 */
static const map<Parser::token_type, string> type_to_string = {

    /* operators (changed) */
    {Parser::token::ASSIGN, "assign"},
    {Parser::token::MINUS, "minus"},
    {Parser::token::PLUS, "plus"},
    {Parser::token::STAR, "times"},
    {Parser::token::SLASH, "div"},
    {Parser::token::LPAREN, "lpar"},
    {Parser::token::RPAREN, "rpar"},
    
     /* New ones */ 
    {Parser::token::LBRACE, "lbrace"},
    {Parser::token::RBRACE, "rbrace"},
    {Parser::token::COLON, "colon"},
    {Parser::token::SEMICOLON, "semicolon"},
    {Parser::token::COMMA, "comma"},
    {Parser::token::POW, "pow"},
    {Parser::token::EQUAL, "equal"},
    {Parser::token::DOT, "dot"},
    {Parser::token::LOWER, "lower"},
    {Parser::token::LOWER_EQ, "lower-equal"},
    
    /* Keywords */ 
    {Parser::token::CLASS, "class"},
    {Parser::token::AND, "and"},
    {Parser::token::BOOL, "bool"},
    {Parser::token::DO, "do"},
    {Parser::token::ELSE, "else"},
    {Parser::token::EXTENDS, "extends"},
    {Parser::token::FALSE_, "false"},
    {Parser::token::IF, "if"},
    {Parser::token::IN, "in"},
    {Parser::token::INT32, "int32"},
    {Parser::token::ISNULL, "isnull"},
    {Parser::token::LET, "let"},
    {Parser::token::NEW, "new"},
    {Parser::token::NOT, "not"},
    {Parser::token::SELF, "self"},
    {Parser::token::STRING, "string"},
    {Parser::token::THEN, "then"},
    {Parser::token::TRUE_, "true"},
    {Parser::token::UNIT, "unit"},
    {Parser::token::WHILE, "while"},

    /* ID's ands literals */
    {Parser::token::STRING_LITERAL, "string-literal"},
    {Parser::token::TYPE_ID, "type-identifier"},
    {Parser::token::OBJECT_ID, "object-identifier"},
    {Parser::token::INTEGER_LITERAL, "integer-literal"},

};

/**
 * @brief Print the information about a token
 *
 * @param token the token
 */
static void print_token(Parser::symbol_type token)
{
    position pos = token.location.begin;
    Parser::token_type type = (Parser::token_type)token.type_get();

    cout << pos.line << ","
         << pos.column << ","
         << type_to_string.at(type);

    switch (type)
    {
    case Parser::token::TYPE_ID:
    {
        string id = token.value.as<string>();
        cout << "," << id;
        break;
    }
    
    case Parser::token::OBJECT_ID:
    {
        string id = token.value.as<string>();
        cout << "," << id;
        break;
    }

    case Parser::token::INTEGER_LITERAL:
    {
        int value = token.value.as<int>();
        cout << "," << value;
        break;
    }

    case Parser::token::STRING_LITERAL:
    {
        string id = token.value.as<string>();
        cout << "," << id;
        break;
    }

    default:
        break;
    }

    cout << endl;
}

int Driver::lex()
{
    scan_begin();

    int error = 0;

    while (true)
    {
        Parser::symbol_type token = yylex();

        if ((Parser::token_type)token.type_get() == Parser::token::YYEOF)
            
            break;

        if ((Parser::token_type)token.type_get() != Parser::token::YYerror)
            tokens.push_back(token);
	

        else {
            error = 1;
            break;
        }
    }

    scan_end();

    return error;
}

int Driver::parse()
{
    Root *AST;
    scan_begin();

    // == Syntaxic analysis ==
    parser = new Parser(*this, &AST);
    int res = parser->parse();
    
    scan_end();
    
    SyntaxAnalysis s(AST);
    s.analyse();
    //print_AST(s);

    delete parser;

    return res;
}

int Driver::semantic()
{
    Root *AST;
    scan_begin();

    // == Syntaxic analysis ==
    parser = new Parser(*this, &AST);
    int res = parser->parse();

    scan_end();

    // == Semantic analysis ==
    SemanticAnalysis s(AST);
    if (s.analyse()) {
        res = 1;
        //print_typedAST(s);
    }

    return res;
}

void Driver::print_tokens()
{
    for (auto token : tokens)
        print_token(token);
}
