#include "InterCode.h"

extern ic* ir_list;
extern ic* ir_list_tail;
extern int t_count;
extern int label_count;
extern F_node* currFunction;
#define FLAG 1
#define PRINT1(FLAG, fp, format, content) \
            if (FLAG == 0) \
                printf(format, content); \
            else \
                fprintf(fp, format, content);
#define PRINT2(FLAG, fp, format, content1, content2) \
            if (FLAG == 0) \
                printf(format, content1, content2); \
            else \
                fprintf(fp, format, content1, content2);
#define PRINT3(FLAG, fp, format, content1, content2, content3) \
            if (FLAG == 0) \
                printf(format, content1, content2, content3); \
            else \
                fprintf(fp, format, content1, content2, content3);



void insert_ic(ic* node){
    if (ir_list == NULL){
        ir_list = node;
        ir_list_tail = node;
    }
    else{
        ir_list_tail->next = node;
        ir_list_tail = node;
    }
}

//n = -1表示为NULL
Tmp get_t(char* name, int n){
    Tmp t;
    t.name = name;
    t.num = n;
    if (strcmp(name, "t") == 0){
        t_count++;
    }
    else if (strcmp(name, "label") == 0){
        label_count++;
    }
    return t;
}


void Translate_Exp(ST* Exp, Tmp place){
    if (strcmp(getDown(Exp, 1, 0)->name, "LP") == 0){
        ST* Exp_inside = getDown(Exp, 1, 1);
        Translate_Exp(Exp_inside, place);
    }
    if (Exp->child_num == 1){
        Translate_Exp_Base(Exp, place);
    }
    else if (strcmp(getDown(Exp, 1, 1)->name, "ASSIGNOP") == 0){
        Translate_Exp_Assign(Exp, place);
    }
    else if (strcmp(getDown(Exp, 1, 1)->name, "PLUS") == 0||
            strcmp(getDown(Exp, 1, 1)->name, "MINUS") == 0 ||
            strcmp(getDown(Exp, 1, 1)->name, "STAR") == 0||
            strcmp(getDown(Exp, 1, 1)->name, "DIV") == 0){
        Tmp Exp1_t = get_t("t", t_count);    
        Tmp Exp2_t = get_t("t", t_count);
        ST* Exp_1 = getDown(Exp, 1, 0);
        ST* Exp_2 = getDown(Exp, 1, 2);
        Translate_Exp(Exp_1, Exp1_t);
        Tmp res1, res2;
        if (is_addr(Exp_1) == 1){
            P addr;addr.kind = T;addr.val.t = Exp1_t;
            res1 = get_t("t", t_count);
            creat_STAR_RIGHT(res1, addr);
        }
        else{
            res1 = Exp1_t;
        }
        Translate_Exp(Exp_2, Exp2_t);
        if (is_addr(Exp_2) == 1){
            P addr;addr.kind = T;addr.val.t = Exp2_t;
            res2 = get_t("t", t_count);
            creat_STAR_RIGHT(res2, addr);
        }
        else{
            res2 = Exp2_t;
        }
        Translate_Exp_Algorithm(Exp, place, res1, res2);
    }
    else if (strcmp(getDown(Exp, 1, 0)->name, "MINUS") == 0){
        Tmp t1 = get_t("t", t_count);
        P p1;p1.kind = INT;p1.val.val_i = 0;
        P p2;
        Translate_Exp(getDown(Exp, 1, 1), t1);
        if (is_addr(getDown(Exp, 1, 1)) == 1){
            Tmp res = get_t("t", t_count);
            P addr;addr.kind = T;addr.val.t = t1;
            creat_STAR_RIGHT(res, addr);
            p2.kind = T;p2.val.t = res;
        }
        else{
            p2.kind = T;p2.val.t = t1;
        }
        creat_2PARAM(place, "-", p1, p2);
    }
    else if (strcmp(getDown(Exp, 1, 1)->name, "AND") == 0||
            strcmp(getDown(Exp, 1, 1)->name, "OR") == 0 ||
            strcmp(getDown(Exp, 1, 0)->name, "NOT") == 0 ||
            strcmp(getDown(Exp, 1, 1)->name, "RELOP") == 0){
        Tmp label1 = get_t("label", label_count);
        Tmp label2 = get_t("label", label_count);
        P int_0;int_0.kind = INT;int_0.val.val_i = 0;
        P int_1;int_1.kind = INT;int_1.val.val_i = 1;
        creat_ASSIGN(place, int_0);
        Translate_Cond(Exp, label1, label2);
        creat_LABEL(label1);
        creat_ASSIGN(place, int_1);
        creat_LABEL(label2);
    }
    else if (strcmp(getDown(Exp, 1, 0)->name, "ID") == 0 && 
            Exp->child_num > 1){
        Translate_Exp_Func(Exp, place);
    }
    else if (strcmp(getDown(Exp, 1, 1)->name, "DOT") == 0){
        Translate_Exp_Struct(Exp, place);
    }
    else if (strcmp(getDown(Exp, 1, 1)->name, "LB") == 0){
        Translate_Exp_Array(Exp, place);
    }
}

void Translate_FuncDec(ST* FuncDec){
    char* Func_name = getDown(FuncDec, 1, 0)->real_val.id;
    creat_FUNCTION(Func_name);
    F_node* curr_Func = get_func_node(Func_name);
    P_node* param_head = curr_Func->param_head;
    while(param_head != NULL){
        creat_PARAM(param_head->name);
        param_head = param_head->next;
    }
    currFunction = curr_Func;
}

void Translate_Exp_Base(ST* Exp, Tmp place){
    if (strcmp(Exp->node_head->name, "ID") == 0){
        P p1;
        p1.kind = ID;p1.val.id = getDown(Exp, 1, 0)->real_val.id;
        creat_ASSIGN(place, p1);
    }
    else if (strcmp(Exp->node_head->name, "INT") == 0){
        P p1;
        p1.kind = INT;p1.val.val_i = getDown(Exp, 1, 0)->real_val.val_int;
        creat_ASSIGN(place, p1);
    }
    else{
        P p1;
        p1.kind = FL;p1.val.val_f = getDown(Exp, 1, 0)->real_val.val_float;
        creat_ASSIGN(place, p1);
    }
}

