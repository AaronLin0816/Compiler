#include "TargetCode.h"

extern t_code* instr_list;
extern t_code* instr_list_tail;

extern var_t_node* var_inter_table;
extern var_t_node* var_inter_table_tail;

extern reg_t_node* reg_table;
extern reg_t_node* reg_table_tail
;
//define the operation name
#define addi "addi"
#define add "add"
#define sub "sub"
#define mul "mul"
#define div "div"
#define sw "sw"
#define lw "lw"
#define move "move"
#define jal "jal"
#define li "li"
#define j "j"
#define jr "jr"

//define the register name
#define sp "$sp"
#define ra "$ra"
#define s8 "$s8"
#define v0 "$v0"
#define t0 "$t0"
#define t1 "$t1"
#define t2 "$t2"
#define a0 "$a0"


void TargetGenerationMain(char* url, ic* ir_list){
    instr_select(ir_list);
    show_instr(url);
}

void insert_start(FILE* fp){
    char* head_content = ".data\n\
_prompt: .asciiz \"Enter an integer:\"\n_ret: .asciiz \"\\n\"\n\
.globl main\n\
.text\n";
    char* read_content = "read:\n\
  li $v0, 4\n\
  la $a0, _prompt\n\
  syscall\n\
  li $v0, 5\n\
  syscall\n\
  jr $ra\n";
    char* write_content = "write:\n\
  li $v0, 1\n\
  syscall\n\
  li $v0, 4\n\
  la $a0, _ret\n\
  syscall\n\
  move $v0, $0\n\
  jr $ra\n";
    fprintf(fp, "%s", head_content);
    fprintf(fp, "\n");
    fprintf(fp, "%s", read_content);
    fprintf(fp, "\n");
    fprintf(fp, "%s", write_content);
    fprintf(fp, "\n");
}

void insert_instr(t_code* instr){
    if (instr_list == NULL){
        instr_list = instr;
        instr_list_tail = instr;
    }
    else{
        instr_list_tail->next = instr;
        instr_list_tail = instr;
    }
}

t_code* get_code(char* op_name, t_param p1, t_param p2, t_param p3){
    t_code* code = (t_code*)malloc(sizeof(t_code));
    code->op = op_name;
    code->next = NULL;
    code->param1 = p1;
    code->param2 = p2;
    code->param3 = p3;
    return code;
}

t_param get_REG(char* reg_name){
    t_param p;
    p.param_type = REG;
    p.content.str_name = reg_name;
    return p;
}

t_param get_IMM_INT(int num){
    t_param p;
    p.param_type = IMM_INT;
    p.content.num_val.int_val = num;
    return p;
}

t_param get_IMM_FL(float num){
    t_param p;
    p.param_type = IMM_FL;
    p.content.num_val.fl_val = num;
    return p;
}

t_param get_ADDR(a_format format){
    t_param p;
    p.param_type = ADDR;
    p.content.addr_name = format;
    return p;
}

t_param get_STR(char* name){
    t_param p;
    p.param_type = NAME;
    p.content.str_name = name;
    return p;
}

void code_creat_li_int(char* reg_name, int val){
    t_code* code = get_code(li, get_REG(reg_name), get_IMM_INT(val), get_IMM_INT(-1));
    insert_instr(code);
}

void code_creat_li_float(char* reg_name, float val){
    t_code* code = get_code(li, get_REG(reg_name), get_IMM_FL(val), get_IMM_INT(-1));
    insert_instr(code);
}

void code_creat_addi(char* reg1, char* reg2, int num){
    t_code* code = get_code(addi, get_REG(reg1), get_REG(reg2), get_IMM_INT(num));
    insert_instr(code);
}

void code_creat_addi_fl(char* reg1, char* reg2, float num){
    t_code* code = get_code(addi, get_REG(reg1), get_REG(reg2), get_IMM_FL(num));
    insert_instr(code);
}

void code_creat_lw(char* reg, a_format format){
    t_code* code = get_code(lw, get_REG(reg), get_ADDR(format), get_IMM_INT(-1));
    insert_instr(code);
}

void code_creat_jal(char* label){
    t_code* code = get_code(jal, get_STR(label), get_IMM_INT(-1), get_IMM_INT(-1));
    insert_instr(code);
}

void code_creat_sw(char* reg, a_format format){
    t_code* code = get_code(sw, get_REG(reg), get_ADDR(format), get_IMM_INT(-1));
    insert_instr(code);
}

void code_creat_move(char* reg1, char* reg2){
    t_code* code = get_code(move, get_REG(reg1), get_REG(reg2), get_IMM_INT(-1));
    insert_instr(code);
}

