#ifndef INTERCODE_H
#define INTERCODE_H

#include "syntax-tree.h"
#include "type.h"

typedef struct Temp{
    char* name;
    int num;
}Tmp;


typedef struct param{
    enum {ID, INT, FL, NTYPE, T} kind;
    union
    {
        char* id;
        int val_i;
        float val_f;
        Tmp t;
    }val;
}P;

//遇上IF不换行
typedef struct IC_node{
    //要考虑param的type是否为NTYPE
    //要考虑是否有other_type
    int other_type;
    //表示需要几个temp_info
    int info_count;
    Tmp left;
    P param1;
    P param2;
    char* op;
    struct IC_node* next;
    char* info;
    Tmp temp_info1;
    Tmp temp_info2;
    Tmp temp_info3;
    //used in lab5
    int blk_start;
    int blk_end;
}ic;

typedef struct Arg_List_node{
    Tmp content;
    struct Arg_List_node* next;
}Arg_node;

//function of dfs
void dfs_ir(ST* parser_tree);
void IRGeneration_main(ST* parser_tree, char* url);

//get temp
Tmp get_t(char* name, int n);

//API related to the ir list
void insert_ic(ic* node);


//Translate Exp
void Translate_Exp(ST* Exp, Tmp place);
void Translate_Exp_Base(ST* Exp, Tmp place);
void Translate_Exp_Assign(ST* Exp, Tmp place);
void Translate_Exp_Algorithm(ST* Exp, Tmp place, Tmp t1, Tmp t2);
void Translate_Exp_Array(ST* Exp, Tmp place);
void Translate_Exp_Struct(ST* Exp, Tmp place);
void Translate_Exp_Minus(ST* Exp, Tmp place);
void Translate_Exp_Func(ST* Exp, Tmp place);

int Exp_isArray(ST* Exp);
int Exp_isStructure(ST* Exp);

S_node* get_struct_type(ST* Exp, Tmp place);
void tackle_struct_base(char* var_name, Tmp base);

//Translate args when invoking
Arg_node* Translate_Args(ST* Args, Arg_node* arg_list);

//Translate FuncDec
void Translate_FuncDec(ST* FuncDec);

//Translate CompSt
void Translate_CompSt(ST* CompSt);

//Translate Condition
void Translate_Cond(ST* Exp, Tmp label_true, Tmp label_false);
void Translate_Cond_Relop(ST* Exp, Tmp label_true, Tmp label_false);
void Translate_Cond_And(ST* Exp, Tmp label_true, Tmp label_false);
void Translate_Cond_Or(ST* Exp, Tmp label_true, Tmp label_false);
void Translate_Cond_Not(ST* Exp, Tmp label_true, Tmp label_false);
void Translate_Cond_Other(ST* Exp, Tmp label_true, Tmp label_false);


//Translate Stmt
void Translate_Stmt(ST* Stmt);
void Translate_Stmt_Return(ST* Stmt);
void Translate_Stmt_If(ST* Stmt);
void Translate_Stmt_While(ST* Stmt);

//tools
ST* getDown(ST* node, int down_count, int next_count);
void creat_IF_GOTO(char* op, P param1, P param2, Tmp flag);
void creat_GOTO(Tmp flag);
void creat_LABEL(Tmp label);
void creat_READ(Tmp t);
void creat_CALL(Tmp place, char* name);
void creat_ASSIGN(Tmp left, P p);
void creat_2PARAM(Tmp left, char* op, P p1, P p2);
void creat_WRITE(Tmp arg);
void creat_ARG(Tmp arg);
void creat_FUNCTION(char* func_name);
void creat_PARAM(char* param_name);
void creat_ADDR(P base, P bias, Tmp left);
void creat_CG_ADDR(Tmp left, P addr);
void creat_AS_ADDR(Tmp left, P addr);
void creat_STAR_LEFT(Tmp left, P addr);
void creat_STAR_RIGHT(Tmp left, P addr);
void creat_STAR_ALL(Tmp left_addr, P addr);
void creat_DEC(int size, Tmp t);
int is_addr(ST* Exp);

void print_ir(ic* ic_head, char* url);
void print_Param(FILE* fp, int enter, P p);
void print_left(FILE* fp, Tmp left);
void print_addr(FILE* fp, Tmp left, P base, P bias);
void print_getaddr(FILE* fp, Tmp left, P addr, char* dir);
void print_cgaddr(FILE* fp, Tmp left, P addr);
void print_asaddr(FILE* fp, Tmp left, P addr);
#endif

