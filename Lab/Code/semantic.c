#include "semantic.h"
extern F_node* currFunction;
extern int id_structure;
 //create Type
Type Type_basic(int basic_num){
    Type t = (Type)malloc(sizeof(type));
    t->kind = BASIC;
    t->u.basic = basic_num;
    return t;
}


Type Type_array(ST* VarDec, char* type_name){
    //VarDec and Type as argument
    Type t = (Type)malloc(sizeof(type));
    ST* node = VarDec;
    int first = 1;
    Type curr = t;
    while(node->child_num > 1){
        if (first == 1){
            Type basicType;
            if (type_name == "int"){
                basicType = Type_basic(1);
            }
            else if (type_name == "float"){
                basicType = Type_basic(2);
            }
            else{
                S_node* struct_node = get_structure(type_name);
                basicType = struct_node->type;
            }
            curr->u.array.elem = basicType;
            first = 0;
        }
        curr->kind = ARRAY;
        int num = getDownTarget(node, 1, 2)->real_val.val_int;
        curr->u.array.size = num;
        if (getDownTarget(node, 1, 0)->child_num > 1){
            Type t_next = (Type)malloc(sizeof(type));
            t_next->u.array.elem = curr;
            curr = t_next;
        }
        node = getDownTarget(node, 1, 0);
    }
    return curr;
}


Type Type_structure(ST* DefList){
    //DefList as argument
    ST* curr = DefList;
    Type t = (Type)malloc(sizeof(type));
    t->kind = STRUCTURE;
    FieldList head = NULL;
    FieldList tail = NULL;
    while(curr != NULL){
        ST* Def = getDownTarget(curr, 1, 0);
        ST* Specifier = getDownTarget(Def, 1, 0);
        ST* SpecifierStruct = getDownTarget(Specifier, 1, 0);
        char* type_name = getTypeFromSpe(Specifier);
        S_node* field_type;
        if (SpecifierStruct->child_num > 2){
            tackle_Struct(Def);
            if (type_name == NULL){
                type_name = "None";
            }
        }

        field_type = get_structure(type_name);
        
        if (field_type == NULL){
            printf("Error type 17 at line %d: Undefined Type!\n", Specifier->line_num);
            return NULL;
        }
        ST* DecList = getDownTarget(Specifier, 0, 1);
        while(DecList != NULL){
            FieldList field = (FieldList)malloc(sizeof(Field));
            field->tail = NULL;
            ST* Dec = getDownTarget(DecList, 1, 0);
            ST* VarDec = getDownTarget(Dec, 1, 0);
            char* name = getVarDecName(VarDec);
            if (Dec->child_num > 1 || (redefined_var(name) == 1 && strcmp(name, "None") != 0)){
                printf("Error type 15 at line %d: Field define error!\n", Dec->line_num);
                return NULL;
            }
            field->name = name;
            field->type_name = type_name;
            if (VarDec->child_num == 1){
                field->type = field_type->type;
                field->dims = 0;
                insert_var(name, type_name, VarDec->line_num, 0);
            }
            else{
                field->type = Type_array(VarDec, field_type->name);
                field->dims = getVarDecDms(VarDec);
                insert_array(name, type_name, field->type, field->dims, VarDec->line_num, 0);
            }
            if (head == NULL){
                head = field;
                tail = field;
            }
            else{
                tail->tail = field;
                tail = field;
            }
            if (DecList->child_num == 1){
                break;
            }
            else{
                DecList = getDownTarget(DecList, 1, 2);
            }
        }
        curr = getDownTarget(curr, 1, 1);
    }
    Type struct_type = (Type)malloc(sizeof(type));
    struct_type->kind = STRUCTURE;
    struct_type->u.structure = head;
    return struct_type;
}





//tackle the nodes in ExtDef
void tackle_ExtDef(ST* ExtDef_node){
    currFunction = NULL;
    ST* child_node = getDownTarget(ExtDef_node, 1, 1);
    int flag = 0;
    if(child_node != NULL){
        if (strcmp(child_node->name, "ExtDecList") == 0){
            tackle_ExtDec(ExtDef_node);
        }
        else if (strcmp(child_node->name, "FunDec") == 0){
            tackle_Func(ExtDef_node);
        }
        else if (strcmp(child_node->name, "SEMI") == 0){
            tackle_Struct(ExtDef_node);
        }
    }
}