void code_creat_alg(char* op_name, char* reg_res, char* reg1, char* reg2){
    t_code* code = get_code(op_name, get_REG(reg_res), get_REG(reg1), get_REG(reg2));
    insert_instr(code);
}

void code_creat_div(char* reg_res, char* reg1, char* reg2){
    t_code* code_div = get_code(div, get_REG(reg1), get_REG(reg2), get_IMM_INT(-1));
    insert_instr(code_div);
    t_code* mflo = get_code("mflo", get_REG(reg_res), get_IMM_INT(-1), get_IMM_INT(-1));
    insert_instr(mflo);
}

void code_creat_j(char* target, int target_num){
    t_code* code = get_code(j, get_STR(target), get_IMM_INT(target_num), get_IMM_INT(-1));
    insert_instr(code);
}

void code_creat_label(int label_num){
    t_code* code = get_code("label", get_IMM_INT(label_num), get_IMM_INT(-1), get_IMM_INT(-1));
    insert_instr(code);
}

void code_creat_jr(){
    t_code* code = get_code(jr, get_REG(ra), get_IMM_INT(-1), get_IMM_INT(-1));
    insert_instr(code);
}

void code_creat_judge(char* op, char* reg1, char* reg2, int label_num){
    t_code* code = get_code(op, get_REG(reg1), get_REG(reg2), get_IMM_INT(label_num));
    insert_instr(code);
}

void code_creat_funcname(char* func_name){
    t_code* code = get_code(func_name, get_IMM_INT(-1), get_IMM_INT(-1), get_IMM_INT(-1));
    insert_instr(code);
}

int preTackle_Function(ic* FUNCTION){
    ic* curr = FUNCTION->next;
    //the first on under fp is ra, so start with 4.
    //the function needs to return fp_bias - 4
    int fp_bias;
    if (strcmp(FUNCTION->op, "main") == 0){
        fp_bias = 0;
    }
    else{
        fp_bias = 8;
    }
    while(curr != NULL){
        if (curr->other_type == 1){
            if (strcmp(curr->info, "FUNCTION") == 0){
                break;
            }
            if (strcmp(curr->info, "PARAM") == 0){
                int count = 0;
                while(curr != NULL && (curr->other_type == 1 && strcmp(curr->info, "PARAM") == 0)){
                    char* param_name = curr->temp_info1.name;
                    int param_tmp_num = curr->temp_info1.num;
                    var_t_node* var = get_var_inter_node(param_name, param_tmp_num, count * 4);
                    insert_var_inter_table(var);
                    count++;
                    curr = curr->next;
                }
            }
            else if (strcmp(curr->info, "READ") == 0){
                if (find_var_inter_node(curr->temp_info1.name, curr->temp_info1.num) == NULL){
                    fp_bias += 4;
                    var_t_node* var = get_var_inter_node(curr->temp_info1.name, curr->temp_info1.num, -fp_bias);
                    insert_var_inter_table(var);
                }
                curr = curr->next;
            }
            else if (strcmp(curr->info, "DEC") == 0){
                char* var_name = curr->left.name;
                fp_bias += curr->left.num;
                var_t_node* var = get_var_inter_node(var_name, -1, -fp_bias);
                insert_var_inter_table(var);
                curr = curr->next;
            }
            else if (strcmp(curr->info, "CALL") == 0 || strcmp(curr->info, "&") == 0 || strcmp(curr->info, "*") == 0){
                if (find_var_inter_node(curr->left.name, curr->left.num) == NULL){
                    fp_bias += 4;
                    var_t_node* var = get_var_inter_node(curr->left.name, curr->left.num, -fp_bias);
                    insert_var_inter_table(var);
                }
                curr = curr->next;
            }
            else{
                curr = curr->next;
            }
        }
        else{
            char* left_name = curr->left.name;
            int left_num = curr->left.num;
            if (find_var_inter_node(left_name, left_num) == NULL){
                fp_bias += 4;
                var_t_node* var = get_var_inter_node(left_name, left_num, -fp_bias);
                insert_var_inter_table(var);
            }
            curr = curr->next;
        }
    }
    if (strcmp(FUNCTION->op, "main") == 0){
        return fp_bias;
    }
    else{
        return fp_bias - 8;
    }
}

void Generate_CALL(char* func_name){
    a_format format;
    format.addr_type = BIAS;format.base = sp;format.bias.int_name = 0;
    code_creat_addi(sp, sp, -4);
    code_creat_sw(ra, format);
    code_creat_addi(sp, sp, -4);
    code_creat_sw(s8, format);
    code_creat_jal(func_name);
    code_creat_addi(sp, s8, -8);
    code_creat_lw(s8, format);
    code_creat_addi(sp, sp, 4);
    code_creat_lw(ra, format);
    code_creat_addi(sp, sp, 4);
}