void Translate_Exp_Assign(ST* Exp, Tmp place){
    ST* Exp_2 = getDown(Exp, 1, 2);
    ST* Exp_1 = getDown(Exp, 1, 0);
    Tmp t2 = get_t("t", t_count);
    Translate_Exp(Exp_2, t2);
    if (Exp_1->child_num > 2 && (strcmp(getDown(Exp_1, 1, 1)->name, "DOT") == 0 ||
        strcmp(getDown(Exp_1, 1, 1)->name, "LB") == 0)){
            //Exp1 is structure or array element
        Tmp t1 = get_t("t", t_count);
        Translate_Exp(Exp_1, t1);
        if (Exp_2->child_num > 2 && (strcmp(getDown(Exp_2, 1, 1)->name, "DOT") == 0 ||
        strcmp(getDown(Exp_2, 1, 1)->name, "LB") == 0)){
            //Exp2 is structure or array element
            Tmp right_res = get_t("t", t_count);
            P addr;addr.kind = T;addr.val.t = t2;
            creat_STAR_ALL(t1, addr);
        }
        else{
            P res;res.kind = T;res.val.t = t2;
            creat_STAR_LEFT(t1, res);
        }
    }
    else{
        char* Exp_ID1 = getDown(Exp_1, 1, 0)->real_val.id;
        Tmp Exp1_t = get_t(Exp_ID1, -1);
        if (Exp_2->child_num > 2 && (strcmp(getDown(Exp_2, 1, 1)->name, "DOT") == 0 ||
        strcmp(getDown(Exp_2, 1, 1)->name, "LB") == 0)){
            Tmp right_res = get_t("t", t_count);
            P addr;addr.kind = T;addr.val.t = t2;
            creat_STAR_RIGHT(right_res, addr);
            P res;res.kind = T;res.val.t = right_res;
            creat_ASSIGN(Exp1_t, res);
        }
        else{
            if (get_array_node(Exp_ID1) != NULL){
                char* Exp_ID2 = getDown(Exp_2, 1, 0)->real_val.id;
                Tmp Exp2_t = get_t(Exp_ID2, -1);
                Tmp Exp2_addr = get_t("t", t_count);
                P addr_val2;addr_val2.kind = T;addr_val2.val.t = Exp2_t;
                creat_AS_ADDR(Exp2_addr, addr_val2);
                P new_addr;new_addr.kind = T;new_addr.val.t = Exp2_addr;
                creat_CG_ADDR(Exp1_t, new_addr);
            }
            else{
                P res;res.kind = T;res.val.t = t2;
                creat_ASSIGN(Exp1_t, res);

            } 
        }
    }
    P Exp_ret;Exp_ret.kind = T;Exp_ret.val.t = t2;
    creat_ASSIGN(place, Exp_ret);    
}

void Translate_Exp_Algorithm(ST* Exp, Tmp place, Tmp t1, Tmp t2){
    ST* op_node = getDown(Exp, 1, 1);
    P p1;
    p1.val.t = t1;p1.kind = T;
    P p2;
    p2.val.t = t2;p2.kind = T;
    char* op_name;
    if (strcmp(op_node->name, "PLUS") == 0){
        op_name = "+";
    }
    else if (strcmp(op_node->name, "MINUS") == 0){
        op_name = "-";
    }
    else if (strcmp(op_node->name, "STAR") == 0){
        op_name = "*";
    }
    else{
        op_name = "/";
    }
    creat_2PARAM(place, op_name, p1, p2);
}

void Translate_Exp_Minus(ST* Exp, Tmp place){
    P p1;
    p1.kind = INT;p1.val.val_i = 0;
    P p2;
    p2.kind = T;p2.val.t = place;
    creat_2PARAM(place, "-", p1, p2);
}

void Translate_Exp_Array(ST* Exp, Tmp place){
    //Only 1 dims
    ST* Exp1 = getDown(Exp, 1, 0);
    ST* Exp2 = getDown(Exp, 1, 2);
    //Tmp t1 = get_t("t", t_count);
    Tmp t2 = get_t("t", t_count);
    //Translate_Exp(Exp1, t1);
    char* array_type;
    Translate_Exp(Exp2, t2);
    Tmp base_addr = get_t("t", t_count);
    if (Exp_isStructure(Exp1) == 1){
        S_node* strc_type = get_struct_type(Exp1, base_addr);
        array_type = strc_type->name;
    }
    else{
        char* array_name = getDown(Exp1, 1, 0)->real_val.id;
        array_type = get_array_node(array_name)->Elem_Type;
    }
    int size = get_structure(array_type)->size;
    Tmp sum_bias = get_t("t", t_count);
    P p1;p1.kind = INT;p1.val.val_i = size;
    P p2;p2.kind = T;p2.val.t = t2;
    //sum_bias is the value of bias
    creat_2PARAM(sum_bias, "*", p1, p2);
    if (Exp_isStructure(Exp1) == 1){
        P base;base.kind = T;base.val.t = base_addr;
        P bias;bias.kind = T;bias.val.t = sum_bias;
        creat_2PARAM(place, "+", base, bias);
    }
    else{
        P base;base.kind = ID;base.val.id = getDown(Exp1, 1, 0)->real_val.id;
        P bias;bias.kind = T;bias.val.t = sum_bias;
        creat_ADDR(base, bias, place);
    }
    
}

int Exp_isArray(ST* Exp){
    if (Exp->child_num == 4){
        if (strcmp(getDown(Exp, 1, 1)->name, "LB") == 0){
            return 1;
        }
    }
    return 0;
}

int Exp_isStructure(ST* Exp){
    if (Exp->child_num == 3){
        if (strcmp(getDown(Exp, 1, 1)->name, "DOT") == 0){
            return 1;
        }
    }
    return 0;
}