void tackle_ExtDec(ST* ExtDec_node){
    ST* specifier = getDownTarget(ExtDec_node, 1, 0);
    ST* specifier_child = getDownTarget(specifier, 1, 0);
    char* type_name = getTypeFromSpe(specifier);
    if (specifier_child->child_num > 2){
        tackle_Struct(ExtDec_node);
        if (type_name == NULL){
            type_name = "None";
        }
    }
    
    S_node* struc_node = get_structure(type_name);
    if (struc_node == NULL){
        printf("Error type 17 at line %d: Undefined Type!\n", ExtDec_node->line_num);
        return;
    }
    ST* ExtDecList = getDownTarget(ExtDec_node, 1, 1);
    while(ExtDecList != NULL){
            ST* currVarDec = getDownTarget(ExtDecList, 1, 0);
            char* name = getVarDecName(currVarDec);
            int line = currVarDec->line_num;
            if (redefined_var(name) == 1){
                printf("Error type 3 at line %d: var redefined!\n", line);
            }
            if (currVarDec->child_num == 1){
                insert_var(name, type_name, line, 0);
            }
            else{
                Type t = Type_array(currVarDec, type_name);
                int dims = getVarDecDms(currVarDec);
                insert_array(name, type_name, t, dims, line, 0);
            }
            if (ExtDecList->child_num == 1){
                return;
            }
            else{
                ExtDecList = getDownTarget(ExtDecList, 1, 2);
            }
        }
}


void tackle_Struct(ST* Struct_node){
    ST* Specifier = getDownTarget(Struct_node, 1, 0);
    ST* Node = getDownTarget(Specifier, 2, 1);
    ST* DefList;
    char* struct_name;
    int size = 0;
    if (strcmp(Node->name, "LC") == 0){
        struct_name = "None";
        DefList = getDownTarget(Node, 0, 1);
    }
    else{
        struct_name = getDownTarget(Node, 1, 0)->real_val.id;
        DefList = getDownTarget(Node, 0, 2);
    }
    if (redefined_var(struct_name) == 1 && strcmp(struct_name, "None") != 0){
        printf("Error type 16 at line %d: Struct redefined!\n", Specifier->line_num);
        return;
    }
    Type struct_type = Type_structure(DefList);
    if (struct_type == NULL){
        return;
    }
    //get size
    size = get_struct_size(struct_type);
    insert_structure(struct_name, struct_type, Specifier->line_num, size);
}

int get_struct_size(Type strc_type){
    FieldList curr = strc_type->u.structure;
    int res = 0;
    while(curr != NULL){
        char* curr_field_type = curr->type_name;
        S_node* field_type_node = get_structure(curr_field_type);
        if (curr->dims == 0){
            res += field_type_node->size;
        }
        else{
            //only 1 dims
            res += get_array_size(curr_field_type, curr->type);
        }
        curr = curr->tail;
    }
    return res;
}

int get_array_size(char* type_name, Type array_type){
    S_node* curr_type = get_structure(type_name);
    int base_size = curr_type->size;
    int num = array_type->u.array.size;
    return base_size * num;
}

