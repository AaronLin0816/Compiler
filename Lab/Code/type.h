#ifndef TYPE_H
#define TYPE_H
#include <stdio.h>
#include <stdlib.h>
#include "syntax-tree.h"
typedef struct Type_* Type;
typedef struct FieldList_* FieldList;


typedef struct Type_{
    enum {BASIC, ARRAY, STRUCTURE} kind;
    union 
    {
        int basic;//int: 1, float: 2
        struct 
        {
            Type elem;
            int size;
        }array;
        FieldList structure;
    }u;
    
}type;

typedef struct FieldList_{
    char* name;
    char* type_name;
    int dims;
    Type type;
    FieldList tail;
}Field;

typedef struct table_node
{
    char* name;
    char* type;
    int defined;
    int first_line;
    struct table_node* next;
}T_node;

typedef struct structure_node
{
    char* name;
    Type type;
    int line;
    struct structure_node* next;
    int size;
    
}S_node;

typedef struct param_node{
    char* name;
    char* type;
    struct param_node* next;
    int dims;
}P_node;

typedef struct func_node
{
    char* name;
    char* ret_type;
    int first_line;
    int def_flag;
    P_node* param_head;
    struct func_node* next;
    
}F_node;

typedef struct Array_node{
    char* name;
    char* Elem_Type;
    int line;
    Type type;
    int dims;
    int def;
    struct Array_node* next;
}A_node;

typedef struct Exp_type
{
    int dims;
    char* type_name;
    int val_def;
    int left;
}E_type;




void insert_func(char* name, int def_flag, int first_line, char* ret_type, P_node* param_head);
void insert_structure(char* name, Type t, int line, int size);
void insert_var(char* name, char* t, int line, int def_flag);
void insert_array(char* name, char* Elem_Type, Type type, int dims, int line, int def);

T_node* get_symble_node(char* name);
F_node* get_func_node(char* name);
S_node* get_structure(char* name);
S_node* get_structure_byField(char* field_name);
A_node* get_array_node(char* name);
P_node* get_param_node(char* name, P_node* head);

void initial_structure();
void initial_func();

ST* getDownTarget(ST* node, int times, int next_times);

int redefined_var(char* name);
int redefined_func(char* name);

char* getVarDecName(ST* VarDec);
char* getTypeFromSpe(ST* Specifier);
int getVarDecDms(ST* VarDec);

int cmpP_node(P_node* p1, P_node* p2);

void check_func_table();

void show_Param(P_node* head);
void show_symble_table();
void show_func_table();
void show_structure_table();
void show_array_table();

#endif