S_node* get_struct_type(ST* Exp, Tmp place){
    ST* strc_head = getDown(Exp, 1, 0);
    char* field_name = getDown(Exp, 1, 2)->real_val.id;
    if (Exp_isArray(strc_head) == 1){
        ST* array_Exp1 = getDown(strc_head, 1, 0);
        ST* array_Exp2 = getDown(strc_head, 1, 2);
        Tmp array_index = get_t("t", t_count);
        char* strct_head_type;
        Tmp strct_head_addr = get_t("t", t_count);
        Translate_Exp(array_Exp2, array_index);
        if (array_Exp1->child_num == 1){
            char* array_name = getDown(array_Exp1, 1, 0)->real_val.id;
            A_node* array_node = get_array_node(array_name);
            S_node* head_type = get_structure(array_node->Elem_Type);
            strct_head_type = head_type->name;
            P array_elem_size;array_elem_size.kind = INT;array_elem_size.val.val_i = head_type->size;
            P array_bias;array_bias.kind = T;array_bias.val.t = array_index;
            Tmp sum_bias = get_t("t", t_count);
            creat_2PARAM(sum_bias, "*", array_elem_size, array_bias);
            P array_base;array_base.kind = ID;array_base.val.id = array_name;
            P bias;bias.kind = T;bias.val.t = sum_bias;
            creat_ADDR(array_base, bias, strct_head_addr);
        }
        else{
            Tmp array_addr = get_t("t", t_count);
            S_node* array_type = get_struct_type(array_Exp1, array_addr);
            strct_head_type = array_type->name;
            P array_elem_size;array_elem_size.kind = INT;array_elem_size.val.val_i = array_type->size;
            P array_bias;array_bias.kind = T;array_bias.val.t = array_index;
            Tmp sum_bias = get_t("t", t_count);
            creat_2PARAM(sum_bias, "*", array_elem_size, array_bias);
            P array_base;array_base.kind = T;array_base.val.t = array_addr;
            P bias;bias.kind = T;bias.val.t = sum_bias;
            creat_2PARAM(strct_head_addr, "+", array_base, bias);
        }
        S_node* strc_node = get_structure(strct_head_type);
        FieldList fieldList = strc_node->type->u.structure;
        int bias = 0;
        while(fieldList != NULL){
            if (strcmp(field_name, fieldList->name) == 0){
                if (bias == 0){
                    P head_addr;head_addr.kind = T;head_addr.val.t = strct_head_addr;
                    creat_ASSIGN(place, head_addr);
                }
                else{
                    P p1;p1.kind = T;p1.val.t = strct_head_addr;
                    P p2;p2.kind = INT;p2.val.val_i = bias;
                    creat_2PARAM(place, "+", p1, p2);
                }
                return get_structure(fieldList->type_name);
            }
            if (fieldList->dims == 0){
                bias += get_structure(fieldList->type_name)->size;
            }
            else{
                int length = fieldList->type->u.array.size;
                bias += get_structure(fieldList->type_name)->size * length;
            }
            fieldList = fieldList->tail;
        }
    }
    else if (strc_head->child_num == 1){
        char* head_name = getDown(strc_head, 1, 0)->real_val.id;
        T_node* t_node = get_symble_node(head_name);
        P_node* p_node = get_param_node(head_name, currFunction->param_head);
        if (t_node == NULL && p_node == NULL){
            printf("Can't find var in table with name %s\n!", head_name);
            return NULL;
        }
        char* type_name = p_node != NULL ? p_node->type : t_node->type;
        S_node* strc_node = get_structure(type_name);
        FieldList fieldList = strc_node->type->u.structure;
        int bias = 0;
        while(fieldList != NULL){
            if (strcmp(field_name, fieldList->name) == 0){
                if (bias == 0){
                    tackle_struct_base(head_name, place);
                }
                else{
                    Tmp base = get_t("t", t_count);
                    tackle_struct_base(head_name, base);
                    P p1;p1.kind = T;p1.val.t = base;
                    P p2;p2.kind = INT;p2.val.val_i = bias;
                    creat_2PARAM(place, "+", p1, p2);
                }
                return get_structure(fieldList->type_name);
            }
            if (fieldList->dims == 0){
                bias += get_structure(fieldList->type_name)->size;
            }
            else{
                int length = fieldList->type->u.array.size;
                bias += get_structure(fieldList->type_name)->size * length;
            }
            fieldList = fieldList->tail;
        }
    }
    else{
        Tmp base_addr = get_t("t", t_count);
        S_node* head_type = get_struct_type(strc_head, base_addr);
        if (head_type == NULL){
            printf("Head type error!\n");
        }
        FieldList fieldList = head_type->type->u.structure;
        int bias = 0;
        while (fieldList != NULL)
        {
            if (strcmp(field_name, fieldList->name) == 0){
                if (bias == 0){
                    P addr;addr.kind = T;addr.val.t = base_addr;
                    creat_ASSIGN(place, addr);
                }
                else{
                    P p1;p1.kind = T;p1.val.t = base_addr;
                    P p2;p2.kind = INT;p2.val.val_i = bias;
                    creat_2PARAM(place, "+", p1, p2);
                }
                return get_structure(fieldList->type_name);
            }
            if (fieldList->dims == 0){
                bias += get_structure(fieldList->type_name)->size;
            }
            else{
                int length = fieldList->type->u.array.size;
                bias += get_structure(fieldList->type_name)->size * length;
            }
            fieldList = fieldList->tail;
        }
    }
    printf("No such field with name %s!\n", field_name);
    return NULL;
}

void tackle_struct_base(char* var_name, Tmp base){
    P_node* currParam = get_param_node(var_name, currFunction->param_head);
    P addr;addr.kind = ID;addr.val.id = var_name;
    if (currParam != NULL){
        creat_ASSIGN(base, addr);
    }
    else{
        creat_AS_ADDR(base, addr);
    }
}

