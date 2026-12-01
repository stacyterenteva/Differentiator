#ifndef DSL_H
#define DSL_H
#include "binary_tree.h"

#define NUM(val) create_node(TYPE_NUM, val, NULL, NULL)
#define VAR(val) create_node(TYPE_VAR, val, NULL, NULL)
#define ADD(val1, val2) create_node(TYPE_OP, FUNC_ADD, val1, val2)
#define SUB(val1, val2) create_node(TYPE_OP, FUNC_SUB, val1, val2)
#define MUL(val1, val2) create_node(TYPE_OP, FUNC_MUL, val1, val2)
#define DIV(val1, val2) create_node(TYPE_OP, FUNC_DIV, val1, val2)
#define SIN(val1) create_node(TYPE_OP, FUNC_SIN, NULL, val1)
#define COS(val1) create_node(TYPE_OP, FUNC_COS, NULL, val1)
#define POW(val1, val2) create_node(TYPE_OP, FUNC_POW, val1, NUM(val2))
#define LOG(val1, val2) create_node(TYPE_OP, FUNC_LOG, val1, val2)
#define LN(val1) create_node(TYPE_OP, FUNC_LN, NULL, val1)
#define FACTORIAL(val1) create_node(TYPE_OP, FUNC_FACTORIAL, val1, NULL)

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

struct func_t
{
    func_num_t func_num;
    const char* func_name;
    int num_of_arguments;
    const char* name_for_tex;
};


const func_t list_of_funcs[] = {
    {FUNC_ADD, "+", 2},
    {FUNC_SUB, "-", 2},
    {FUNC_MUL, "*", 2,  "\\cdot"},
    {FUNC_DIV, "/", 2},
    {FUNC_SIN, "SIN", 1, " \\sin"},
    {FUNC_COS, "COS", 1, " \\cos"},
    {FUNC_TG, "TG", 1, " \\tan"},
    {FUNC_CTG, "CTG", 1},
    {FUNC_ARCSIN, "ARCSSIN", 1},
    {FUNC_ARCCOS, "ARCCOS", 1},
    {FUNC_ARCTG, "ARCTG", 1},
    {FUNC_ARCCTG, "ARCCTG", 1},
    {FUNC_SH, "SH", 1},
    {FUNC_CH, "CH", 1},
    {FUNC_EXP, "EXP", 1},
    {FUNC_POW, "^", 2},
    {FUNC_LOG, "LOG", 2},
    {FUNC_LN, "ln", 1},
    {FUNC_FACTORIAL, "!", 1}
};

const int NUM_OF_FUNCS = sizeof(list_of_funcs) / sizeof(func_t);

struct var_t
{
    const char* var_name;
    int var_num;
};

const var_t list_of_vars[] =
{
    {"x", 0},
    {"y", 1},
    {"z", 2},
    {"u", 3},
    {"v", 4}
};

enum VARS {
    VAR_X,
    VAR_Y,
    VAR_Z,
    VAR_U,
    VAR_V
};

bool is_num(tree_node_t* node);
bool is_var(tree_node_t* node);
bool is_op(tree_node_t* node);

#endif /* DSL_H */