void tackle_Func(ST* Func_node){
    ST* specifier = getDownTarget(Func_node, 1, 0);
    char* type_name = getTypeFromSpe(specifier);
    S_node* struc_node = get_structure(type_name);
    int def = 0;
    if (strcmp(getDownTarget(Func_node, 1, 2)->name, "CompSt") == 0){
        def = 1;
    }
    if (struc_node == NULL){
        printf("Error type 17 at line %d: Undefined Type!\n", specifier->line_num);
        return;
    }
    ST* FunDec = getDownTarget(specifier, 0, 1);
    char* func_name = getDownTarget(FunDec, 1, 0)->real_val.id;
    P_node* Param_head = NULL;
    P_node* Param_tail = NULL;
    if (FunDec->child_num > 3){
        ST* VarList = getDownTarget(FunDec, 1, 2);
        while(VarList != NULL){
            ST* ParamDec = getDownTarget(VarList, 1, 0);
            ST* Param_Spe = getDownTarget(ParamDec, 1, 0);
            ST* Param_VarDec = getDownTarget(Param_Spe, 0, 1);
            P_node* curr_pnode = (P_node*)malloc(sizeof(P_node));
            curr_pnode->next = NULL;
            curr_pnode->name = getVarDecName(Param_VarDec);
            if (redefined_var(curr_pnode->name) == 1){
                printf("Error type 3 at line %d: Var redefined!\n", Param_VarDec->line_num);
                return;
            }
            curr_pnode->type = getTypeFromSpe(Param_Spe);
            S_node* judge = get_structure(curr_pnode->type);
            if (judge == NULL){
                printf("Error type 17 at line %d: Undefined Type!\n", Param_VarDec->line_num);
                return;
            }
            if (Param_VarDec->child_num == 1){
                curr_pnode->dims = 0;
            }
            else{
                curr_pnode->dims = getVarDecDms(Param_VarDec);
            }
            if (Param_head == NULL){
                Param_head = curr_pnode;
                Param_tail = curr_pnode;
            }
            else{
                Param_tail->next = curr_pnode;
                Param_tail = curr_pnode;
            }
            if (VarList->child_num == 1){
                break;
            }
            else{
                VarList = getDownTarget(VarList, 1, 2);
            }
        }
    }
    if (def == 0){
        if (redefined_func(func_name) == 1){
            F_node* Func_in_table = get_func_node(func_name);
            if (strcmp(type_name, Func_in_table->ret_type) != 0 ||
                cmpP_node(Func_in_table->param_head, Param_head) == 0){
                printf("Error type 19 at line %d: Declaration conflication!\n", Func_node->line_num);
            }
        }
        else{
            insert_func(func_name, def, Func_node->line_num, type_name, Param_head);
        }
    }
    else{
        if (redefined_func(func_name) == 1){
            F_node* Func_in_table = get_func_node(func_name);
            if (Func_in_table->def_flag == 0){
                if (strcmp(type_name, Func_in_table->ret_type) != 0 ||
                    cmpP_node(Func_in_table->param_head, Param_head) == 0){
                    printf("Error type 19 at line %d: Declaration conflication!\n", Func_node->line_num);
                    return;
                }
                Func_in_table->param_head = Param_head;
                Func_in_table->def_flag = 1;
            }
            else{
                printf("Error type 4 at line %d: Function redefined!\n", Func_node->line_num);
                return;
            }
        }
        else{
            insert_func(func_name, def, Func_node->line_num, type_name, Param_head);
        }
        currFunction = get_func_node(func_name);
    }
    
}


//tackle the nodes in Def
void tackle_Def(ST* Def_node){
    ST* Specifier = getDownTarget(Def_node, 1, 0);
    ST* specifier_child = getDownTarget(Specifier, 1, 0);
    char* Def_type = getTypeFromSpe(Specifier);
    if (specifier_child->child_num > 2){
        tackle_Struct(Def_node);
        if (Def_type == NULL){
            Def_type = "None";
        }
    }
    
    if (get_structure(Def_type) == NULL){
        printf("Error type 17 at line %d: Undefined Type!\n", Def_node->line_num);
        return;
    }
    ST* DecList = getDownTarget(Def_node, 1, 1);
    while(DecList != NULL){
        ST* Dec = getDownTarget(DecList, 1, 0);
        tackle_Dec(Dec, Def_type);
        if (DecList->child_num == 1){
            break;
        }
        else{
            DecList = getDownTarget(DecList, 1, 2);
        }
    }
}

void tackle_Dec(ST* Dec, char* Def_type){
    ST* VarDec = getDownTarget(Dec, 1, 0);
    char* name = getVarDecName(VarDec);
    if (redefined_var(name) == 1){
        printf("Error type 3 at line %d: Var redefined!\n", VarDec->line_num);
        return;
    }
    if (Dec->child_num == 1){
        if (VarDec->child_num == 1){
            insert_var(name, Def_type, Dec->line_num, 0);
        }
        else{
            Type t = Type_array(VarDec, Def_type);
            int dims = getVarDecDms(VarDec);
            insert_array(name, Def_type, t, dims, Dec->line_num, dims);
        }
    }
    else{
        ST* Exp = getDownTarget(Dec, 1, 2);
        E_type* exp_type = tackle_Exp(Exp);
        if (exp_type != NULL){
            int curr_dims = 0;
            Type t;
            if (VarDec->child_num > 1){
                t = Type_array(VarDec, Def_type);
                curr_dims = getVarDecDms(VarDec);
            }
            if (strcmp(exp_type->type_name, Def_type) != 0 || exp_type->dims != curr_dims){
                printf("Error type 5 at line %d: Can't assign!\n", Exp->line_num);
                return;
            }
            if (VarDec->child_num == 1){
                insert_var(name, Def_type, Exp->line_num, 1);
            }
            else{
                insert_array(name, Def_type, t, curr_dims, Exp->line_num, 1);
            }
        }
    }
    
}


