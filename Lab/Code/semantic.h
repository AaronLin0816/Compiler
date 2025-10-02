#ifndef SEMANTIC_H
#define SEMANTIC_H
#include "syntax-tree.h"
#include "type.h"
#include <stdio.h>
#include <stdlib.h>

void semantic_main(ST* parser_tree);
void dfs(ST* tree_node);
//create Type
Type Type_basic(int basic_num);
Type Type_array(ST* VarDec, char* type_name);
Type Type_structure(ST* structure_node);

//tackle the nodes in ExtDef
void tackle_ExtDef(ST* ExtDef_node);
void tackle_ExtDec(ST* ExtDec_node);
void tackle_Struct(ST* Struct_node);
void tackle_Func(ST* Func_node);

//tackle the nodes in Def
void tackle_Def(ST* Def_node);
void tackle_Dec(ST* Dec, char* Def_type);

// tackle the node of return
void tackle_Return(ST* ret_node);

//tackle the nodes in Exp
E_type* tackle_Exp(ST* Exp_node);
E_type* tackle_Assign(ST* Assign_exp);
E_type* tackle_Logic(ST* Logic_exp);
E_type* tackle_Althm(ST* Al_exp);
E_type* tackle_Invoke(ST* Invoke_exp);
E_type* tackle_Strct(ST* Strct_exp);
E_type* tackle_base(ST* base_exp);
E_type* tackle_Array(ST* array_exp);

//get the size of var
int get_struct_size(Type strc_type);
int get_array_size(char* type_name, Type array_type);


#endif