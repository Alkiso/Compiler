    /* This flex/bison example is provided to you as a starting point for your
     * assignment. You are free to use its code in your project.
     *
     * This example implements a simple calculator. You can use the '-l' flag to
     * list all the tokens found in the source file, and the '-p' flag (or no flag)
     * to parse the file and to compute the result.
     *
     * Also, if you have any suggestions for improvements, please let us know.
     */

%{
    /* Includes */
    #include <string>
    #include<list>

    #include "parser.hpp"
    #include "driver.hpp"
%}

    /* Flex options
     * - noyywrap: yylex will not call yywrap() function
     * - nounput: do not generate yyunput() function
     * - noinput: do not generate yyinput() function
     * - batch: tell Flex that the lexer will not often be used interactively
     */
%option noyywrap nounput noinput batch

%{
    /* Code to include at the beginning of the lexer file. */
    using namespace std;
    using namespace VSOP;

    // Create a new NUMBER token from the value s.
    Parser::symbol_type make_INTEGER_LITERAL(const string &s,
                                    const location &loc);

                                    
   std::string filtered_str;


    // Print an lexical error message.
    static void print_error(const position &pos,
                            const string &m);
                            
                           

    // Code run each time a pattern is matched.
    #define YY_USER_ACTION  loc.columns(yyleng);

    // Global variable used to maintain the current location.
    location loc;
%}







    /* Lexical Structure by me */
    
lowercase_letter [a-z]
uppercase_letter [A-Z]
letter           ({lowercase_letter}|{uppercase_letter})





operator	['\-''+''*''/''('')''"''<''-''"''{''}'':'';'',''^''=''.''<''<''=']

blank            [ \t\r]
tab              \t
lf               \n
ff               \f
cr               \r
whitespace       { |tab|lf|ff|cr}


inv_letter	a|z|e|y|u|i|o|p|m|l|k|j|h|g|f|d|s|q|w|c|v
inv_operator   ['\-''+''*''('')''<''-''{''}'':'';'',''^''=''.''<''<''=']

 /* Comments by me  - A corriger */
comment           "/"{2}(.)* 
comment_line     "(\*"


/* Keywords by me */ 

class            class
and              and
bool             bool
do               do
else             else
extends          extends
false            false
if               if
in               in
int32            int32
isnull           isnull
let              let
new              new
not              not
self             self
string           string
then             then
true             true
unit             unit
while            while


/*  Identifiers by me */ 

type_id          {uppercase_letter}+({letter}|{digit}|_)*
object_id        {lowercase_letter}+({letter}|{digit}|_)*

 /* String Literals */
