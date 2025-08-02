/* This flex/bison example is provided to you as a starting point for your
 * assignment. You are free to use its code in your project.
 *
 * This example implements a simple calculator. You can use the '-l' flag to
 * list all the tokens found in the source file, and the '-p' flag (or no flag)
 * to parse the file and to compute the resuLOWER_EQ.
 *
 * Also, if you have any suggestions for improvements, please let us know.
 */

%skeleton "lalr1.cc" // -*- C++ -*-
%language "c++"
%require "3.7.5"
%locations

%defines

// Put parser inside a namespace
%define api.namespace {VSOP}

// Give the name of the parser class
%define api.parser.class {Parser}

// Force the token kind enum (used by the lexer) and the symbol kind enum
// (used by the parser) to use the same value for the tokens.
// (e.g. '+' will be represented by the same integer value in both enums.)
%define api.token.raw

// Tokens contain their type, value and location
// Also allow to use the make_TOKEN functions
%define api.token.constructor

// Allow to use C++ objects as semantic values
%define api.value.type variant

// Add some assertions.
%define parse.assert

// C++ code put inside header file
%code requires {
    #include <string>
    #include <vector>
    #include <tuple>
    #include <algorithm>

    #include "ASTVisitor.hpp"
    #include "ClassNode.hpp"
    //#include "ASTNode.hpp"
    #include "ClassBodyNode.hpp"
    #include "FormalNode.hpp"
    #include "FieldNode.hpp"
    #include "MethodNode.hpp"
    #include "ExpressionNode.hpp"
    #include "DataNode.hpp"
    #include "Root.hpp"
    //#include "EvalVisitor.hpp"

    namespace VSOP
    {
        class Driver;
    }
}

// Add an argument to the parser constructor
%parse-param {VSOP::Driver &driver}
%parse-param {Root **root}

%code {
    #include "driver.hpp"
    using namespace std;

    //std::vector<VSOP::Parser::symbol_type> tokens;

    ClassNode *AST;
    ExpressionNode *nodeAST;

    std::string currClass;
    std::string currMethod;
    std::map<std::string, string> parent;
    std::map<std::string, std::map<std::string, Type>> formal_params;
    std::map<std::string, Type> field_params;
    std::map<std::string, std::map<std::string, Type>> let_params;
    std::map<std::string, std::map<std::string, Type>> news;
    Type block_type;

    //VSOP::location loc;
}

// Token and symbols definitions
%token
    ASSIGN     "<-"
    MINUS      "-"
    PLUS       "+"
    STAR       "*"
    SLASH      "/"
    LPAREN     "("
    RPAREN     ")"
    
    LBRACE     "{"
    RBRACE     "}"
    COLON      ":"  
    SEMICOLON  ";"
    COMMA      ","
    POW        "^"
    DOT        "."
    EQUAL      "="
    LOWER      "<"
    LOWER_EQ   "<="
;

// For some symbols, need to store a value
%token <std::string> CLASS "class"
%token <std::string> AND "and"
%token <std::string> BOOL "bool"
%token <std::string> DO "do"
%token <std::string> ELSE "else"
%token <std::string> EXTENDS "extends"
%token <std::string> FALSE_ "false"
%token <std::string> IF "if"
%token <std::string> IN "in"
%token <std::string> INT32 "int32"
%token <std::string> ISNULL "isnull"
%token <std::string> LET "let"
%token <std::string> NEW "new"
%token <std::string> NOT "not"
%token <std::string> SELF "self"
%token <std::string> STRING "string"
%token <std::string> THEN "then"
%token <std::string> TRUE_ "true"
%token <std::string> UNIT "unit"
%token <std::string> WHILE "while"

%token <std::string> TYPE_ID "type-identifier"
%token <std::string> OBJECT_ID "object-identifier"

%token <std::string> STRING_LITERAL "string-literal"
%token <std::string> REGULAR_CHAR "regular-char"
%token <std::string> ESCAPED_CHAR "escaped-char"
%token <std::string> ESCAPE_SEQ "escape-sequence"

%token <std::string> EOF_COMMENT "COMMENT_LINE"
%token <std::string> IDENTIFIER "identifier"
%token <int> INTEGER_LITERAL "integer-literal"

