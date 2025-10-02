#ifndef TARGETCODE_H
#define TARGETCODE_H
#include <stdio.h>
#include "InterCode.h"
typedef struct addr_format{
    enum {DIR, BIAS} addr_type;
    char* base;
    union 
    {
        char* str_name;
        int int_name;
    }bias;
    
}a_format;

typedef struct t_code_param{
    enum {REG, IMM_INT, IMM_FL, ADDR, NAME} param_type;
    union
    {
        char* str_name;
        union
        {
            int int_val;
            float fl_val;
        }num_val;
        
        a_format addr_name;
    }content;
}t_param;

typedef struct target_code
{
    char* op;
    t_param param1;
    t_param param2;
    t_param param3;
    struct target_code* next;
}t_code;



typedef struct var_table_node{
    char* var_name;
    char* position; 
    struct var_table_node* next;
    int tmp_index;
    int fp_bias;
}var_t_node;

//These two structure are used to record what regs have stored.
typedef struct var_node{
    char* var_name;
    struct var_node* next;
    int tmp_index;
}v_node;

typedef struct reg_table_node{
    char* reg_name;
    v_node* var_list;
    v_node* var_list_tail;
    struct reg_table_node* next;
}reg_t_node;





//generate the certain code
t_code* get_code(char* op_name, t_param p1, t_param p2, t_param p3);
//main of generating the target
void TargetGenerationMain(char* url, ic* ir_list);
//insert the content of start
void insert_start(FILE* fp);
//choose the instructions 
void instr_select(ic* ir_list);
//manage the instr_list
void insert_instr(t_code* instr);

//show the target code
void show_instr(char* url);
void show_instr_ter();

//creat the code
void code_creat_li_int(char* reg_name, int val);
void code_creat_li_float(char* reg_name, float val);
void code_creat_addi(char* reg1, char* reg2, int num);
void code_creat_addi_fl(char* reg1, char* reg2, float num);
void code_creat_lw(char* reg, a_format format);
void code_creat_sw(char* reg, a_format format);
void code_creat_jal(char* label);
void code_creat_move(char* reg1, char* reg2);
void code_creat_alg(char* op_name, char* reg_res, char* reg1, char* reg2);
void code_creat_div(char* reg_res, char* reg1, char* reg2);
void code_creat_j(char* target, int target_num);
void code_creat_label(int label_num);
void code_creat_jr();
void code_creat_judge(char* op, char* reg1, char* reg2, int label_num);
void code_creat_funcname(char* func_name);

//Get the space that the function need
int preTackle_Function(ic* FUNCTION);

//generate target codes for the inter code
void Generate_CALL(char* func_name);
void Generate_CALL_READ();
void Generate_CALL_WRITE();
void Generate_ARG(char* var_name, int tmp_num);
void Generate_ASSIGN(Tmp left, P param);
void Generate_3OP(Tmp left, char* op, P param1, P param2);
void Generate_RET(char* ret_name, int ret_index);
void Generate_IF(char* op, P p1, P p2, int label_num);
void Generate_STAR(char* op, Tmp left, P p);
void Generate_GERADDR(char* op, Tmp left, P param1, P param2);

//help tools
t_param get_REG(char* reg_name);
t_param get_IMM_INT(int num);
t_param get_IMM_FL(float num);
t_param get_ADDR(a_format format);
t_param get_STR(char* name);

//manage the var table of the inter code.
var_t_node* get_var_inter_node(char* var_name, int tmp_index, int bias);
var_t_node* find_var_inter_node(char* var_name, int tmp_index);
var_t_node* get_var_from_Param(P param);
void insert_var_inter_table(var_t_node* node);
void add_pos_node(char* var_name, int tmp_index, char* pos);
void clear_var_pos(char* var_name, int tmp_index);
void var_to_reg(char* reg, char* var_name, int tmp_index);


//manage the reg table
void insert_reg_table(reg_t_node* node);
reg_t_node* get_reg_node(char* reg_name);
reg_t_node* find_reg_node(char* reg_name);
v_node* get_reg_var_node(char* var_name, int tmp_index);
reg_t_node* find_var_in_regs(char* var_name, int tmp_index);
void add_var_for_reg(char* reg_name, char* var_name, int tmp_index);
void reg_overflow(char* reg_name);
void clear_reg_mem(char* reg_name);

#endif