//tackle the nodes in Exp
E_type* tackle_Exp(ST* Exp_node){
    if (strcmp(getDownTarget(Exp_node, 1, 0)->name, "LP") == 0){
        return tackle_Exp(getDownTarget(Exp_node, 1, 1));
    }
    else if (Exp_node->child_num == 1){
        return tackle_base(Exp_node);
    }
    else if (strcmp(getDownTarget(Exp_node, 1, 0)->name, "MINUS") == 0 || 
        strcmp(getDownTarget(Exp_node, 1, 1)->name, "PLUS") == 0 || 
        strcmp(getDownTarget(Exp_node, 1, 1)->name, "MINUS") == 0 ||
        strcmp(getDownTarget(Exp_node, 1, 1)->name, "STAR") == 0 ||
        strcmp(getDownTarget(Exp_node, 1, 1)->name, "DIV") == 0){
        return tackle_Althm(Exp_node);
    }
    else if (strcmp(getDownTarget(Exp_node, 1, 1)->name, "AND") == 0 ||
        strcmp(getDownTarget(Exp_node, 1, 1)->name, "OR") == 0 ||
        strcmp(getDownTarget(Exp_node, 1, 1)->name, "RELOP") == 0 ||
        strcmp(getDownTarget(Exp_node, 1, 0)->name, "NOT") == 0){
            return tackle_Logic(Exp_node);
        }
    else if (strcmp(getDownTarget(Exp_node, 1, 1)->name, "ASSIGNOP") == 0){
        return tackle_Assign(Exp_node);
    }
    else if (strcmp(getDownTarget(Exp_node, 1, 1)->name, "DOT") == 0){
        return tackle_Strct(Exp_node);
    }
    else if (strcmp(getDownTarget(Exp_node, 1, 0)->name, "ID") == 0){
        return tackle_Invoke(Exp_node);
    }
    else if (strcmp(getDownTarget(Exp_node, 1, 1)->name, "LB") == 0){
        return tackle_Array(Exp_node);
    }
}

E_type* tackle_base(ST* base_exp){
    E_type* e = (E_type*)malloc(sizeof(E_type));
        if (strcmp(getDownTarget(base_exp, 1, 0)->name, "INT") == 0){
            e->dims = 0;
            e->type_name = "int";
            e->val_def = 1;
            e->left = 0;
        }
        else if (strcmp(getDownTarget(base_exp, 1, 0)->name, "FLOAT") == 0){
            e->dims = 0;
            e->type_name = "float";
            e->val_def = 1;
            e->left = 0;
        }
        else{
            char* ID = getDownTarget(base_exp, 1, 0)->real_val.id;
            A_node* var_array = get_array_node(ID);
            T_node* var = get_symble_node(ID);
            P_node* param = currFunction != NULL ? get_param_node(ID, currFunction->param_head) : NULL;
            if (param != NULL){
                e->dims = param->dims;
                e->left = 1;
                e->type_name = param->type;
                e->val_def = 1;
            }
            else if (var_array != NULL){
                e->dims = var_array->dims;
                e->type_name = var_array->Elem_Type;
                e->val_def = var_array->def;
                e->left = 1;
            }
            else if (var != NULL){
                e->dims = 0;
                e->type_name = var->type;
                e->val_def = var->defined;
                e->left = 1;
            }
            else{
                printf("Error type 1 at line %d: Var undefiend!\n", base_exp->line_num);
                return NULL;
            }
        }
        return e;
}

E_type* tackle_Assign(ST* Assign_exp){
    ST* exp_left = getDownTarget(Assign_exp, 1, 0);
    ST* exp_right = getDownTarget(Assign_exp, 1, 2);
    E_type* e_left = tackle_Exp(exp_left);
    E_type* e_right = tackle_Exp(exp_right);
    if (e_left != NULL && e_right != NULL){
        if (e_left->left == 0){
            printf("Error type 6 at line %d: Exp has no left value!\n", Assign_exp->line_num);
            return NULL;
        }
        if (strcmp(e_left->type_name, e_right->type_name) != 0 || e_left->dims != e_right->dims){
            printf("Error type 5 at line %d: Can't assign!\n", Assign_exp->line_num);
            return NULL;
        }
        return e_right;
    }
    return NULL;

}

