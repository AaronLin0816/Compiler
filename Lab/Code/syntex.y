%{
    #include "syntax-tree.h"
    #include "lex.yy.c"
    #define YYSTYPE ST*
    #include <stdio.h>
    #include <stdlib.h>

    extern int lines;
    extern void yyerror(char* msg);
    extern ST* parser_tree;
    extern int print_flag;
    int error_num = 0;
%}



%token INT 
%token FLOAT 
%token ID
%token TYPE STRUCT RETURN WHILE IF ELSE
%token PLUS MINUS STAR DIV ASSIGNOP
%token AND
%token OR
%token RELOP
%token LB RB LC RC LP RP
%token DOT COMMA SEMI NOT


%right ASSIGN
%left OR
%left AND
%left RELOP
%left PLUS MINUS
%left STAR DIV
%right NOT
%left DOT
%left LB RB
%left LP RP

%nonassoc LOWER_THAN_ELSE
%nonassoc ELSE

%%
/*High-level Definitions*/
Program : ExtDefList {$$ = new_node("Program", "Program", @$.first_line, 0); insert_node($$, $1);parser_tree = $$;}
  ;
ExtDefList : ExtDef ExtDefList {$$ = new_node("ExtDefList", "ExtDefList", @$.first_line, 0);insert_node($$, $1); insert_node($$, $2);}
  | /*empty*/ {$$ = NULL;}
  ;
ExtDef : Specifier ExtDecList SEMI {$$ = new_node("ExtDef", "ExtDef", @$.first_line, 0); insert_node($$, $1); insert_node($$, $2);insert_node($$, $3);}
  | Specifier SEMI {$$ = new_node("ExtDef", "ExtDef", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);}
  | Specifier FunDec CompSt {$$ = new_node("ExtDef", "ExtDef", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);}
  | Specifier FunDec SEMI{$$ = new_node("ExtDef", "ExtDef", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);}
  | Specifier ExtDecList error SEMI 
  | Specifier error SEMI 
  | Specifier error CompSt 
  | Specifier FunDec error SEMI 
  | error SEMI 
  ;
ExtDecList : VarDec {$$ = new_node("ExtDecList", "ExtDecList", @$.first_line, 0);insert_node($$, $1);}
  | VarDec COMMA ExtDecList {$$ = new_node("ExtDecList", "ExtDecList", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);}
  ;

/*Specifiers*/
Specifier : TYPE {$$ = new_node("Specifier", "Specifier", @$.first_line, 0);insert_node($$, $1);}
  |StructSpecifier {$$ = new_node("Specifier", "Specifier", @$.first_line, 0);insert_node($$, $1);}
  ;
StructSpecifier : STRUCT OptTag LC DefList RC {$$ = new_node("StructSpecifier", "StructSpecifier", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);insert_node($$, $4);insert_node($$, $5);}
  | STRUCT Tag {$$ = new_node("StructSpecifier", "StructSpecifier", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);}
  | STRUCT error LC error RC
  | STRUCT OptTag LC error RC 
  | STRUCT OptTag error 
  ;
OptTag : ID {$$ = new_node("OptTag", "OptTag", @$.first_line, 0);insert_node($$, $1);}
  | /*empty*/ {$$ = NULL;}
  ;
Tag : ID {$$ = new_node("Tag", "Tag", @$.first_line, 0);insert_node($$, $1);}
  ;

/*Declarators*/
VarDec : ID {$$ = new_node("VarDec", "VarDec", @$.first_line, 0);insert_node($$, $1);}
  | VarDec LB INT RB {$$ = new_node("VarDec", "VarDec", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);insert_node($$, $4);}
  | VarDec LB error RB 
  | error LB INT RB 
  ;
FunDec : ID LP VarList RP {$$ = new_node("FunDec", "FunDec", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);insert_node($$, $4);}
  | ID LP RP {$$ = new_node("FunDec", "FunDec", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);}
  | ID LP error RP 
  | error LP RP 
  ;
VarList : ParamDec COMMA VarList {$$ = new_node("VarList", "VarList", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);}
  | ParamDec {$$ = new_node("VarList", "VarList", @$.first_line, 0);insert_node($$, $1);}
  | ParamDec COMMA error 
  ;
ParamDec : Specifier VarDec {$$ = new_node("ParamDec", "ParamDec", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);}
  ;