%type <Root*> program
%type <ClassNode*> class
%type <ClassBodyNode*> classBody
%type <FieldNode*> field
%type <MethodNode*> method
%type <std::vector<FormalNode*>*> formals
%type <FormalNode*> formal
%type <std::vector<ExpressionNode*>*> block
%type <std::vector<ExpressionNode*>*> args
%type <ExpressionNode*> exp
%type <ExpressionNode*> comparison
%type <ExpressionNode*> unary
%type <ExpressionNode*> binary
%type <ExpressionNode*> assign
%type <ExpressionNode*> if
%type <ExpressionNode*> let
%type <ExpressionNode*> call
%type <Type> type
%type <std::string> extend
%type <std::string> classID
%type <std::tuple<std::string, Type>> obj

// Binary operators have higher precedence than unary operators
%nonassoc NOT

// Precedence
%left LOWER_EQ LOWER EQUAL
%left PLUS MINUS
%left STAR SLASH
%left POW

%nonassoc ISNULL

%%
// Grammar rule

%start program;

program:               { $$ = nullptr;                     }
       | class         { *root = new Root($1); $$ = *root; }
       | program class { $1->add_class($2); $$ = $1;        
  //location loc;
  //loc.begin.line = @1.first_line;
  //loc.begin.column = @1.first_column;
  //loc.end.line = @1.last_line;
  //loc.end.column = @1.last_column; 

  
  //position p("output.txt", @1.first_line, @1.first_column);
  }


class: classID extend LBRACE classBody RBRACE {
    //driver.getLocation($1)
    parent[$1] = $2; $$ = new ClassNode($1, $2, $4, @1); }

classID: CLASS TYPE_ID {
    //auto token = std::find(tokens.begin(), tokens.end(), $1);
    /*std::string id;
    //Parser::symbol_type token;
    auto it = std::find_if(tokens.begin(), tokens.end(), [&](Parser::symbol_type token) {
    return $2 == token.value.as<string>(); });
    error(it->location, "semantic error: ");*/

    /*for (auto it = tokens.begin(); it != tokens.end(); ++it) {
        id = it->value.as<string>();
        //cout << "i: " << id << endl;
        if ($2 == id) {
            //cerr << driver.get_source_file() << ":" << it->location.begin.line << ":" << it->location.begin.column << ":" << endl;
            error(it->location, "semantic error: ");
            break;
        }
    }*/
    //cerr << id->location.begin.line << endl;
    /*cerr << $1.location.begin.line << endl;*/ currClass = $2; $$ = currClass; }

extend:                 { $$ = "Object"; }
      | EXTENDS TYPE_ID { $$ = $2;       }

classBody:                 { $$ = nullptr;               }
         | field           { $$ = new ClassBodyNode($1, @1); }
         | classBody field {
            $1->add_field($2);
            $$ = $1;
         }  
         | method           { $$ = new ClassBodyNode($1, @1); }
         | classBody method {
            $1->add_method($2);
            $$ = $1;
         }

field: OBJECT_ID COLON type SEMICOLON                            { $$ = new FieldNode($1, $3, @1); field_params[$1] = $3; }  
     | OBJECT_ID COLON type ASSIGN exp                           { $$ = new FieldNode($1, $3, $5, @1); field_params[$1] = $3; }
     | OBJECT_ID COLON type ASSIGN exp SEMICOLON                 { $$ = new FieldNode($1, $3, $5, @1); field_params[$1] = $3; }
     | OBJECT_ID COLON type ASSIGN LBRACE block RBRACE           { $$ = new FieldNode($1, $3, $6, @1); field_params[$1] = $3; }
     | OBJECT_ID COLON type ASSIGN LBRACE block RBRACE SEMICOLON { $$ = new FieldNode($1, $3, $6, @1); field_params[$1] = $3; }
           
method: OBJECT_ID LPAREN formals RPAREN COLON type LBRACE block RBRACE { $$ = new MethodNode($1, $3, $6, $8, @1); currMethod = $1; news[currClass][$1] = $6; }

formals:                      { $$ = nullptr;                                           }
       | formal               { $$ = new std::vector<FormalNode*>(); $$->push_back($1); }
       | formals COMMA formal {
            $1->push_back($3);
            $$ = $1;
       }