E_type* tackle_Logic(ST* Logic_exp){
    if (strcmp(getDownTarget(Logic_exp, 1, 0)->name, "NOT") == 0){
        E_type* not_e = tackle_Exp(getDownTarget(Logic_exp, 1, 1));
        if (not_e == NULL){
            return NULL;
        }
        if (strcmp(not_e->type_name, "int") != 0){
            printf("Error type 7 at line %d: Can't do logical operation!\n", Logic_exp->line_num);
            return NULL;
        }
        return not_e;
    }
    else{
        ST* logic_e1 = getDownTarget(Logic_exp, 1, 0);
        ST* logic_e2 = getDownTarget(Logic_exp, 1, 2);
        E_type* e1 = tackle_Exp(logic_e1);
        E_type* e2 = tackle_Exp(logic_e2);
        if (e1 != NULL && e2 != NULL){
            if (strcmp(e1->type_name, "int") != 0 || strcmp(e2->type_name, "int") != 0){
                printf("Error type 7 at line %d: Can't do logical operation!\n", Logic_exp->line_num);
                return NULL;
            }
            return e1;
        }
        return NULL;
    }
}

E_type* tackle_Althm(ST* Al_exp){
    if (Al_exp->child_num > 2){
        ST *al_e1 = getDownTarget(Al_exp, 1, 0);
        ST *al_e2 = getDownTarget(Al_exp, 1, 2);
        E_type *e1 = tackle_Exp(al_e1);
        E_type *e2 = tackle_Exp(al_e2);
        if (e1 != NULL && e2 != NULL)
        {
            if ((strcmp(e1->type_name, "int") != 0 && strcmp(e1->type_name, "float") != 0) ||
                (strcmp(e2->type_name, "int") != 0 && strcmp(e2->type_name, "float") != 0) ||
                (strcmp(e1->type_name, e2->type_name) != 0) || e1->dims != 0 || e2->dims != 0)
            {
                printf("Error type 7 at line %d: Can't do Algorithm operation!\n", Al_exp->line_num);
                return NULL;
            }
            return e1;
        }
        return NULL;
    }
    else{
        ST* single_exp = getDownTarget(Al_exp, 1, 1);
        E_type* m_e = tackle_Exp(single_exp);
        if (m_e != NULL){
            if (strcmp(m_e->type_name, "int")  == 0 || strcmp(m_e->type_name, "float") == 0){
                return m_e;
            }
            else{
                printf("Error type 7 at line %d: Can't do Algorithm operation!\n", Al_exp->line_num);
                return NULL;
            }
        }
        return NULL;
    }
}

E_type* tackle_Invoke(ST* Invoke_exp){
    char* func_name = getDownTarget(Invoke_exp, 1, 0)->real_val.id;
    F_node* func_node = get_func_node(func_name);
    if (func_node == NULL){
        if (redefined_var(func_name) == 1){
            printf("Error type 11 at line %d: Not a function!\n", Invoke_exp->line_num);
            return NULL;
        }
        else{
            printf("Error type 2 at line %d: Function undefined!\n", Invoke_exp->line_num);
            return NULL;
        }
        
    }
    if (func_node->def_flag == 0){
        printf("Error type 2 at line %d: Function undefined!\n", Invoke_exp->line_num);
        return NULL;
    }
    P_node* param_head = func_node->param_head;
    ST* Args = getDownTarget(Invoke_exp, 1, 2);
    if (strcmp(Args->name, "RP") == 0){
        if (param_head != NULL){
            printf("Error type 9 at line %d: Arguments match error!\n", Invoke_exp->line_num);
            return NULL;
        }
    }
    else{
        while(Args != NULL && param_head != NULL){
            ST* curr_e = getDownTarget(Args, 1, 0);
            E_type* curr_type = tackle_Exp(curr_e);
            if (curr_type == NULL){
                return NULL;
            }
            if (strcmp(curr_type->type_name, param_head->type) != 0 || curr_type->dims != param_head->dims){
                printf("Error type 9 at line %d: Arguments match error!\n", Invoke_exp->line_num);
                return NULL;
            }
            if (Args->child_num == 1){
                Args = NULL;
                param_head = param_head->next;
                break;
            }
            else{
                Args = getDownTarget(Args, 1, 2);
                param_head = param_head->next;
            }
        }
        if (Args != NULL){
            printf("Error type 9 at line %d: Too many arguments!\n", Invoke_exp->line_num);
            return NULL;
        }
        if (param_head != NULL){
            printf("Error type 9 at line %d: Arguments Lack!\n", Invoke_exp->line_num);
            return NULL;
        }
    }
    E_type* ret_e = (E_type*)malloc(sizeof(E_type));
    ret_e->left = 0;
    ret_e->dims = 0;
    ret_e->type_name = func_node->ret_type;
    ret_e->val_def = 1;
    return ret_e;
}