void Generate_CALL_READ(){
    a_format format;
    format.addr_type = BIAS;format.base = sp;format.bias.int_name = 0;
    code_creat_addi(sp, sp, -4);
    code_creat_sw(ra, format);
    code_creat_addi(sp, sp, -4);
    code_creat_sw(s8, format);
    code_creat_jal("read");
    code_creat_lw(s8, format);
    code_creat_addi(sp, sp, 4);
    code_creat_lw(ra, format);
    code_creat_addi(sp, sp, 4);
}

void Generate_CALL_WRITE(){
    a_format format;
    format.addr_type = BIAS;format.base = sp;format.bias.int_name = 0;
    code_creat_addi(sp, sp, -4);
    code_creat_sw(ra, format);
    code_creat_addi(sp, sp, -4);
    code_creat_sw(s8, format);
    code_creat_jal("write");
    code_creat_lw(s8, format);
    code_creat_addi(sp, sp, 4);
    code_creat_lw(ra, format);
    code_creat_addi(sp, sp, 4);
}

void Generate_ARG(char* var_name, int tmp_num){
    code_creat_addi(sp, sp, -4);
    a_format format;format.addr_type = BIAS;format.base = sp;format.bias.int_name = 0;
    reg_t_node* reg_node = find_var_in_regs(var_name, tmp_num);
    if (reg_node != NULL){
        code_creat_sw(reg_node->reg_name, format);
    }
    else{
        var_to_reg(t0, var_name, tmp_num);
        a_format arg_format;arg_format.addr_type = BIAS;arg_format.base = s8;
        arg_format.bias.int_name = find_var_inter_node(var_name, tmp_num)->fp_bias;
        code_creat_lw(t0, arg_format);
        code_creat_sw(t0, format);
        clear_var_pos(var_name, tmp_num);
        clear_reg_mem(t0);
    }

}

void Generate_RET(char* ret_name, int ret_index){
    reg_t_node* ret_reg = find_var_in_regs(ret_name, ret_index);
    if (ret_reg != NULL){
        code_creat_move(v0, ret_reg->reg_name);
    }
    else{
        var_to_reg(t0, ret_name, ret_index);
        a_format format;format.addr_type = BIAS;format.base = s8;
        format.bias.int_name = find_var_inter_node(ret_name, ret_index)->fp_bias;
        code_creat_lw(t0, format);
        code_creat_move(v0, t0);
        clear_reg_mem(t0);
        clear_var_pos(ret_name, ret_index);
    }
    code_creat_jr();
}

void Generate_ASSIGN(Tmp left, P param){
    char* name = left.name;
    int num = left.num;
    var_t_node* var = find_var_inter_node(name, num);
    var_to_reg(t1, name, num);
    if (param.kind == INT || param.kind == FL){
        if (param.kind == INT){
            code_creat_li_int(t1, param.val.val_i);
        }
        else{
            code_creat_li_float(t1, param.val.val_f);
        }
    }
    else{
        char* param_name;
        int param_num;
        if (param.kind == ID){
            param_name = param.val.id;
            param_num = -1;
        }
        else{
            param_name = "t";
            param_num = param.val.t.num;
        }
        reg_t_node* param_reg = find_var_in_regs(param_name, param_num);
        if (param_reg == NULL || strcmp(param_reg->reg_name, t1) == 0){
            var_t_node* param_var = find_var_inter_node(param_name, param_num);
            a_format format;format.addr_type = BIAS;format.base = s8;format.bias.int_name = param_var->fp_bias;
            code_creat_lw(t1, format);
        }
        else{
            code_creat_move(t1, param_reg->reg_name);
        }
    }
    reg_overflow(t1);
}