formal: OBJECT_ID COLON type { $$ = new FormalNode($1, $3, @1); formal_params[currMethod]
[$1] = $3; }

type: TYPE_ID { $$ = Type(Type::CLASS, $1, @1); } 
    | INT32   { $$ = Type(Type::INT32, @1);     } 
    | BOOL    { $$ = Type(Type::BOOL, @1);      } 
    | STRING  { $$ = Type(Type::STRING, @1);    }
    | UNIT    { $$ = Type(Type::UNIT, @1);      }

block: { $$ = nullptr; }
     | exp { $$ = new std::vector<ExpressionNode*>(); $$->push_back($1); }
     | block exp {
        $1->push_back($2);
        $$ = $1;
        block_type = $2->getType();
     }
     | block SEMICOLON exp {
        $1->push_back($3);
        $$ = $1;
        block_type = $3->getType();
     }
     | block SEMICOLON LBRACE block RBRACE {
        for (auto it = $4->begin(); it != $4->end(); ++it)
            $1->push_back(*it);
        $$ = $1;
     }

exp: TRUE_             { $$ = new DataNode(Type(Type::BOOL, $1), $1, @1);                  }
   | FALSE_            { $$ = new DataNode(Type(Type::BOOL, $1), $1, @1);                  }
   | SELF              { $$ = new DataNode(Type(Type::CLASS, currClass, @1), $1, @1);                }
   | LPAREN RPAREN     { $$ = new DataNode(Type(Type::UNIT, "()"), "()", @1);                }
   | STRING_LITERAL    { $$ = new DataNode(Type(Type::STRING, $1), $1, @1);                } 
   | INTEGER_LITERAL   { $$ = new DataNode(Type(Type::INT32, std::to_string($1)), std::to_string($1), @1); }
   | OBJECT_ID         { auto formal = formal_params[currMethod].find($1);
                         auto field = field_params.find($1);
                         auto let = let_params[currMethod].find($1);
                         if (field != field_params.end())
                            $$ = new DataNode(field->second, $1, @1);
                         if (formal != formal_params[currMethod].end())
                            $$ = new DataNode(formal->second, $1, @1);
                         if (let != let_params[currMethod].end())
                            $$ = new DataNode(let->second, $1, @1);
                         if (formal == formal_params[currMethod].end() && field == field_params.end() && let == let_params[currMethod].end())
                            $$ = new DataNode(Type(Type::OBJECT_ID, $1), $1, @1);
                       }
   | NEW TYPE_ID       { $$ = new NewNode(Type(Type::CLASS, $2, @2), @2);            }
   | WHILE exp DO exp  { $$ = new WhileNode($2, $4, @2);                         }
   | WHILE exp DO LBRACE block RBRACE  { $$ = new WhileNode($2, $5, @2);                         }
   | IDENTIFIER        {
                            if (!driver.has_variable($1)) {
                                error(@1, "variable " + $1 + " not defined");
                                YYERROR;
                            }
                        }
    | unary             { $$ = $1; }
    | binary            { $$ = $1; }
    | assign            { $$ = $1; }
    | if                { $$ = $1; }
    | call              { $$ = $1; }
    | let               { $$ = $1; }
    | "(" exp ")"       { $$ = $2; }

unary: NOT exp               { $$ = new UnOpNode($1, $2, @1);  }
     | MINUS exp             { $$ = new UnOpNode("-", $2, @1); }
     | ISNULL exp            { $$ = new UnOpNode($1, $2, @1);  }

binary: comparison AND exp    { $$ = new BinaryOpNode($1, $3, "and", @2); }
      | exp LOWER_EQ exp      { $$ = new BinaryOpNode($1, $3, "<=", @2);  }
      | exp LOWER exp         { $$ = new BinaryOpNode($1, $3, "<", @2);   }
      | exp EQUAL exp         { $$ = new BinaryOpNode($1, $3, "=", @2);   }
      | exp PLUS exp          { $$ = new BinaryOpNode($1, $3, "+", @2);   }
      | exp MINUS exp         { $$ = new BinaryOpNode($1, $3, "-", @2);   }
      | exp STAR exp          { $$ = new BinaryOpNode($1, $3, "*", @2);   }
      | exp SLASH exp         { $$ = new BinaryOpNode($1, $3, "/", @2);   }
      | exp POW exp           { $$ = new BinaryOpNode($1, $3, "^", @2);   }