void Translate_Exp_Struct(ST* Exp, Tmp place){
    ST* Exp1 = getDown(Exp, 1, 0);
    Tmp base = get_t("t", t_count);
    get_struct_type(Exp, place);
}

void Translate_Exp_Func(ST* Exp, Tmp place){
    ST* Args = getDown(Exp, 1, 2);
    ST* func_ID = getDown(Exp, 1, 0);
    if (strcmp(Args->name, "RP") == 0){
        if (strcmp(func_ID->real_val.id, "read") == 0){
            creat_READ(place);
        }
        else{
            creat_CALL(place, func_ID->real_val.id);
        }
    }
    else{
        Arg_node* arg_list = NULL;
        arg_list = Translate_Args(Args, arg_list);
        if (strcmp(func_ID->real_val.id, "write") == 0){
            creat_WRITE(arg_list->content);
            P p;
            p.kind = INT;p.val.val_i = 0;
            creat_ASSIGN(place, p);
            
        }
        else{
            Arg_node* curr = arg_list;
            while(curr != NULL){
                creat_ARG(curr->content);
                curr = curr->next;
            }
            creat_CALL(place, func_ID->real_val.id);
            
        }
    }
}

Arg_node* Translate_Args(ST* Args, Arg_node* arg_list){
    while(Args != NULL){
        ST* Exp = getDown(Args, 1, 0);
        Arg_node* node = (Arg_node*)malloc(sizeof(Arg_node));
        if (Exp_isArray(Exp) == 1){
            ST* array_Exp1 = getDown(Exp, 1, 0);
            ST* array_Exp2 = getDown(Exp, 1, 2);
            Tmp Exp_index = get_t("t", t_count);
            Translate_Exp(array_Exp2, Exp_index);
            Tmp array_base_addr = get_t("t", t_count);
            P addr;
            char* Elem_type;
            int Elem_size = 0;
            if (Exp_isStructure(array_Exp1) == 1){
                S_node* array_head = get_struct_type(array_Exp1, array_base_addr);
                Elem_type = array_head->name;
                Elem_size = array_head->size;
            }
            else{
                char* array_ID = getDown(array_Exp1, 1, 0)->real_val.id;
                Elem_type = get_array_node(array_ID)->Elem_Type;
                Elem_size = get_structure(Elem_type)->size;
                addr.kind = ID;addr.val.id = array_ID;
                creat_AS_ADDR(array_base_addr, addr);
            }
            P index_num;index_num.kind = T;index_num.val.t = Exp_index;
            P elem_size;elem_size.kind = INT;elem_size.val.val_i = Elem_size;
            Tmp bias_sum = get_t("t", t_count);
            creat_2PARAM(bias_sum, "*", index_num, elem_size);
            P array_bias;array_bias.kind = T;array_bias.val.t = bias_sum;
            P array_base;array_base.kind = T;array_base.val.t = array_base_addr;
            Tmp array_addr = get_t("t", t_count);
            creat_2PARAM(array_addr, "+", array_base, array_bias);
            if (strcmp(Elem_type, "int") == 0 || strcmp(Elem_type, "float") == 0){
                P arg_addr;arg_addr.kind = T;arg_addr.val.t = array_addr;
                Tmp res = get_t("t", t_count);
                creat_STAR_RIGHT(res, arg_addr);
                node->content = res;
            }
            else{
                node->content = array_addr;
            }
        }
        else if (Exp_isStructure(Exp) == 1){
            Tmp arg_addr = get_t("t", t_count);
            S_node* Arg_Type = get_struct_type(Exp, arg_addr);
            Tmp res = get_t("t", t_count);
            P var_addr;var_addr.kind = T;var_addr.val.t = arg_addr;
            if (strcmp(Arg_Type->name, "int") == 0 || strcmp(Arg_Type->name, "float") == 0){
                creat_STAR_RIGHT(res, var_addr);
            }
            else{
                creat_ASSIGN(res, var_addr);
            }
            node->content = res;
        }
        else{
            ST* Arg_Exp = getDown(Exp, 1, 0);
            if (Exp->child_num == 1 && strcmp(Arg_Exp->name, "ID") == 0){
                char* arg_name = Arg_Exp->real_val.id;
                T_node* t_node = get_symble_node(arg_name);
                P_node* p_node = get_param_node(arg_name, currFunction->param_head);
                char* arg_type = p_node != NULL ? p_node->type : t_node->type;
                if (strcmp(arg_type, "int") == 0 || strcmp(arg_type, "float") == 0){
                    Tmp res = get_t(arg_name, -1);
                    node->content = res;         
                }
                else{
                    if (t_node != NULL){
                        Tmp res = get_t("t", t_count);
                        P addr;addr.kind = ID;addr.val.id = arg_name;
                        creat_AS_ADDR(res, addr);
                        node->content = res;
                    }
                    else{
                        Tmp res = get_t(arg_type, -1);
                        node->content = res;
                    }
                }
            }
            else{
                Tmp arg_t = get_t("t", t_count);
                Translate_Exp(Exp, arg_t);
                node->content = arg_t;
            }
        }
        node->next = NULL;
        if (arg_list == NULL){
            arg_list = node;
        }
        else{
            node->next = arg_list;
            arg_list = node;
        }
        if (Args->child_num != 1){
            Args = getDown(Args, 1, 2);
        }
        else{
            break;
        }
    }
    return arg_list;
}



void Translate_Cond(ST* Exp, Tmp label_true, Tmp label_false){
    ST* Exp_head = getDown(Exp, 1, 0);
    if (strcmp(Exp_head->name, "NOT") == 0){
        Translate_Cond_Not(Exp, label_true, label_false);
    }
    else{
        if (Exp->child_num == 1){
            Translate_Cond_Other(Exp, label_true, label_false);
        }
        else{
            ST* Exp_op = getDown(Exp, 1, 1);
            if (strcmp(Exp_op->name, "RELOP") == 0){
                Translate_Cond_Relop(Exp, label_true, label_false);
            }
            else if (strcmp(Exp_op->name, "AND") == 0){
                Translate_Cond_And(Exp, label_true, label_false);
            }
            else if (strcmp(Exp_op->name, "OR") == 0){
                Translate_Cond_Or(Exp, label_true, label_false);
            }
            else{
                Translate_Cond_Other(Exp, label_true, label_false);
            }
        }
        
    }
}

