#ifndef SYNTAX_TREE
#define SYNTAX_TREE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct syntax_tree
{
    char name[32];
    int line_num;
    int child_num;
    int is_final;
    int visited;
    union 
    {
        int val_int;
        char id[32];
        float val_float;
    }real_val;
    struct syntax_tree* parent;
    struct syntax_tree* node_head;
    struct syntax_tree* node_tail;
    struct syntax_tree* next;
}ST;

ST* new_node(char* name, char* val, int line_num, int flag);
void insert_node(ST* parent, ST* node);
void print_tree(ST* parser_tree, int depth);
#endif