/*Statements*/
CompSt : LC DefList StmtList RC {$$ = new_node("CompSt", "CompSt", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);insert_node($$, $4);}
  | LC error RC 
  | LC DefList StmtList error RC
  ;
StmtList : Stmt StmtList {$$ = new_node("StmtList", "StmtList", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);}
  | /*empty*/ {$$ = NULL;}
  ;
Stmt : Exp SEMI   {$$ = new_node("Stmt", "Stmt", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);}
  | CompSt   {$$ = new_node("Stmt", "Stmt", @$.first_line, 0);insert_node($$, $1);}
  | RETURN Exp SEMI   {$$ = new_node("Stmt", "Stmt", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);}
  | IF LP Exp RP Stmt %prec LOWER_THAN_ELSE   {$$ = new_node("Stmt", "Stmt", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);insert_node($$, $4);insert_node($$, $5);}
  | IF LP Exp RP Stmt ELSE Stmt   {$$ = new_node("Stmt", "Stmt", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);insert_node($$, $4);insert_node($$, $5);insert_node($$, $6);insert_node($$, $7);}
  | WHILE LP Exp RP Stmt   {$$ = new_node("Stmt", "Stmt", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);insert_node($$, $4);insert_node($$, $5);}
  | error Exp SEMI 
  | WHILE LP error RP Stmt
  | IF LP error RP Stmt 
  | IF LP error RP Stmt ELSE Stmt 
  | error SEMI 
  ;

/*Local Definitions*/
DefList : Def DefList {$$ = new_node("DefList", "DefList", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);}
  | /*empty*/ {$$ = NULL;}
  ;
Def : Specifier DecList SEMI {$$ = new_node("Def", "Def", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);}
  | Specifier error SEMI
  ;
DecList : Dec {$$ = new_node("DecList", "DecList", @$.first_line, 0);insert_node($$, $1);}
  | Dec COMMA DecList {$$ = new_node("DecList", "DecList", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);}
  | error DecList
  ;
Dec : VarDec {$$ = new_node("Dec", "Dec", @$.first_line, 0);insert_node($$, $1);}
  | VarDec ASSIGNOP Exp {$$ = new_node("Dec", "Dec", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);}
  | VarDec error Exp
  | VarDec ASSIGNOP error
/*Expressions*/
Exp : Exp ASSIGNOP Exp {$$ = new_node("Exp", "Exp", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);}
  | Exp AND Exp  {$$ = new_node("Exp", "Exp", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);}
  | Exp OR Exp   {$$ = new_node("Exp", "Exp", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);}
  | Exp RELOP Exp  {$$ = new_node("Exp", "Exp", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);}
  | Exp PLUS Exp  {$$ = new_node("Exp", "Exp", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);}
  | Exp MINUS Exp {$$ = new_node("Exp", "Exp", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);}
  | Exp STAR Exp {$$ = new_node("Exp", "Exp", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);}
  | Exp DIV Exp {$$ = new_node("Exp", "Exp", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);}
  | LP Exp RP {$$ = new_node("Exp", "Exp", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);}
  | MINUS Exp {$$ = new_node("Exp", "Exp", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);}
  | NOT Exp {$$ = new_node("Exp", "Exp", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);}
  | ID LP Args RP {$$ = new_node("Exp", "Exp", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);insert_node($$, $4);}
  | ID LP RP {$$ = new_node("Exp", "Exp", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);}
  | Exp DOT ID {$$ = new_node("Exp", "Exp", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);}
  | ID {$$ = new_node("Exp", "Exp", @$.first_line, 0);insert_node($$, $1);}
  | INT {$$ = new_node("Exp", "Exp", @$.first_line, 0);insert_node($$, $1);}
  | FLOAT {$$ = new_node("Exp", "Exp", @$.first_line, 0);insert_node($$, $1);}
  | Exp LB Exp RB{$$ = new_node("Exp", "Exp", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);insert_node($$, $4);}
  | Exp LB error RB 
  | Exp error
  | ID LP error RP 
  ;
Args : Exp COMMA Args {$$ = new_node("Args", "Args", @$.first_line, 0);insert_node($$, $1);insert_node($$, $2);insert_node($$, $3);}
  | Exp {$$ = new_node("Args", "Args", @$.first_line, 0);insert_node($$, $1);}
  ;
%%
void yyerror(char* msg){
  printf("Error type B at line %d: %s\n", lines, msg);
  print_flag = 0;
  error_num++;
}