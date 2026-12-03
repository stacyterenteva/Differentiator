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
#define CH(val1) create_node(TYPE_OP, FUNC_CH, NULL, val1)
#define SH(val1) create_node(TYPE_OP, FUNC_SH, NULL, val1)
#define EXP(val1) create_node(TYPE_OP, FUNC_EXP, NULL, val1)

#define COPY_L(val1) copy_tree(val1->left)
#define COPY_R(val1) copy_tree(val1->right)
#define COPY(val1) copy_tree(val1)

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
    {FUNC_ADD,       "+",       2, "+"},
    {FUNC_SUB,       "-",       2, "-"},
    {FUNC_MUL,       "*",       2, " \\cdot"},
    {FUNC_DIV,       "/",       2, "\\frac{"},
    {FUNC_SIN,       "sin",     1, " \\sin"},
    {FUNC_COS,       "cos",     1, " \\cos"},
    {FUNC_TG,        "tg",      1, " \\tan"},
    {FUNC_CTG,       "ctg",     1, " \\cot"},
    {FUNC_ARCSIN,    "arcsin",  1, " \\arcsin"},
    {FUNC_ARCCOS,    "arccos",  1, " \\arccos"},
    {FUNC_ARCTG,     "arctg",   1, " \\arctan"},
    {FUNC_ARCCTG,    "arcctg",  1, " \\arccot"},
    {FUNC_SH,        "sh",      1, " \\sinh"},
    {FUNC_CH,        "ch",      1, " \\cosh"},
    {FUNC_EXP,       "exp",     1, " \\exp"},
    {FUNC_POW,       "^",       2, "^"},
    {FUNC_LOG,       "log",     2, " \\log_"},
    {FUNC_LN,        "ln",      1, " \\ln"},
    {FUNC_FACTORIAL, "!",       1, "!"}
};

const int NUM_OF_FUNCS = sizeof(list_of_funcs) / sizeof(func_t);

struct var_t
{
    const char* var_name;
    int var_num;
};


//TODO dynamic amount var
const var_t list_of_vars[] =
{
    {"x", 0},
    {"y", 1},
    {"z", 2},
    {"u", 3},
    {"v", 4}
};

//TODO: use enum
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