void Generate_3OP(Tmp left, char* op, P param1, P param2){
    var_to_reg(t0, left.name, left.num);
    if (param1.kind == INT || param1.kind == FL){
        if (param1.kind == INT){
            code_creat_li_int(t1, param1.val.val_i);
        }
        else{
            code_creat_li_float(t1, param1.val.val_f);
        }
    }
    else{
        var_t_node* p1 = get_var_from_Param(param1);
        var_to_reg(t1, p1->var_name, p1->tmp_index);
        a_format format;format.addr_type = BIAS;format.base = s8;format.bias.int_name = find_var_inter_node(p1->var_name, p1->tmp_index)->fp_bias;
        code_creat_lw(t1, format);
    }
    if (param2.kind == INT || param2.kind == FL){
        if (strcmp(op, "+") == 0 || strcmp(op, "-") == 0){
            if (param2.kind == INT){
                int num = param2.val.val_i;
                if (strcmp(op, "+") == 0 ){
                    code_creat_addi(t0, t1, num);
                }
                else{
                    code_creat_addi(t0, t1, -num);
                }
            }
            else{
                float num = param2.val.val_f;
                if (strcmp(op, "+") == 0 ){
                    code_creat_addi(t0, t1, num);
                }
                else{
                    code_creat_addi(t0, t1, -num);
                }
            }
        }
        else{
            if (param2.kind == INT){
                code_creat_li_int(t2, param2.val.val_i);
            }
            else{
                code_creat_li_float(t2, param2.val.val_f);
            }
            if (strcmp(op, "*") == 0){
                code_creat_alg(mul, t0, t1, t2);
            }
            else{
                code_creat_div(t0, t1, t2);
            }
            
        }
    }
    else{
        var_t_node* p2 = get_var_from_Param(param2);
        var_to_reg(t2, p2->var_name, p2->tmp_index);
        a_format format;format.addr_type=BIAS;format.base = s8;format.bias.int_name = find_var_inter_node(p2->var_name, p2->tmp_index)->fp_bias;
        code_creat_lw(t2, format);
        if (strcmp(op, "+") == 0){
            code_creat_alg(add, t0, t1, t2);
        }
        else if (strcmp(op, "-") == 0){
            code_creat_alg(sub, t0, t1, t2);
        }
        else if (strcmp(op, "*") == 0){
            code_creat_alg(mul, t0, t1, t2);
        }
        else{
            code_creat_div(t0, t1, t2);
        }
    }
    reg_overflow(t0);
    clear_reg_mem(t1);
    clear_reg_mem(t2);
}

void Generate_IF(char* op, P p1, P p2, int label_num){
    char* p1_name;
    char* p2_name;
    int p1_num, p2_num;
    int p1_flag = 0, p2_flag = 0;
    if (p1.kind == T){
        p1_name = "t";
        p1_num = p1.val.t.num;
    }
    else if (p1.kind == ID){
        p1_name = p1.val.id;
        p1_num = -1;
    }
    else if(p1.kind == INT || p1.kind == FL){
        p1_flag = 1;
        if (p1.kind == INT){
            code_creat_li_int(t1, p1.val.val_i);
        }
        else{
            code_creat_li_float(t1, p1.val.val_f);
        }
    }

    if (p1_flag != 1){
        var_to_reg(t1, p1_name, p1_num);
        a_format format;format.addr_type = BIAS;format.base = s8;format.bias.int_name = find_var_inter_node(p1_name, p1_num)->fp_bias;
        code_creat_lw(t1, format);
    }

    if (p2.kind == T){
        p2_name = "t";
        p2_num = p2.val.t.num;
    }
    else if (p2.kind == ID){
        p2_name = p2.val.id;
        p2_num = -1;
    }
    else if(p2.kind == INT || p2.kind == FL){
        p2_flag = 1;
        if (p2.kind == INT){
            code_creat_li_int(t2, p2.val.val_i);
        }
        else{
            code_creat_li_float(t2, p2.val.val_f);
        }
    }

    if (p2_flag != 1){
        var_to_reg(t2, p2_name, p2_num);
        a_format format;format.addr_type = BIAS;format.base = s8;format.bias.int_name = find_var_inter_node(p2_name, p2_num)->fp_bias;
        code_creat_lw(t2, format);
    }

    if (strcmp(op, "==") == 0){
        code_creat_judge("beq", t1, t2, label_num);
    }
    else if (strcmp(op, "!=") == 0){
        code_creat_judge("bne", t1, t2, label_num);
    }
    else if (strcmp(op, ">") == 0){
        code_creat_judge("bgt", t1, t2, label_num);
    }
    else if (strcmp(op, "<") == 0){
        code_creat_judge("blt", t1, t2, label_num);
    }
    else if (strcmp(op, ">=") == 0){
        code_creat_judge("bge", t1, t2, label_num);
    }
    else if (strcmp(op, "<=") == 0){
        code_creat_judge("ble", t1, t2, label_num);
    }
    clear_reg_mem(t1);
    clear_reg_mem(t2);
}