void Translate_Cond_Relop(ST* Exp, Tmp label_true, Tmp label_false){
    Tmp Exp1_t = get_t("t", t_count);
    Tmp Exp2_t = get_t("t", t_count);
    ST* Exp1 = getDown(Exp, 1, 0);
    ST* Exp2 = getDown(Exp, 1, 2);
    ST* RELOP = getDown(Exp, 1, 1);
    Translate_Exp(Exp1, Exp1_t);
    Translate_Exp(Exp2, Exp2_t);
    P p1, p2;
    if (is_addr(Exp1) == 1){
        Tmp t1 = get_t("t", t_count);
        P addr;addr.kind = T;addr.val.t = Exp1_t;
        creat_STAR_RIGHT(t1, addr);
        p1.kind = T;p1.val.t = t1;
    }
    else{
        p1.kind = T;p1.val.t = Exp1_t;
    }
    if (is_addr(Exp2) == 1){
        Tmp t2 = get_t("t", t_count);
        P addr;addr.kind = T;addr.val.t = Exp2_t;
        creat_STAR_RIGHT(t2, addr);
        p2.kind = T;p2.val.t = t2;
    }
    else{
        p2.kind = T;p2.val.t = Exp2_t;
    }
    char* op = RELOP->real_val.id;
    //creat if and goto
    creat_IF_GOTO(op, p1, p2, label_true);
    creat_GOTO(label_false);
}

void Translate_Cond_And(ST* Exp, Tmp label_true, Tmp label_false){
    Tmp label1 = get_t("label", label_count);
    ST* Exp1 = getDown(Exp, 1, 0);
    ST* Exp2 = getDown(Exp, 1, 2);
    Translate_Cond(Exp1, label1, label_false);
    creat_LABEL(label1);
    Translate_Cond(Exp2, label_true, label_false);
}

void Translate_Cond_Or(ST* Exp, Tmp label_true, Tmp label_false){
    Tmp label1 = get_t("label", label_count);
    ST* Exp1 = getDown(Exp, 1, 0);
    ST* Exp2 = getDown(Exp, 1, 2);
    Translate_Cond(Exp1, label_true, label1);
    creat_LABEL(label1);
    Translate_Cond(Exp2, label_true, label_false);
}

void Translate_Cond_Not(ST* Exp, Tmp label_true, Tmp label_false){
    ST* Exp1 = getDown(Exp, 1, 1);
    Translate_Cond(Exp1, label_false, label_true);
}

void Translate_Cond_Other(ST* Exp, Tmp label_true, Tmp label_false){
    Tmp t1 = get_t("t", t_count);
    Translate_Exp(Exp, t1);
    //creat if and goto
    P p1;p1.kind = T;p1.val.t = t1;
    P p2;p2.kind = INT;p2.val.val_i = 0;
    creat_IF_GOTO("!=", p1, p2, label_true);
    //creat last goto
    creat_GOTO(label_false);
}

void Translate_Stmt(ST* Stmt){
    ST* Stmt_head = getDown(Stmt, 1, 0);
    if (strcmp(Stmt_head->name, "Exp") == 0){
        Tmp ret_t = get_t("t", t_count);
        Translate_Exp(Stmt_head, ret_t);
    }
    else if (strcmp(Stmt_head->name, "CompSt") == 0){
        Translate_CompSt(Stmt_head);
    }
    else if (strcmp(Stmt_head->name, "RETURN") == 0){
        Translate_Stmt_Return(Stmt);
    }
    else if (strcmp(Stmt_head->name, "IF") == 0){
        Translate_Stmt_If(Stmt);
    }
    else if (strcmp(Stmt_head->name, "WHILE") == 0){
        Translate_Stmt_While(Stmt);
    }
}

void Translate_Stmt_Return(ST* Stmt){
    ST* Stmt_head = getDown(Stmt, 1, 0);
    ST* ret_Exp = getDown(Stmt_head, 0, 1);
    Tmp t1 = get_t("t", t_count);
    Translate_Exp(ret_Exp, t1);
    Tmp t_res = get_t("t", t_count);
    if (Exp_isStructure(ret_Exp) == 1 || Exp_isArray(ret_Exp) == 1){
        P strc_addr;strc_addr.kind = T;strc_addr.val.t = t1;
        creat_STAR_RIGHT(t_res, strc_addr);
    }
    else {
        t_res = t1;
    }
    ic* ret_code = (ic*)malloc(sizeof(ic));
    ret_code->next = NULL;ret_code->other_type = 1;ret_code->info_count = 1;
    ret_code->info = "RETURN";ret_code->temp_info1 = t_res;
    insert_ic(ret_code);
}

void Translate_Stmt_If(ST* Stmt){
    ST* Stmt_head = getDown(Stmt, 1, 0);
    ST* Cond_Exp = getDown(Stmt_head, 0, 2);
    ST* ELSE = getDown(Stmt_head, 0, 5);
    ST* stmt1 = getDown(Stmt_head, 0, 4);
    Tmp label1 = get_t("label", label_count);
    Tmp label2 = get_t("label", label_count);
    Translate_Cond(Cond_Exp, label1, label2);
    creat_LABEL(label1);
    Translate_Stmt(stmt1);
    if (ELSE == NULL){
        creat_LABEL(label2);
    }
    else{
        Tmp label3 = get_t("label", label_count);
        ST* stmt2 = getDown(ELSE, 0, 1);
        creat_GOTO(label3);
        creat_LABEL(label2);
        Translate_Stmt(stmt2);
        creat_LABEL(label3);
    }
    
}

