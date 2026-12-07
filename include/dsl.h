#ifndef DSL_H
#define DSL_H
#include "binary_tree.h"

#define NUM(val) create_node(TYPE_NUM, (val_t) {.num = val}, NULL, NULL)
#define VAR(val) create_node(TYPE_VAR, (val_t) {.var = val}, NULL, NULL)
#define ADD(val1, val2) create_node(TYPE_OP, (val_t) {.op = FUNC_ADD}, val1, val2)
#define SUB(val1, val2) create_node(TYPE_OP, (val_t) {.op = FUNC_SUB}, val1, val2)
#define MUL(val1, val2) create_node(TYPE_OP, (val_t) {.op = FUNC_MUL}, val1, val2)
#define DIV(val1, val2) create_node(TYPE_OP, (val_t) {.op = FUNC_DIV}, val1, val2)
#define SIN(val1) create_node(TYPE_OP, (val_t) {.op = FUNC_SIN}, NULL, val1)
#define COS(val1) create_node(TYPE_OP, (val_t) {.op = FUNC_COS}, NULL, val1)
#define POW(val1, val2) create_node(TYPE_OP, (val_t) {.op = FUNC_POW}, val1, val2)
#define LOG(val1, val2) create_node(TYPE_OP, (val_t) {.op = FUNC_LOG}, val1, val2)
#define LN(val1) create_node(TYPE_OP, (val_t) {.op = FUNC_LN}, NULL, val1)
#define FACTORIAL(val1) create_node(TYPE_OP, (val_t) {.op = FUNC_FACTORIAL}, val1, NULL)
#define CH(val1) create_node(TYPE_OP, (val_t) {.op = FUNC_CH}, NULL, val1)
#define SH(val1) create_node(TYPE_OP, (val_t) {.op = FUNC_SH}, NULL, val1)
#define EXP(val1) create_node(TYPE_OP, (val_t) {.op = FUNC_EXP}, NULL, val1)
#define TG(val1) create_node(TYPE_OP, (val_t) {.op = FUNC_TG}, NULL, val1)
#define CTG(val1) create_node(TYPE_OP, (val_t) {.op = FUNC_CTG}, NULL, val1)
#define ARCSIN(val1) create_node(TYPE_OP, (val_t) {.op = FUNC_ARCSIN}, NULL, val1)
#define ARCCOS(val1) create_node(TYPE_OP, (val_t) {.op = FUNC_ARCCOS}, NULL, val1)
#define ARCTG(val1) create_node(TYPE_OP, (val_t) {.op = FUNC_ARCTG}, NULL, val1)

#define COPY_L(val1) copy_tree(val1->left)
#define COPY_R(val1) copy_tree(val1->right)
#define COPY(val1) copy_tree(val1)

const int MAX_NUM_OF_VARS = 50;

struct var_t
{
    char* var_name;
    int var_num;
};

// TODO: dynamic amount var

struct vars_t
{
    var_t* list_of_vars;
    int num_of_vars;
};

/* inline var_t list_of_vars[] =
{
    {"x", VAR_X}
}; */

struct func_t
{
    func_num_t func_num;
    const char* func_name;
    int num_of_arguments;
    const char* name_for_tex;
    tree_node_t* (*diff_func) (tree_node_t* node);
};

tree_node_t* diff_add(tree_node_t* node);
tree_node_t* diff_sub(tree_node_t* node);
tree_node_t* diff_mul(tree_node_t* node);
tree_node_t* diff_div(tree_node_t* node);
tree_node_t* diff_sin(tree_node_t* node);
tree_node_t* diff_cos(tree_node_t* node);
tree_node_t* diff_tg(tree_node_t* node);
tree_node_t* diff_ctg(tree_node_t* node);
tree_node_t* diff_arcsin(tree_node_t* node);
tree_node_t* diff_arccos(tree_node_t* node);
tree_node_t* diff_arctg(tree_node_t* node);
tree_node_t* diff_arcctg(tree_node_t* node);
tree_node_t* diff_sh(tree_node_t* node);
tree_node_t* diff_ch(tree_node_t* node);
tree_node_t* diff_exp(tree_node_t* node);
tree_node_t* diff_pow(tree_node_t* node);
tree_node_t* diff_log(tree_node_t* node);

const func_t list_of_funcs[] = {
    {FUNC_ADD,       "+",       2, "+",         diff_add},
    {FUNC_SUB,       "-",       2, "-",         diff_sub},
    {FUNC_MUL,       "*",       2, " \\cdot",   diff_mul},
    {FUNC_DIV,       "/",       2, " \\frac{",  diff_div},
    {FUNC_SIN,       "sin",     1, " \\sin",    diff_sin},
    {FUNC_COS,       "cos",     1, " \\cos",    diff_cos},
    {FUNC_TG,        "tg",      1, " \\tan",    diff_tg},
    {FUNC_CTG,       "ctg",     1, " \\cot",    diff_ctg},
    {FUNC_ARCSIN,    "arcsin",  1, " \\arcsin", diff_arcsin},
    {FUNC_ARCCOS,    "arccos",  1, " \\arccos", diff_arccos},
    {FUNC_ARCTG,     "arctg",   1, " \\arctan", diff_arctg},
    {FUNC_ARCCTG,    "arcctg",  1, " \\arccot", diff_arcctg},
    {FUNC_SH,        "sh",      1, " \\sinh",   diff_sh},
    {FUNC_CH,        "ch",      1, " \\cosh",   diff_ch},
    {FUNC_EXP,       "exp",     1, " \\exp",    diff_exp},
    {FUNC_POW,       "^",       2, "^",         diff_pow},
    {FUNC_LOG,       "log",     2, " \\log_",   diff_log},
    {FUNC_LN,        "ln",      1, " \\ln"},
    {FUNC_FACTORIAL, "!",       1, "!"}
};

const int NUM_OF_FUNCS = sizeof(list_of_funcs) / sizeof(func_t);

bool is_num(tree_node_t* node);
bool is_var(tree_node_t* node);
bool is_op(tree_node_t* node);

#endif /* DSL_H */