void Generate_STAR(char* op, Tmp left, P p){
    var_to_reg(t0, left.name, left.num);   
    char* p_name;
    int p_num;
    a_format format_val_t1;format_val_t1.addr_type = BIAS;format_val_t1.base = s8;
    if (p.kind == T){
        p_name = "t";
        p_num = p.val.t.num;
        format_val_t1.bias.int_name = find_var_inter_node(p_name, p_num)->fp_bias;
        var_to_reg(t1, p_name, p_num);
        code_creat_lw(t1, format_val_t1);
    }
    else if (p.kind == ID){
        p_name = p.val.id;
        p_num = -1;
        format_val_t1.bias.int_name = find_var_inter_node(p_name, p_num)->fp_bias;
        var_to_reg(t1, p_name, p_num);
        code_creat_lw(t1, format_val_t1);
    }
    else{
        if (p.kind == INT){
            code_creat_li_int(t1, p.val.val_i);
        }
        else{
            code_creat_li_float(t1, p.val.val_f);
        }
    }
    a_format format_t0;format_t0.addr_type = BIAS;format_t0.base = t0;format_t0.bias.int_name = 0;
    a_format format_t1;format_t1.addr_type = BIAS;format_t1.base = t1;format_t1.bias.int_name = 0;
    if (strcmp(op, "l") == 0){
        a_format format_val;format_val.addr_type = BIAS;format_val.base = s8;format_val.bias.int_name = find_var_inter_node(left.name, left.num)->fp_bias;
        code_creat_lw(t0, format_val);
        code_creat_sw(t1, format_t0);
        clear_reg_mem(t0);
        clear_reg_mem(t1);
    }
    else if (strcmp(op, "r") == 0){
        code_creat_lw(t0, format_t1);
        reg_overflow(t0);
        clear_reg_mem(t1);
    }
    else{
        code_creat_lw(t2, format_t1);
        code_creat_sw(t2, format_t0);
        clear_reg_mem(t0);
        clear_reg_mem(t1);
        clear_reg_mem(t2);
    }
}

void Generate_GERADDR(char* op, Tmp left, P param1, P param2){
    char* addr_name1;
    char* addr_name2;
    int addr_tmp1, addr_tmp2;
    var_to_reg(t0, left.name, left.num);
    if (param1.kind == T){
        addr_name1 = "t";
        addr_tmp1 = param1.val.t.num;
    }
    else if (param1.kind == ID){
        addr_name1 = param1.val.id;
        addr_tmp1 = -1;
    }
    int fp_bias = find_var_inter_node(addr_name1, addr_tmp1)->fp_bias;
    if (strcmp(op, "r+") == 0){
        code_creat_addi(t2, s8, fp_bias);
        a_format format_t1;format_t1.addr_type = BIAS;format_t1.base = s8;
        if (param2.kind == T){
            addr_name2 = "t";
            addr_tmp2 = param2.val.t.num;
            var_to_reg(t1, addr_name2, addr_tmp2);
            format_t1.bias.int_name = find_var_inter_node(addr_name2, addr_tmp2)->fp_bias;
            code_creat_lw(t1, format_t1);
        }
        else if (param2.kind == ID){
            addr_name2 = param2.val.id;
            addr_tmp2 = -1;
            var_to_reg(t1, addr_name2, addr_tmp2);
            format_t1.bias.int_name = find_var_inter_node(addr_name2, addr_tmp2)->fp_bias;
            code_creat_lw(t1, format_t1);
        }
        else{
            if (param2.kind == INT){
                code_creat_li_int(t1, param2.val.val_i);
            }
            else{
                code_creat_li_float(t1, param2.val.val_f);
            }
        }
        code_creat_alg("add", t0, t1, t2);
        reg_overflow(t0);
        clear_reg_mem(t1);
        clear_reg_mem(t2);
    }
    else if (strcmp(op, "r") == 0){
        code_creat_addi(t0, s8, fp_bias);
        reg_overflow(t0);
    }
}

var_t_node* get_var_from_Param(P param){
    if (param.kind == T){
        return find_var_inter_node("t", param.val.t.num);
    }
    else{
        return find_var_inter_node(param.val.id, -1);
    }
}

reg_t_node* find_var_in_regs(char* var_name, int tmp_index){
    reg_t_node* curr_reg = reg_table;
    while(curr_reg != NULL){
        v_node* curr = curr_reg->var_list;
        while(curr != NULL){
            if (curr->tmp_index == tmp_index && strcmp(var_name, curr->var_name) == 0){
                return curr_reg;
            }
            curr = curr->next;
        }
        curr_reg = curr_reg->next;
    }
    return NULL;
}

var_t_node* get_var_inter_node(char* var_name, int tmp_index, int bias){
    var_t_node* node = (var_t_node*)malloc(sizeof(var_t_node));
    node->next = NULL;
    node->position = NULL;
    node->tmp_index = tmp_index;
    node->var_name = var_name;
    node->fp_bias = bias;
    return node;
}