assign: OBJECT_ID ASSIGN exp           { $$ = new AssignNode($1, $3, @1); }
      | OBJECT_ID ASSIGN exp SEMICOLON { $$ = new AssignNode($1, $3, @1); }

if: IF exp THEN exp                                          { $$ = new IfNode((ExpressionNode *) $2, (ExpressionNode *) $4, (ExpressionNode *) nullptr);                      }
  | IF exp THEN LBRACE block RBRACE                          { $$ = new IfNode((ExpressionNode *) $2, (std::vector<ExpressionNode*>*) $5, (ExpressionNode *) nullptr);         }
  | IF exp THEN exp ELSE exp                                 { $$ = new IfNode((ExpressionNode *) $2, (ExpressionNode *) $4, (ExpressionNode *) $6);                           }
  | IF exp THEN exp ELSE LBRACE block RBRACE                 { $$ = new IfNode((ExpressionNode *) $2, (ExpressionNode *) $4, (std::vector<ExpressionNode*>*) $7);              }
  | IF exp THEN LBRACE block RBRACE ELSE exp                 { $$ = new IfNode((ExpressionNode *) $2, (std::vector<ExpressionNode*>*) $5, (ExpressionNode *) $8);              }
  | IF exp THEN LBRACE block RBRACE ELSE LBRACE block RBRACE { $$ = new IfNode((ExpressionNode *) $2, (std::vector<ExpressionNode*>*) $5, (std::vector<ExpressionNode*>*) $9); }

let: LET obj IN exp                                     { $$ = new LetNode(std::get<0>($2), std::get<1>($2), $4, @2); }
   | LET obj IN LBRACE block RBRACE                     { $$ = new LetNode(std::get<0>($2), std::get<1>($2), $5, @2); }
   | LET obj exp IN exp                                 { $$ = new LetNode(std::get<0>($2), std::get<1>($2), $3, $5, @2); }
   | LET obj exp IN LBRACE block RBRACE                 { $$ = new LetNode(std::get<0>($2), std::get<1>($2), $3, $6, @2); }
   | LET obj LBRACE block RBRACE IN exp                 { $$ = new LetNode(std::get<0>($2), std::get<1>($2), $4, $7, @2); }
   | LET obj LBRACE block RBRACE IN LBRACE block RBRACE { $$ = new LetNode(std::get<0>($2), std::get<1>($2), $4, $8, @2); }

call: OBJECT_ID LPAREN args RPAREN                   { $$ = new CallNode(Type(Type::CLASS, currClass, @1), $1, $3, @1); }
    | exp DOT OBJECT_ID LPAREN args RPAREN           { std::string class_name = parent[$1->getValue()];
                                                        if (class_name == "Object")
                                                            class_name = $1->getValue();
                                                        $$ = new CallNode($1->getType(), $1, $3, $5, @3);      }
    | exp DOT OBJECT_ID LPAREN args RPAREN SEMICOLON {  std::string class_name = parent[$1->getValue()];
                                                         if (class_name == "Object")
                                                            class_name = $1->getValue();
                                                         $$ = new CallNode($1->getType(), $1, $3, $5, @3);      }

comparison: exp { $$ = $1; }

args: { $$ = nullptr;                                                   }
    | exp { $$ = new std::vector<ExpressionNode*>(); $$->push_back($1); }
    | args COMMA exp {
        $1->push_back($3);
        $$ = $1;
    }

obj: OBJECT_ID COLON type { $$ = std::make_tuple($1, $3); let_params[currMethod][$1] = $3; }
   | OBJECT_ID COLON type ASSIGN { $$ = std::make_tuple($1, $3); let_params[currMethod][$1] = $3; }

%%
// User code
void VSOP::Parser::error(const location_type &l, const std::string& m)
{
    const position &pos = l.begin;

    cerr << *(pos.filename) << ":"
         << pos.line << ":" 
         << pos.column << ": "
         << m
         << endl;
}
