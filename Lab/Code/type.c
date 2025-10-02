#include "type.h"

extern T_node* symble_table;
extern T_node* symble_table_tail;
extern F_node* func_table;
extern F_node* func_table_tail;
extern S_node* struc_table;
extern S_node* struc_table_tail;
extern A_node* array_table;
extern A_node* array_table_tail;


//API related to tables
T_node* get_symble_node(char* name){
    T_node* curr = symble_table;
    while(curr != NULL){
        if (strcmp(name, curr->name) == 0){
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}
F_node* get_func_node(char* name){
    F_node* curr = func_table;
    while(curr != NULL){
        if (strcmp(name, curr->name) == 0){
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}


void initial_structure(){
    Type t1 = (Type)malloc(sizeof(type));
    Type t2 = (Type)malloc(sizeof(type));
    t1->kind = BASIC;t2->kind = BASIC;
    t1->u.basic = 1;t2->u.basic = 2;
    S_node* s1 = (S_node*)malloc(sizeof(S_node));
    S_node* s2 = (S_node*)malloc(sizeof(S_node));
    s1->type = t1;s1->name = "int";s1->size = 4;
    s2->type = t2;s2->name = "float";s2->size = 4;
    s1->next = s2;s2->next = NULL;
    struc_table = s1;struc_table_tail = s2;
}

void initial_func(){
    F_node* read_func = (F_node*)malloc(sizeof(F_node));
    F_node* write_func = (F_node*)malloc(sizeof(F_node));
    read_func->def_flag = 1;read_func->first_line = -1;
    read_func->name = "read";read_func->param_head = NULL;
    read_func->ret_type = "int";
    write_func->def_flag = 1;write_func->first_line = -1;
    write_func->name = "write";
    P_node* param = (P_node*)malloc(sizeof(P_node));
    param->dims = 0;param->name = "NULL";
    param->next = NULL;param->type = "int";
    write_func->param_head = param;
    write_func->next = NULL;
    write_func->ret_type = "int";
    read_func->next = write_func;
    func_table = read_func;func_table_tail = write_func;
}

S_node* get_structure(char* name){
    S_node* curr = struc_table;
    while(curr != NULL){
        if (strcmp(name, curr->name) == 0){
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

A_node* get_array_node(char* name){
    A_node* curr = array_table;
    while(curr != NULL){
        if (strcmp(name, curr->name) == 0){
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

S_node* get_structure_byField(char* field_name){
    S_node* strc_head = struc_table;
    while(strc_head != NULL){
        FieldList field_head = strc_head->type->u.structure;
        while(field_head != NULL){
            if (strcmp(field_name, field_head->name) == 0){
                return strc_head;
            }
            field_head = field_head->tail;
        }
        strc_head = strc_head->next;
    }
    return NULL;
}

//Judge if redefined, if so ,return 1
int redefined_var(char* name){
    T_node* var = get_symble_node(name);
    S_node* struc = get_structure(name);
    A_node* array = get_array_node(name);
    if (var == NULL && struc == NULL && array == NULL){
        return 0;
    }
    else{
        return 1;
    }
}
int redefined_func(char* name){
    if (get_func_node(name) == NULL){
        return 0;
    }
    else{
        return 1;
    }
}

//return 0 if different
int cmpP_node(P_node* p1, P_node* p2){
    P_node* curr1 = p1;
    P_node* curr2 = p2;
    while(curr1 != NULL && curr2 != NULL){
        if (strcmp(curr1->type, curr2->type) != 0){
            return 0;
        }
        curr1 = curr1->next;
        curr2 = curr2->next;
    }
    if (curr1 != NULL || curr2 != NULL){
        return 0;
    }
    return 1;
}

void insert_structure(char* name, Type t, int line, int size){
    S_node* s = (S_node*)malloc(sizeof(S_node));
    s->name = name;
    s->type = t;
    s->next = NULL;
    s->size = size;
    struc_table_tail->next = s;
    struc_table_tail = s;

}


void insert_array(char* name, char* Elem_Type, Type type, int dims, int line, int def){
    A_node* node = (A_node*)malloc(sizeof(A_node));
    node->def = def;
    node->dims = dims;
    node->Elem_Type = Elem_Type;
    node->line = line;
    node->name = name;
    node->type = type;
    node->next = NULL;
    if (array_table == NULL){
        array_table = node;
        array_table_tail = node;
    }
    else{
        array_table_tail->next = node;
        array_table_tail = node;
    }
}

void insert_func(char* name, int def_flag, int first_line, char* ret_type, P_node* param_head){
    F_node* node = (F_node*)malloc(sizeof(F_node));
    node->def_flag = def_flag;
    node->first_line = first_line;
    node->name = name;
    node->next = NULL;
    node->param_head = param_head;
    node->ret_type = ret_type;

    if (func_table == NULL){
        func_table = node;
        func_table_tail = node;
    }
    else{
        func_table_tail->next = node;
        func_table_tail = node;
    }
}

void insert_var(char* name, char* t, int line, int def_flag){
    T_node* node = (T_node*)malloc(sizeof(T_node));
    node->name = name;
    node->defined = def_flag;
    node->first_line = line;
    node->type = t;
    node->next = NULL;
    if (symble_table == NULL){
        symble_table = node;
        symble_table_tail = node;
    }
    else{
        symble_table_tail->next = node;
        symble_table_tail = node;
    }
}


char* getVarDecName(ST* VarDec){
    if (VarDec->child_num == 1){
        return getDownTarget(VarDec, 1, 0)->real_val.id;
    }
    else{
        ST* curr = VarDec;
        while(curr->child_num != 1){
            curr = getDownTarget(curr, 1, 0);
        }
        return getDownTarget(curr, 1, 0)->real_val.id;
    }
}


int getVarDecDms(ST* VarDec){
    if (VarDec->child_num == 1){
        return 0;
    }
    else{
        int count = 0;
        ST* curr = VarDec;
        while(curr->child_num != 1){
            curr = getDownTarget(curr, 1, 0);
            count++;
        }
        return count;
    }
}

char* getTypeFromSpe(ST* Specifier){
    char* type_name;
    if (strcmp(getDownTarget(Specifier, 1, 0)->name, "TYPE") == 0){
        type_name = getDownTarget(Specifier, 1, 0)->real_val.id;
    }
    else{
        ST* Tag = getDownTarget(Specifier, 2, 1);
        if (strcmp(Tag->name, "LC") == 0){
            return NULL;
        }
        type_name = getDownTarget(Tag, 1, 0)->real_val.id;
    }
    return type_name;
}

ST* getDownTarget(ST* node, int times, int next_times){
    int buffer = times;
    int next_count = next_times;
    ST* curr = node;
    while(curr != NULL && buffer > 0){
        curr->visited = 1;
        curr = curr->node_head;
        buffer--;
    }
    while(curr != NULL && next_count > 0){
        curr->visited = 1;
        curr = curr->next;
        next_count--;
    }
    if (buffer == 0 && next_count == 0){
        return curr;
    }
    else{
        return NULL;
    }
    
}

void check_func_table(){
    F_node* curr = func_table;
    while(curr != NULL){
        if (curr->def_flag == 0){
            printf("Error type 18 at line %d: Undefined Function!\n", curr->first_line);
        }
        curr = curr->next;
    }
}

P_node* get_param_node(char* name, P_node* head){
    P_node* curr = head;
    while(curr != NULL){
        if (strcmp(curr->name, name) == 0){
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

//show table APIs

void show_Param(P_node* head){
    P_node* curr = head;
    while(curr != NULL){
        printf("name: %s, type: %s, dims: %d\n", curr->name, curr->type, curr->dims);
        curr = curr->next;
    }
}

void show_symble_table(){
    T_node* curr = symble_table;
    while(curr != NULL){
        printf("name: %s, ", curr->name);
        printf("type: %s, line: %d\n",curr->type, curr->first_line);
        curr = curr->next;
    }
}

void show_func_table(){
    F_node* curr = func_table;
    while(curr != NULL){
        printf("func_name: %s ret_type: %s\n", curr->name, curr->ret_type);
        P_node* p_head = curr->param_head;
        int count = 1;
        while(p_head != NULL){
            printf("    ");
            printf("param%d: %s, type: %s\n", count, p_head->name, p_head->type);
            p_head = p_head->next;
            count++;
        }
        curr = curr->next;
    }
}

void show_structure_table(){
    S_node* curr = struc_table;
    while(curr != NULL){
        printf("struct_name = %s\n", curr->name);
        if (strcmp(curr->name, "int") != 0 && strcmp(curr->name, "float") != 0){
            FieldList currField = curr->type->u.structure;
            int count = 1;
            while(currField != NULL){
                printf("    ");
                printf("field%d: %s, Type: %d\n", count, currField->name, currField->type->kind);
                count++;
                currField = currField->tail;
            }
        }
        curr = curr->next;
    }
}

void show_array_table(){
    A_node* curr = array_table;
    while(curr != NULL){
        printf("name: %s, dimesion: %d, elem_type: %s\n", curr->name, curr->dims, curr->Elem_Type);
        curr = curr->next;
    }
}