var_t_node* find_var_inter_node(char* var_name, int tmp_index){
    var_t_node* node = var_inter_table;
    while(node != NULL){
        if (node->tmp_index == tmp_index && strcmp(var_name, node->var_name) == 0){
            return node;
        }
        node = node->next;
    }
    return NULL;
}

void insert_var_inter_table(var_t_node* node){
    if (var_inter_table == NULL){
        var_inter_table = node;
        var_inter_table_tail = node;
    }
    else{
        var_inter_table_tail->next = node;
        var_inter_table_tail = node;
    }
}

void add_pos_node(char* var_name, int tmp_index, char* pos){
    var_t_node* node = find_var_inter_node(var_name, tmp_index);
    if (node == NULL){
        printf("Can't find the var named %s, num %d\n", var_name, tmp_index);
        return;
    }
    node->position = pos;
}

void clear_var_pos(char* var_name, int tmp_index){
    var_t_node* node = find_var_inter_node(var_name, tmp_index);
    if (node == NULL){
        printf("Can't find the var named %s, num %d\n", var_name, tmp_index);
        return;
    }
    node->position = NULL;
}

reg_t_node* get_reg_node(char* reg_name){
    reg_t_node* reg_node = (reg_t_node*)malloc(sizeof(reg_t_node));
    reg_node->next = NULL;
    reg_node->reg_name = reg_name;
    reg_node->var_list = NULL;
    reg_node->var_list_tail = NULL;
    return reg_node;
}

void insert_reg_table(reg_t_node* node){
    if (reg_table == NULL){
        reg_table = node;
        reg_table_tail = node;
    }
    else{
        reg_table_tail->next = node;
        reg_table_tail = node;
    }
}

void init_reg_table(){
    reg_t_node* node_0 = get_reg_node(t0);
    insert_reg_table(node_0);
    reg_t_node* node_1 = get_reg_node(t1);
    insert_reg_table(node_1);
    reg_t_node* node_2 = get_reg_node(t2);
    insert_reg_table(node_2);
}

