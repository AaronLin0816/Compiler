#include "syntax-tree.h"
ST* new_node(char* name, char* val, int line_num, int flag){
    ST* node = (ST*)malloc(sizeof(ST));
    strcpy(node->name, name);
    if (strcmp(node->name, "INT") == 0){
        node->real_val.val_int = atoi(val);
    }
    else if (strcmp(node->name, "FLOAT") == 0){
        node->real_val.val_float = atof(val);
    }
    else{
        strcpy(node->real_val.id, val);
        //printf("%s: %s\n", node->name, node->real_val.id);
    }
    node->line_num = line_num;
    node->child_num = 0;
    node->visited = 0;
    node->parent = NULL;
    node->node_head = NULL;
    node->node_tail = NULL;
    node->next = NULL;
    node->is_final = flag;
    return node;
}

void insert_node(ST* parent, ST* node){
    if (parent != NULL){
        if (node != NULL){
            //printf("lines: %d\n", node->line_num);
            //printf("parent: %s, node: %s\n", parent->name, node->name);
            if (parent->node_head == NULL){
                parent->node_head = node;
                parent->node_tail = node;
            }
            else{
                parent->node_tail->next = node;
                parent->node_tail = node;
            }
            parent->child_num++;
            node->parent = parent;
        }
    }
}

void print_tree(ST* parser_tree, int depth){
    if (parser_tree != NULL){
        for (int i = 0; i < depth * 2; i++){
            printf(" ");
        }
        if (parser_tree->is_final == 1){
            if (strcmp(parser_tree->name, "ID") == 0){
                printf("%s: %s\n",parser_tree->name ,parser_tree->real_val.id);
            }
            else if (strcmp(parser_tree->name, "TYPE") == 0){
                printf("%s: %s\n",parser_tree->name ,parser_tree->real_val.id);
            }
            else if (strcmp(parser_tree->name, "INT") == 0){
                printf("%s: %d\n",parser_tree->name ,parser_tree->real_val.val_int);
            }
            else if (strcmp(parser_tree->name, "FLOAT") == 0){
                printf("%s: %f\n",parser_tree->name ,parser_tree->real_val.val_float);
            }
            else{
                printf("%s\n", parser_tree->name);
            }
        }
        else{
            printf("%s (%d)\n", parser_tree->name, parser_tree->line_num);
        }
    }
    ST* curr = parser_tree->node_head;
    if (curr != NULL){
        int num = parser_tree->child_num;
        int index = 0;
        while(index < num && curr != NULL){
            print_tree(curr, depth+1);
            curr = curr->next;
            index++;
        }
    }
    
    
}