E_type* tackle_Strct(ST* Strct_exp){
    E_type* strct_type = tackle_Exp(getDownTarget(Strct_exp, 1, 0));
    if (strct_type != NULL){
        char* strct_name = strct_type->type_name;
        S_node* strct_node = get_structure(strct_name);
        if (strct_node == NULL || strcmp(strct_node->name, "int") == 0 || strcmp(strct_node->name, "float") == 0){
            printf("Error type 13 at line %d: Not a structure!\n", Strct_exp->line_num);
            return NULL; 
        }
        char* field_id = Strct_exp->node_head->next->next->real_val.id;
        FieldList fieldList = strct_node->type->u.structure;
        int flag = 0;
        while(fieldList != NULL){
            if (strcmp(fieldList->name, field_id) == 0){
                flag = 1;
                break;
            }
            fieldList = fieldList->tail;
        }
        if (flag == 0){
            printf("Error type 14 at line %d: No such field!\n", Strct_exp->line_num);
            return NULL;
        }
        E_type* ret_e = (E_type*)malloc(sizeof(E_type));
        ret_e->dims = fieldList->dims;
        ret_e->left = 1;
        ret_e->type_name = fieldList->type_name;
        ret_e->val_def = 1;
        return ret_e;
    }
    return NULL;
}

void tackle_Return(ST* ret_node){
    ST* Exp = getDownTarget(ret_node, 0, 1);
    E_type* ret_type = tackle_Exp(Exp);
    if (currFunction != NULL){
        if (ret_type != NULL && strcmp(ret_type->type_name, currFunction->ret_type) != 0){
            printf("Error type 8 at line %d: Return type error!\n", ret_node->line_num);
            return;
        }
    }
}

E_type* tackle_Array(ST* array_exp){
    ST* base_exp = getDownTarget(array_exp, 1, 0);
    ST* index_exp = getDownTarget(array_exp, 1, 2);
    E_type* e_base = tackle_Exp(base_exp);
    E_type* e_index = tackle_Exp(index_exp);
    if (e_base != NULL && e_index != NULL){
        if (e_base->dims == 0){
            printf("Error type 10 at line %d: Not an array!\n", array_exp->line_num);
            return NULL;
        }
        if (strcmp(e_index->type_name, "int") != 0){
            printf("Error type 12 at line %d: Array index must be int!\n", array_exp->line_num);
            return NULL;
        }
        E_type* ret_e = (E_type*)malloc(sizeof(E_type));
        ret_e->dims = e_base->dims - 1;
        ret_e->left = 1;
        ret_e->type_name = e_base->type_name;
        ret_e->val_def = e_base->val_def;
        return ret_e;
    }
    return NULL;
}


void dfs(ST* tree_node){
    if (tree_node != NULL){
        if (tree_node->visited == 0){
            tree_node->visited = 1;
            if (strcmp(tree_node->name, "ExtDef") == 0){
                tackle_ExtDef(tree_node);
            }
            else if (strcmp(tree_node->name, "Def") == 0){
                tackle_Def(tree_node);
            }
            else if (strcmp(tree_node->name, "Exp") == 0){
                tackle_Exp(tree_node);
            }
            else if (strcmp(tree_node->name, "RETURN") == 0){
                tackle_Return(tree_node);
            }
            ST* node_child = tree_node->node_head;
            while(node_child != NULL){
                dfs(node_child);
                node_child = node_child->next;
            }
        }
    }
}
void semantic_main(ST* parser_tree){
    dfs(parser_tree);
}