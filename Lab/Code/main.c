#include <stdio.h>
#include <stdlib.h>
#include "syntax-tree.h"
#include "type.h"
#include "semantic.h"
#include "InterCode.h"
#include "InterCode.h"
#include "TargetCode.h"

extern FILE* yyin;
extern int yyparse();
extern void yyrestart();
ST* parser_tree;
//table for vars
T_node* symble_table = NULL;
T_node* symble_table_tail = NULL;
//table for function
F_node* func_table = NULL;
F_node* func_table_tail = NULL;
//table for defined structure
S_node* struc_table = NULL;
S_node* struc_table_tail = NULL;
//table for array
A_node* array_table = NULL;
A_node* array_table_tail = NULL;

int id_structure = 0;
int print_flag = 1;

F_node* currFunction = NULL;

ic* ir_list = NULL;
ic* ir_list_tail = NULL;

t_code* instr_list = NULL;
t_code* instr_list_tail = NULL;

var_t_node* var_inter_table = NULL;
var_t_node* var_inter_table_tail = NULL;

reg_t_node* reg_table = NULL;
reg_t_node* reg_table_tail = NULL;

int t_count = 1;
int label_count = 1;

int main(int argc, char** argv) {
    if (argc <= 1) { /* just read stdin */
        return 1;
    }
    FILE *f = fopen(argv[1], "r");
    if (!f){
        perror(argv[1]);
        return 1;
    }
    yyrestart(f);
    yyparse();
    
    // if (print_flag == 1){
    //     print_tree(parser_tree, 0);
    // }
    initial_structure();
    initial_func();
    semantic_main(parser_tree);
    //show_symble_table();
    //show_func_table();
    //show_array_table();
    //show_structure_table();
    check_func_table();
    char* ir_out = "out.ir";
    IRGeneration_main(parser_tree, ir_out);
    TargetGenerationMain(argv[2], ir_list);
    return 0;
}

