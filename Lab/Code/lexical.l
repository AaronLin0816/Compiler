%{
    #include "syntax-tree.h"
    #define YYSTYPE ST*
    #include "syntax.tab.h"

    int lines = 1;
    extern int error_num;  
    extern int print_flag;
    int yycolumn = 1;
    #define YY_USER_ACTION \
    yylloc.first_line = yylloc.last_line = lines; \
    yylloc.first_column = yycolumn; \
    yylloc.last_column = yycolumn + yyleng - 1; \
    yycolumn += yyleng;
%}

digit [0-9]
letter [_a-zA-Z]
negChar[@~]
Char [_0-9a-zA-Z]


%%

{digit}|([1-9]{digit}+)  {yylval = new_node("INT", yytext, lines, 1);return INT;}
(0|[1-9]{digit}*)\.{digit}+  {yylval = new_node("FLOAT", yytext, lines, 1);return FLOAT;}
"<"|">"|"<="|">="|"=="|"!="  {yylval = new_node("RELOP", yytext, lines, 1);return RELOP;}
"struct" {yylval = new_node("STRUCT", yytext, lines, 1);return STRUCT;}
"return" {yylval = new_node("RETURN", yytext, lines, 1);return RETURN;}
"while"  {yylval = new_node("WHILE", yytext, lines, 1);return WHILE;}
"if" {yylval = new_node("IF", yytext, lines, 1);return IF;}
"else" {yylval = new_node("ELSE", yytext, lines, 1);return ELSE;}
"int"|"float"  {yylval = new_node("TYPE", yytext, lines, 1);return TYPE;}
{letter}({letter}|{digit})*  {yylval = new_node("ID", yytext, lines, 1);return ID;}
{digit}({letter}|{digit})*  {
                                printf("Error type A at line %d: Mysterious characters \'%s\'\n", lines, yytext);
                                print_flag = 0;
                                yylval = new_node("ID", yytext, lines, 1);return ID;
                            }
({Char}|{negChar})*{negChar}({Char}|{negChar})*  {
                                                    printf("Error type A at line %d: Mysterious characters \'%s\'\n", lines, yytext);
                                                    print_flag = 0;
                                                    yylval = new_node("ID", yytext, lines, 1);return ID;
                                                 }
";"  {yylval = new_node("SEMI", yytext, lines, 1);return SEMI;}
","  {yylval = new_node("COMMA", yytext, lines, 1);return COMMA;}
"//" {char c = input();while(c != '\n'){c = input();}lines++;}
"*/" {printf("Error type B at Line %d: Syntax error.\n", lines);print_flag = 0;}
"/*" {
        char c = input();
        while(c != '\0'){
            if (c == '\n'){
                lines++;
                c = input();
            }
            else if (c == '*'){
                c = input();
                if (c == '/'){
                    break;
                }
            }
            else{
                c = input();
            }
        }
        if (c == '\0'){
            printf("Error type B at line %d:Error note\n", lines);
        }
     }
[ \t\r]+ {}
\n  {lines++;yycolumn = 1;}
"(" {yylval = new_node("LP", yytext, lines, 1);return LP;}
")" {yylval = new_node("RP", yytext, lines, 1);return RP;}
"[" {yylval = new_node("LB", yytext, lines, 1);return LB;}
"]" {yylval = new_node("RB", yytext, lines, 1);return RB;}
"{" {yylval = new_node("LC", yytext, lines, 1);return LC;}
"}" {yylval = new_node("RC", yytext, lines, 1);return RC;}
"+" {yylval = new_node("PLUS", yytext, lines, 1);return PLUS;}
"-" {yylval = new_node("MINUS", yytext, lines, 1);return MINUS;}
"*" {yylval = new_node("STAR", yytext, lines, 1);return STAR;}
"/" {yylval = new_node("DIV", yytext, lines, 1);return DIV;}
"=" {yylval = new_node("ASSIGNOP", yytext, lines, 1);return ASSIGNOP;}
"||" {yylval = new_node("OR", yytext, lines, 1);return OR;}
"&&" {yylval = new_node("AND", yytext, lines, 1);return AND;}
"." {yylval = new_node("DOT", yytext, lines, 1);return DOT;}
"!" {yylval = new_node("NOT", yytext, lines, 1);return NOT;}
.   {printf("Error type A at line %d: Mysterious characters \'%s\'\n", lines, yytext);}

%%