void Translate_Stmt_While(ST* Stmt){
    Tmp label1 = get_t("label", label_count);
    Tmp label2 = get_t("label", label_count);
    Tmp label3 = get_t("label", label_count);
    ST* Cond_Exp = getDown(Stmt, 1, 2);
    ST* stmt1 = getDown(Cond_Exp, 0, 2);
    creat_LABEL(label1);
    Translate_Cond(Cond_Exp, label2, label3);
    creat_LABEL(label2);
    Translate_Stmt(stmt1);
    creat_GOTO(label1);
    creat_LABEL(label3);
    
}

void Translate_CompSt(ST* CompSt){
    ST* temp = getDown(CompSt, 1, 2);
    ST* StmtList;
    ST* DefList;
    if (strcmp(temp->name, "RC") == 0){
        DefList = NULL;
        StmtList = getDown(CompSt, 1, 1);
    }
    else{
        DefList = getDown(CompSt, 1, 1);
        StmtList = temp;
    }
    while(DefList != NULL){
        ST* Def = getDown(DefList, 1, 0);
        ST* Specifier = getDown(Def, 1, 0);
        char* type_name = getTypeFromSpe(Specifier);
        ST* DecList = getDown(Def, 1, 1);
        //not structure, basic type need to assign
        while(DecList != NULL){
            ST* Dec = getDown(DecList, 1, 0);
            ST* VarDec = getDown(Dec, 1, 0);
            if (Dec->child_num == 3){
                Tmp t = get_t("t", t_count);
                ST* val_Exp = getDown(Dec, 1, 2);
                Translate_Exp(val_Exp, t);
                if (VarDec->child_num == 1){
                    P p;
                    if (is_addr(val_Exp) == 1){
                        Tmp res = get_t("t", t_count);
                        P addr;addr.kind = T;addr.val.t = t;
                        creat_STAR_RIGHT(res, addr);
                        p.kind = T;p.val.t = res;
                    }
                    else{
                        p.kind = T;p.val.t = t;
                    }
                    
                    Tmp left;left.name = getDown(VarDec, 1, 0)->real_val.id;left.num = -1;
                    creat_ASSIGN(left, p);
                }
            }
            else{
                if (VarDec->child_num != 1){
                    ST* ID_VarDec = getDown(VarDec, 1, 0);
                    ST* INT = getDown(VarDec, 1, 2);
                    int num = INT->real_val.val_int;
                    char* ID = getDown(ID_VarDec, 1, 0)->real_val.id;
                    S_node* arr_type = get_structure(type_name);
                    int size = arr_type->size;
                    int arr_size = size * num;
                    Tmp arr_name = get_t(ID, arr_size);
                    creat_DEC(arr_size, arr_name);
                }
                else if (strcmp(getDown(Specifier, 1, 0)->name, "StructSpecifier") == 0){
                    char* strct_ID = getDown(VarDec, 1, 0)->real_val.id;
                    T_node* strct_var = get_symble_node(strct_ID);
                    S_node* strct_node = get_structure(strct_var->type);
                    creat_DEC(strct_node->size, get_t(strct_ID, strct_node->size));
                }
            }
            if (DecList->child_num == 1){
                break;
            }
            else{
                DecList = getDown(DecList, 1, 2);
            }
        }
        if (DefList->node_head == NULL){
            break;
        }
        else{
            DefList = getDown(DefList, 1, 1);
        }
    }
    while(StmtList != NULL){
        ST* Stmt = getDown(StmtList, 1, 0);
        Translate_Stmt(Stmt);
        if (StmtList->node_head == NULL){
            break;
        }
        else{
            StmtList = getDown(StmtList, 1, 1);
        }
    }
}

ST* getDown(ST* node, int down_count, int next_count){
    int buffer = down_count;
    int n_count = next_count;
    ST* curr = node;
    while(curr != NULL && buffer > 0){
        curr->visited = 2;
        curr = curr->node_head;
        buffer--;
    }
    while(curr != NULL && n_count > 0){
        curr->visited = 2;
        curr = curr->next;
        n_count--;
    }
    if (buffer == 0 && n_count == 0){
        return curr;
    }
    else{
        return NULL;
    }
}

void creat_IF_GOTO(char* op, P param1, P param2, Tmp flag){
    ic* code_if = (ic*)malloc(sizeof(ic));
    code_if->next = NULL;code_if->other_type = 1;code_if->op = op;code_if->info = "IF";
    code_if->param1 = param1;
    code_if->param2 = param2;
    insert_ic(code_if);
    //creat goto after if
    creat_GOTO(flag);
}

void creat_GOTO(Tmp flag){
    ic* code_goto = (ic*)malloc(sizeof(ic));
    code_goto->next = NULL;code_goto->other_type = 1;code_goto->info_count = 1;
    code_goto->info = "GOTO";code_goto->temp_info1 = flag;
    insert_ic(code_goto);
}

void creat_LABEL(Tmp label){
    ic* LABEL = (ic*)malloc(sizeof(ic));
    LABEL->next = NULL;LABEL->other_type = 1;LABEL->info_count = 1;
    LABEL->info = "LABEL";LABEL->temp_info1 = label;
    insert_ic(LABEL);
}

void creat_READ(Tmp t){
    ic* read_stc = (ic*)malloc(sizeof(ic));
    read_stc->next = NULL;read_stc->other_type = 1;
    read_stc->info = "READ";read_stc->temp_info1 = t;
    insert_ic(read_stc);
}

void creat_CALL(Tmp place, char* name){
    ic* call_stc = (ic*)malloc(sizeof(ic));
    call_stc->next = NULL;call_stc->other_type = 1;
    call_stc->info = "CALL";
    //利用op字段存储函数名
    call_stc->op = name;
    call_stc->left = place;
    insert_ic(call_stc);
}

void creat_ASSIGN(Tmp left, P p){
    ic* code = (ic*)malloc(sizeof(ic));
    code->left = left;
    code->next = NULL;
    code->op = NULL;
    code->other_type = 0;
    code->param1 = p;
    P p2;
    p2.kind = NTYPE;
    code->param2 = p2;
    insert_ic(code);
}