reg_t_node* find_reg_node(char* reg_name){
    reg_t_node* curr = reg_table;
    while(curr != NULL){
        if (strcmp(curr->reg_name, reg_name) == 0){
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

v_node* get_reg_var_node(char* var_name, int tmp_index){
    v_node* node = (v_node*)malloc(sizeof(v_node));
    node->next = NULL;
    node->tmp_index = tmp_index;
    node->var_name = var_name;
    return node;
}

void add_var_for_reg(char* reg_name, char* var_name, int tmp_index){
    v_node* v = get_reg_var_node(var_name, tmp_index);
    reg_t_node* reg_node = find_reg_node(reg_name);
    reg_node->var_list = v;
}

void reg_overflow(char* reg_name){
    reg_t_node* reg_node = find_reg_node(reg_name);
    v_node* curr = reg_node->var_list;
    while(curr != NULL){
        var_t_node* node = find_var_inter_node(curr->var_name, curr->tmp_index);
        a_format fp_addr;fp_addr.addr_type = BIAS;fp_addr.base = s8;fp_addr.bias.int_name = node->fp_bias;
        code_creat_sw(reg_name, fp_addr);
        curr = curr->next;
    }
}

void clear_reg_mem(char* reg_name){
    reg_t_node* reg_node = find_reg_node(reg_name);
    reg_node->var_list = NULL;
    reg_node->var_list_tail = NULL;
}

void var_to_reg(char* reg, char* var_name, int tmp_index){
    clear_var_pos(var_name, tmp_index);
    add_var_for_reg(reg, var_name, tmp_index);
    add_pos_node(var_name, tmp_index, reg);
}

void instr_select(ic* ir_list){
    ic* curr = ir_list;
    init_reg_table();
    int curr_sp_bias = 0;
    while(curr != NULL){
        if (curr->other_type == 0){
            if (curr->param2.kind == NTYPE){
                Generate_ASSIGN(curr->left, curr->param1);
            }
            else{
                Generate_3OP(curr->left, curr->op, curr->param1, curr->param2);
            }
        }
        else{
            char* info = curr->info;
            if (strcmp(info, "GOTO") == 0){
                code_creat_j(curr->temp_info1.name, curr->temp_info1.num);
            }
            else if (strcmp(info, "IF") == 0){
                Generate_IF(curr->op, curr->param1, curr->param2, curr->next->temp_info1.num);
                curr = curr->next;
            }
            else if (strcmp(info, "LABEL") == 0){
                code_creat_label(curr->temp_info1.num);
            }
            else if (strcmp(info, "FUNCTION") == 0){
                code_creat_funcname(curr->op);
                curr_sp_bias = preTackle_Function(curr);
                if (strcmp(curr->op, "main") == 0){
                    code_creat_move(s8, sp);
                    clear_reg_mem(t0);
                    clear_reg_mem(t1);
                    clear_reg_mem(t2);
                    var_t_node* curr_var = var_inter_table;
                    while(curr_var != NULL){
                        curr_var->position = NULL;
                        curr_var = curr_var->next;
                    }
                }
                else{
                    code_creat_addi(s8, sp, 8);
                }
                code_creat_addi(sp, sp, -curr_sp_bias);
                
            }
            else if (strcmp(info, "RETURN") == 0){
                Generate_RET(curr->temp_info1.name, curr->temp_info1.num);
            }
            else if (strcmp(info, "ARG") == 0){
                Generate_ARG(curr->temp_info1.name, curr->temp_info1.num);
            }
            else if (strcmp(info, "CALL") == 0){
                clear_reg_mem(t0);
                clear_reg_mem(t1);
                clear_reg_mem(t2);
                Generate_CALL(curr->op);
                var_to_reg(t1, curr->left.name, curr->left.num);
                code_creat_move(t1, v0);
                reg_overflow(t1);
            }   
            else if (strcmp(info, "READ") == 0){
                clear_reg_mem(t0);
                clear_reg_mem(t1);
                clear_reg_mem(t2);
                Generate_CALL_READ();
                var_to_reg(t2, curr->temp_info1.name, curr->temp_info1.num);
                code_creat_move(t2, v0);
                reg_overflow(t2);
            }
            else if (strcmp(info, "WRITE") == 0){
                reg_t_node* reg_node = find_var_in_regs(curr->temp_info1.name, curr->temp_info1.num);
                if (reg_node != NULL){
                    code_creat_move(a0, reg_node->reg_name);
                }
                else{
                    var_to_reg(t2, curr->temp_info1.name, curr->temp_info1.num);
                    a_format format;format.addr_type = BIAS;format.base = s8;format.bias.int_name = find_var_inter_node(curr->temp_info1.name, curr->temp_info1.num)->fp_bias;
                    code_creat_lw(t2, format);
                    code_creat_move(a0, t2);
                }
                clear_reg_mem(t0);
                clear_reg_mem(t1);
                clear_reg_mem(t2);
                Generate_CALL_WRITE();
                code_creat_move(v0, "$0");
            }
            else if (strcmp(info, "&") == 0){
                Generate_GERADDR(curr->op, curr->left, curr->param1, curr->param2);
            }
            else if (strcmp(info, "*") == 0){
                Generate_STAR(curr->op, curr->left, curr->param1);
            }
        }
        curr = curr->next;
    }
}

void show_instr(char* url){
    FILE* fp = fopen(url, "w");
    insert_start(fp);
    t_code* curr = instr_list;
    while(curr != NULL){
        char* op_name = curr->op;
        if (strcmp(op_name, "label") == 0){
            fprintf(fp, "label%d:\n", curr->param1.content.num_val.int_val);
        }
        else if (strcmp(op_name, "label") != 0 && curr->param1.param_type == IMM_INT){
            fprintf(fp, "%s:\n", op_name);
        }
        else if (strcmp(op_name, "addi") == 0){
            if (curr->param3.param_type == IMM_INT){
                fprintf(fp, "   addi %s, %s, %d\n", curr->param1.content.str_name, curr->param2.content.str_name, curr->param3.content.num_val.int_val);
            }
            else{
                fprintf(fp, "   addi %s, %s, %f\n", curr->param1.content.str_name, curr->param2.content.str_name, curr->param3.content.num_val.fl_val);
            }
        }
        else if (strcmp(op_name, "lw") == 0){
            //if bias is a var?????
            fprintf(fp, "   lw %s, %d(%s)\n", curr->param1.content.str_name, curr->param2.content.addr_name.bias.int_name, curr->param2.content.addr_name.base);
        }
        else if (strcmp(op_name, "sw") == 0){
            fprintf(fp, "   sw %s, %d(%s)\n", curr->param1.content.str_name, curr->param2.content.addr_name.bias.int_name, curr->param2.content.addr_name.base);
        }
        else if (strcmp(op_name, "jal") == 0){
            fprintf(fp, "   jal %s\n", curr->param1.content.str_name);
        }
        else if (strcmp(op_name, "jr") == 0){
            fprintf(fp, "   jal $ra\n");
        }
        else if (strcmp(op_name, "j") == 0){
            fprintf(fp, "   j %s%d\n", curr->param1.content.str_name, curr->param2.content.num_val.int_val);
        }
        else if (strcmp(op_name, "add") == 0 || strcmp(op_name, "sub") == 0 || strcmp(op_name, "mul") == 0){
            fprintf(fp, "   %s %s, %s, %s\n", op_name, curr->param1.content.str_name, curr->param2.content.str_name, curr->param3.content.str_name);
        }
        else if (strcmp(op_name, "div") == 0){
            fprintf(fp, "   div %s, %s\n", curr->param1.content.str_name, curr->param2.content.str_name);
        }
        else if (strcmp(op_name, "mflo") == 0){
            fprintf(fp, "   mflo %s\n", curr->param1.content.str_name);
        }
        else if (op_name[0] == 'b'){
            fprintf(fp, "   %s %s, %s, label%d\n", op_name, curr->param1.content.str_name, curr->param2.content.str_name, curr->param3.content.num_val.int_val);
        }
        else if (strcmp(op_name, "li") == 0){
            if (curr->param2.param_type == IMM_FL){
                fprintf(fp, "   li %s, %f\n", curr->param1.content.str_name, curr->param2.content.num_val.fl_val);
            }
            else{
                fprintf(fp, "   li %s, %d\n", curr->param1.content.str_name, curr->param2.content.num_val.int_val);
            }
        }
        else if (strcmp(op_name, "move") == 0){
            fprintf(fp, "   move %s, %s\n", curr->param1.content.str_name, curr->param2.content.str_name);
        }
        curr = curr->next;
    }
}

void show_instr_ter(){
    t_code* curr = instr_list;
    while(curr != NULL){
        char* op_name = curr->op;
        if (strcmp(op_name, "label") == 0){
            printf("label%d:\n", curr->param1.content.num_val.int_val);
        }
        else if (strcmp(op_name, "label") != 0 && curr->param1.param_type == IMM_INT){
            printf("%s:\n", op_name);
        }
        else if (strcmp(op_name, "addi") == 0){
            if (curr->param3.param_type == IMM_INT){
                printf("addi %s, %s, %d\n", curr->param1.content.str_name, curr->param2.content.str_name, curr->param3.content.num_val.int_val);
            }
            else{
                printf("addi %s, %s, %f\n", curr->param1.content.str_name, curr->param2.content.str_name, curr->param3.content.num_val.fl_val);
            }
        }
        else if (strcmp(op_name, "lw") == 0){
            //if bias is a var?????
            printf("lw %s, %d(%s)\n", curr->param1.content.str_name, curr->param2.content.addr_name.bias.int_name, curr->param2.content.addr_name.base);
        }
        else if (strcmp(op_name, "sw") == 0){
            printf("sw %s, %d(%s)\n", curr->param1.content.str_name, curr->param2.content.addr_name.bias.int_name, curr->param2.content.addr_name.base);
        }
        else if (strcmp(op_name, "jal") == 0){
            printf("jal %s\n", curr->param1.content.str_name);
        }
        else if (strcmp(op_name, "jr") == 0){
            printf("jal $ra\n");
        }
        else if (strcmp(op_name, "j") == 0){
            printf("j %s%d\n", curr->param1.content.str_name, curr->param2.content.num_val.int_val);
        }
        else if (strcmp(op_name, "add") == 0 || strcmp(op_name, "sub") == 0 || strcmp(op_name, "mul") == 0){
            printf("%s %s, %s, %s\n", op_name, curr->param1.content.str_name, curr->param2.content.str_name, curr->param3.content.str_name);
        }
        else if (strcmp(op_name, "div") == 0){
            printf("div %s, %s\n", curr->param1.content.str_name, curr->param2.content.str_name);
        }
        else if (strcmp(op_name, "mflo") == 0){
            printf("mflo %s\n", curr->param1.content.str_name);
        }
        else if (op_name[0] == 'b'){
            printf("%s %s, %s, label%d\n", op_name, curr->param1.content.str_name, curr->param2.content.str_name, curr->param3.content.num_val.int_val);
        }
        else if (strcmp(op_name, "li") == 0){
            if (curr->param2.param_type == IMM_FL){
                printf("li %s, %f\n", curr->param1.content.str_name, curr->param2.content.num_val.fl_val);
            }
            else{
                printf("li %s, %d\n", curr->param1.content.str_name, curr->param2.content.num_val.int_val);
            }
        }
        else if (strcmp(op_name, "move") == 0){
            printf("move %s, %s\n", curr->param1.content.str_name, curr->param2.content.str_name);
        }
        curr = curr->next;
    }
}
