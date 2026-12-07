#ifndef BINARY_TREE_H
#define BINARY_TREE_H

#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <string.h>

enum type_t
{
    TYPE_OP,
    TYPE_NUM,
    TYPE_VAR
};

enum func_num_t
{
    FUNC_ADD,
    FUNC_SUB,
    FUNC_MUL,
    FUNC_DIV,
    FUNC_SIN,
    FUNC_COS,
    FUNC_TG,
    FUNC_CTG,
    FUNC_ARCSIN,
    FUNC_ARCCOS,
    FUNC_ARCTG,
    FUNC_ARCCTG,
    FUNC_SH,
    FUNC_CH,
    FUNC_EXP,
    FUNC_POW,
    FUNC_LOG,
    FUNC_LN,
    FUNC_FACTORIAL
};

union val_t
{
    func_num_t op;
    double num;
    int var;
};

struct var_t
{
    char* var_name;
    int var_num;
};

struct vars_t
{
    var_t* list_of_vars;
    int num_of_vars;
};

struct line_t
{
    const char* string;
    int current_char;
};

struct tree_node_t
{
    type_t type;
    val_t val;
    tree_node_t* left;
    tree_node_t* right;
    tree_node_t* parent;
};

struct tree_t
{
    tree_node_t root;
};

tree_node_t* create_node(type_t type, val_t val, tree_node_t* left, tree_node_t* right);
void destroy_tree(tree_node_t* root);
void destroy_node(tree_node_t* node);

void link_right(tree_node_t* parent, tree_node_t* child);
void link_left(tree_node_t* parent, tree_node_t* child);

void node_dump(tree_node_t* node, FILE* graph, vars_t vars);
void tree_dump(tree_node_t* node, FILE*  graph, vars_t vars);
void dump(tree_node_t* node, vars_t vars);

void convert_into_text(tree_node_t* node, FILE* file);
tree_node_t* read_tree(FILE* file);

tree_node_t* read_expression_tree(vars_t* vars, line_t* line);

tree_node_t* copy_tree(tree_node_t* node_old);
tree_node_t* copy_node(tree_node_t* node);

#endif /* BINARY_TREE_H */