void creat_2PARAM(Tmp left, char* op, P p1, P p2){
    ic* code = (ic*)malloc(sizeof(ic));
    code->left = left;
    code->next = NULL;
    code->op = op;
    code->other_type = 0;
    code->param1 = p1;
    code->param2 = p2;
    insert_ic(code);
}

void creat_WRITE(Tmp arg){
    ic* code = (ic*)malloc(sizeof(ic));
    code->next = NULL;
    code->other_type = 1;
    code->info = "WRITE";
    code->temp_info1 = arg;
    insert_ic(code);
}

void creat_ARG(Tmp arg){
    ic* code = (ic*)malloc(sizeof(ic));
    code->next = NULL;
    code->other_type = 1;
    code->info = "ARG";
    code->temp_info1 = arg;
    insert_ic(code);
}

void creat_FUNCTION(char* func_name){
    ic* code = (ic*)malloc(sizeof(ic));
    code->next = NULL;
    code->other_type = 1;
    code->info = "FUNCTION";
    code->op = func_name;
    insert_ic(code);
}

void creat_PARAM(char* param_name){
    ic* code = (ic*)malloc(sizeof(ic));
    code->next = NULL;
    code->other_type = 1;
    code->info = "PARAM";
    code->temp_info1 = get_t(param_name, -1);
    insert_ic(code);
}

void creat_ADDR(P base, P bias, Tmp left){
    ic* code = (ic*)malloc(sizeof(ic));
    code->other_type = 1;
    code->info = "&";
    code->left = left;
    code->op = "r+";
    code->param1 = base;
    code->param2 = bias;
    code->next = NULL;
    insert_ic(code);
}

void creat_STAR_LEFT(Tmp left, P addr){
    ic* code = (ic*)malloc(sizeof(ic));
    code->other_type = 1;
    code->info = "*";
    code->left = left;
    code->param1 = addr;
    code->op = "l";
    code->next = NULL;
    insert_ic(code);
}

void creat_STAR_RIGHT(Tmp left, P addr){
    ic* code = (ic*)malloc(sizeof(ic));
    code->other_type = 1;
    code->info = "*";
    code->left = left;
    code->param1 = addr;
    code->op = "r";
    code->next = NULL;
    insert_ic(code);
}

void creat_DEC(int size, Tmp t){
    //the size is stored in t
    ic* code = (ic*)malloc(sizeof(ic));
    code->other_type = 1;
    code->info = "DEC";
    code->left = t;
    code->next = NULL;
    insert_ic(code);
}

void creat_STAR_ALL(Tmp left_addr, P addr){
    ic* code = (ic*)malloc(sizeof(ic));
    code->other_type = 1;
    code->next = NULL;
    code->info = "*";
    code->op = "a";
    code->left = left_addr;
    code->param1 = addr;
    insert_ic(code);
}

void creat_CG_ADDR(Tmp left, P addr){
    ic* code = (ic*)malloc(sizeof(ic));
    code->other_type = 1;
    code->next = NULL;   
    code->info = "&";
    code->op = "l";
    code->left = left;
    code->param1 = addr;
    insert_ic(code);
}

void creat_AS_ADDR(Tmp left, P addr){
    ic* code = (ic*)malloc(sizeof(ic));
    code->other_type = 1;
    code->next = NULL;  
    code->info = "&";
    code->op = "r";
    code->left = left;
    code->param1 = addr;
    insert_ic(code);
}

int is_addr(ST* Exp){
    ST* Exp_child = getDown(Exp, 1, 0);
    if (strcmp(Exp_child->name, "INT") == 0 || 
    strcmp(Exp_child->name, "FLOAT") == 0 || 
    strcmp(Exp_child->name, "ID") == 0){
        return 0;
    }
    char* name = getDown(Exp, 1, 1)->name;
    if (strcmp(name, "DOT") == 0 || strcmp(name, "LB") == 0){
        return 1;
    }
    else{
        return 0;
    }
}

void print_cgaddr(FILE* fp, Tmp left, P addr){
    PRINT1(FLAG, fp, "%s", "&");
    print_left(fp, left);
    print_Param(fp, 1, addr);
}

void print_Param(FILE* fp, int enter, P p){
    if (p.kind == INT){
        PRINT1(FLAG, fp, "#%d", p.val.val_i)
    }
    else if (p.kind == FL){
        PRINT1(FLAG, fp, "#%f", p.val.val_f)
    }
    
    else if (p.kind == ID){
        PRINT1(FLAG, fp, "%s", p.val.id)
    }
    else if (p.kind == T){
        if (p.val.t.num != -1){
            PRINT2(FLAG, fp, "%s%d", p.val.t.name, p.val.t.num);
        }
        else{
            PRINT1(FLAG, fp, "%s", p.val.t.name);
        }
    }
    if (enter == 1){
        if (FLAG == 0){
            printf("\n");
        }
        else{
            fprintf(fp, "\n");
        }
    }
}

void print_left(FILE* fp, Tmp left){
    if (left.num  == -1){
        PRINT1(FLAG, fp, "%s := ", left.name)
    }
    else{
        PRINT2(FLAG, fp, "%s%d := ", left.name, left.num)
    }
}

void print_addr(FILE* fp, Tmp left, P base, P bias){
    print_left(fp, left);
    if (base.kind == ID){
        PRINT1(FLAG, fp, "&%s + ", base.val.id);
        print_Param(fp, 1, bias);
    }
    else{
        PRINT2(FLAG, fp, "&%s%d + ", base.val.t.name, base.val.t.num);
        print_Param(fp, 1, bias);
    }
    
}

void print_getaddr(FILE* fp, Tmp left, P addr, char* dir){
    if (strcmp(dir, "l") == 0){
        PRINT1(FLAG, fp, "%s", "*");
        print_left(fp, left);
        print_Param(fp, 1, addr);
    }
    else if (strcmp(dir, "r") == 0){
        print_left(fp, left);
        PRINT1(FLAG, fp, "%s", "*");
        print_Param(fp, 1, addr);
    }
    else{
        PRINT1(FLAG, fp, "%s", "*");
        print_left(fp, left);
        PRINT1(FLAG, fp, "%s", "*");
        print_Param(fp, 1, addr);
    }
}