string_literal ["]

bin_digit        [0|1]
digit            {bin_digit}|2|3|4|5|6|7|8|9
hex_digit        {digit}|a|b|c|d|e|f|A|B|C|D|E|F

integer_literal {digit}+|0x{hex_digit}+
wrong_literal 	{digit}+({letter})*|{digit}*{letter}*0x{hex_digit}+({letter})*


%x comments filter

%x strings str_filter




%%

%{
    // Code run each time yylex is called.
    loc.step();
%}
    /* Rules */

	int line_num = 1;
	int stack = 0;
	
	location tmp_loc[50];
	

	
{comment_line}  		BEGIN(filter); tmp_loc[stack].begin = loc.end; ++stack; tmp_loc[stack].begin = loc.end-2; 


<filter>[^(*\n] 		
<filter>"*"+[^*)\n]*		
<filter>\n 			++line_num; loc.lines(1); 
<filter>"("+[^(*]*		
<filter>"("+"*" 		++stack; tmp_loc[stack].begin = loc.end; tmp_loc[stack].begin.column = tmp_loc[stack].begin.column -2; 

<filter>"*"+")"    		{	
					--stack;
					if(stack == 0)
					BEGIN(INITIAL);
				}		

<filter><<EOF>> 		{	
					print_error(tmp_loc[stack].begin, "Not - terminated comment\n" + string(yytext));
					BEGIN(INITIAL);
					return Parser::make_YYerror(loc);
					

					 
				} // End of comments


{string_literal}		{
					BEGIN(str_filter);    
					filtered_str = "\"";
				} 


<str_filter><<EOF>> 		{	
					print_error(loc.begin, "Not - terminated String\n" + string(yytext));
					BEGIN(INITIAL);	
					return Parser::make_YYerror(loc);
					//return Parser::make_YYEOF(loc);
				}


 
<str_filter>\\+{blank}*+\n(" "|\t)*	loc.lines(1); loc.columns(yyleng-2);

<str_filter>\n			{	
					loc.columns(-1);
					print_error(loc.end, "Invalid line feed\n" + string(yytext)); loc.lines(1);
					BEGIN(INITIAL);	
					return Parser::make_YYerror(loc);
				}
<str_filter>\\+({inv_letter}|{inv_operator})		{
					BEGIN(INITIAL);	
					loc.columns(-1); 
					print_error(loc.end-1, "Invalid escape sequence\n" + string(yytext)); loc.lines(1);	
					
					return Parser::make_YYerror(loc);
				}
				
				
				
<str_filter>\\+["]		filtered_str = filtered_str + "\\x22"; /* ASCII for " */					
<str_filter>\\+n		filtered_str = filtered_str + "\\x0a"; /* ASCII for  \n */ 
<str_filter>\\+r		filtered_str = filtered_str + "\\x0d"; /* ASCII for  \r */ 
<str_filter>\\+t		filtered_str = filtered_str + "\\x09"; /* ASCII for  \t */	
<str_filter>\\+b		filtered_str = filtered_str + "\\x08"; /* ASCII for  \b */ 
<str_filter>\\{2}		filtered_str = filtered_str + "\\x5c"; /* ASCII for  \\ */ 
<str_filter>\\x{hex_digit}{0,1}	{
					BEGIN(INITIAL);	
					loc.columns(-yyleng+1); 
					print_error(loc.end-1, "Invalid escape sequence\n" + string(yytext)); loc.lines(1);
					
					return Parser::make_YYerror(loc);
				}
<str_filter>\\x{hex_digit}{2,}	filtered_str = filtered_str + yytext; /* ASCII for  \\ */ 
<str_filter>[^"\\\n]		filtered_str = filtered_str + yytext; 
<str_filter>["]			{	filtered_str = filtered_str +  "\"";
					BEGIN(INITIAL);
					return Parser::make_STRING_LITERAL(filtered_str, loc);
				} // End of String literal
				
              



				
				
{integer_literal}		return make_INTEGER_LITERAL(yytext, loc);
						
			
			

    /* White spaces */
{blank}+    loc.step();
\n+         loc.lines(yyleng); loc.step();

    /* Operators */
"-"         return Parser::make_MINUS(loc);
"+"         return Parser::make_PLUS(loc);
"*"         return Parser::make_STAR(loc);
"/"{1}      return Parser::make_SLASH(loc);
"("         return Parser::make_LPAREN(loc);
")"         return Parser::make_RPAREN(loc);
"<-"        return Parser::make_ASSIGN(loc);

 /* Added by Me */
"{"         return Parser::make_LBRACE(loc);
"}"         return Parser::make_RBRACE(loc);
":"         return Parser::make_COLON(loc);
";"         return Parser::make_SEMICOLON(loc);
","         return Parser::make_COMMA(loc);
"^"         return Parser::make_POW(loc);
"="         return Parser::make_EQUAL(loc);
"."         return Parser::make_DOT(loc);
"<"         return Parser::make_LOWER(loc);
"<="        return Parser::make_LOWER_EQ(loc);


 /* Keywords by me */

{class}     return Parser::make_CLASS(yytext, loc);
{and}       return Parser::make_AND(yytext, loc);
{bool}      return Parser::make_BOOL(yytext, loc);
{do}        return Parser::make_DO(yytext, loc);
{else}      return Parser::make_ELSE(yytext, loc);
{extends}   return Parser::make_EXTENDS(yytext, loc);
{false}     return Parser::make_FALSE_(yytext, loc);
{if}        return Parser::make_IF(yytext, loc);
{in}        return Parser::make_IN(yytext, loc);
{int32}     return Parser::make_INT32(yytext, loc);
{isnull}    return Parser::make_ISNULL(yytext, loc);
{let}       return Parser::make_LET(yytext, loc);
{new}       return Parser::make_NEW(yytext, loc);
{not}       return Parser::make_NOT(yytext, loc);
{self}      return Parser::make_SELF(yytext, loc);
{string}    return Parser::make_STRING(yytext, loc);
{then}      return Parser::make_THEN(yytext, loc);
{true}      return Parser::make_TRUE_(yytext, loc);
{unit}      return Parser::make_UNIT(yytext, loc);
{while}     return Parser::make_WHILE(yytext, loc);

    /* Numbers and identifiers */
 

             
{type_id}          return Parser::make_TYPE_ID(yytext, loc);
{object_id}        return Parser::make_OBJECT_ID(yytext, loc);


    /* String Literals */

{comment}          break;


   /* Errors */
{wrong_literal}   {
			print_error(loc.begin, "Wrong literal\n" + string(yytext));
		 	return Parser::make_YYerror(loc);
		 }


    /* Invalid characters */
.           {
                print_error(loc.begin, "invalid character: " + string(yytext));
                return Parser::make_YYerror(loc);
}
    
    /* End of file */
<<EOF>>     	{

				return Parser::make_YYEOF(loc);
		}
		
%%

    /* User code */

Parser::symbol_type make_INTEGER_LITERAL(const string &s,
                                const location& loc)
{
    if(s[1] == 'x'){
    	int n = stoi(s, 0, 16);
    	return Parser::make_INTEGER_LITERAL(n, loc);
    }
    else{
    	int n = stoi(s);
    	return Parser::make_INTEGER_LITERAL(n, loc);
    }
    

}



static void print_error(const position &pos, const string &m)
{
    cerr << *(pos.filename) << ":"
         << pos.line << ":"
         << pos.column << ":"
         << " lexical error: "
         << m
         << endl;
}




void Driver::scan_begin()
{
    loc.initialize(&source_file);

    if (source_file.empty() || source_file == "-")
        yyin = stdin;
    else if (!(yyin = fopen(source_file.c_str(), "r")))
    {
        cerr << "cannot open " << source_file << ": " << strerror(errno) << '\n';
        exit(EXIT_FAILURE);
    }
}

void Driver::scan_end()
{
    fclose(yyin);
}