void print_asaddr(FILE* fp, Tmp left, P addr){
    print_left(fp, left);
    PRINT1(FLAG, fp, "%s", "&");
    print_Param(fp, 1, addr);
}

void print_ir(ic* ic_head, char* url){
    FILE* fp = fopen(url, "w");
    ic* curr = ic_head;
    while(curr != NULL){
        if (curr->other_type == 0){
            print_left(fp, curr->left);
            if (curr->param2.kind == NTYPE){
                print_Param(fp, 1, curr->param1);
            }
            else{
                print_Param(fp, 0, curr->param1);
                PRINT1(FLAG, fp, " %s ", curr->op);
                print_Param(fp, 1, curr->param2);
            }
        }
        else{
            char* info = curr->info;
            if (strcmp(info, "GOTO") == 0){
                PRINT2(FLAG, fp, "GOTO %s%d\n", curr->temp_info1.name, curr->temp_info1.num);
            }
            else if (strcmp(info, "IF") == 0){
                if (FLAG == 0){
                    printf("IF ");
                }
                else{
                    fprintf(fp, "IF ");
                }
                print_Param(fp, 0, curr->param1);
                PRINT1(FLAG, fp, " %s ", curr->op);
                print_Param(fp, 0, curr->param2);
                curr = curr->next;
                PRINT2(FLAG, fp, " GOTO %s%d\n", curr->temp_info1.name, curr->temp_info1.num)
            }
            else if (strcmp(info, "LABEL") == 0){
                PRINT2(FLAG, fp, "LABEL %s%d :\n", curr->temp_info1.name, curr->temp_info1.num)
            }
            else if (strcmp(info, "FUNCTION") == 0){
                //op字段存名字
                PRINT1(FLAG, fp, "FUNCTION %s :\n", curr->op)
            }
            else if (strcmp(info, "RETURN") == 0){
                PRINT2(FLAG, fp, "RETURN %s%d\n", curr->temp_info1.name, curr->temp_info1.num)
            }
            else if (strcmp(info, "ARG") == 0){
                if (FLAG == 0){
                    printf("ARG ");
                }
                else{
                    fprintf(fp, "ARG ");
                }
                if (curr->temp_info1.num == -1){
                    PRINT1(FLAG, fp, "%s\n", curr->temp_info1.name)
                }
                else{
                    PRINT2(FLAG, fp, "%s%d\n", curr->temp_info1.name, curr->temp_info1.num)
                }
            }
            else if (strcmp(info, "CALL") == 0){
                print_left(fp, curr->left);
                PRINT1(FLAG, fp, "CALL %s\n", curr->op)
            }
            else if (strcmp(info, "PARAM") == 0){
                if (FLAG == 0){
                    printf("PARAM ");
                }
                else{
                    fprintf(fp, "PARAM ");
                }
                if (curr->temp_info1.num == -1){
                    PRINT1(FLAG, fp, "%s\n", curr->temp_info1.name)
                }
                else{
                    PRINT2(FLAG, fp, "%s%d\n", curr->temp_info1.name, curr->temp_info1.num)
                }
            }
            else if (strcmp(info, "READ") == 0){
                if (FLAG == 0){
                    printf("READ ");
                }
                else{
                    fprintf(fp, "READ ");
                }
                if (curr->temp_info1.num == -1){
                    PRINT1(FLAG, fp, "%s\n", curr->temp_info1.name)
                }
                else{
                    PRINT2(FLAG, fp, "%s%d\n", curr->temp_info1.name, curr->temp_info1.num)
                }
            }
            else if (strcmp(info, "WRITE") == 0){
                if (FLAG == 0){
                    printf("WRITE ");
                }
                else{
                    fprintf(fp, "WRITE ");
                }
                if (curr->temp_info1.num == -1){
                    PRINT1(FLAG, fp, "%s\n", curr->temp_info1.name)
                }
                else{
                    PRINT2(FLAG, fp, "%s%d\n", curr->temp_info1.name, curr->temp_info1.num)
                }
            }
            else if (strcmp(info, "&") == 0){
                if (strcmp(curr->op, "r+") == 0){
                    print_addr(fp, curr->left, curr->param1, curr->param2);
                }
                else if (strcmp(curr->op, "l") == 0){
                    print_cgaddr(fp, curr->left, curr->param1);
                }
                else{
                    print_asaddr(fp, curr->left, curr->param1);
                }
            }
            else if (strcmp(info, "*") == 0){
                print_getaddr(fp, curr->left, curr->param1, curr->op);
            }
            else if (strcmp(info, "DEC") == 0){
                PRINT2(FLAG, fp, "DEC %s %d\n", curr->left.name, curr->left.num);
            }
        }
        curr = curr->next;
    }
    fclose(fp);
}

void dfs_ir(ST* parser_tree){
    if (parser_tree != NULL){
        if (parser_tree->visited != 2){
            parser_tree->visited = 2;
            if (strcmp(parser_tree->name, "Exp") == 0){
                Tmp init_place = get_t("t", t_count);
                Translate_Exp(parser_tree, init_place);
            }
            else if (strcmp(parser_tree->name, "Stmt") == 0){
                Translate_Stmt(parser_tree);
            }
            else if (strcmp(parser_tree->name, "FunDec") == 0){
                Translate_FuncDec(parser_tree);
            }
            else if (strcmp(parser_tree->name, "CompSt") == 0){
                Translate_CompSt(parser_tree);
            }
            ST* node_child = parser_tree->node_head;
            while(node_child != NULL){
                dfs_ir(node_child);
                node_child = node_child->next;
            }
        }
    }
}


void IRGeneration_main(ST* parser_tree, char* url){
    dfs_ir(parser_tree);
    print_ir(ir_list, url);
}