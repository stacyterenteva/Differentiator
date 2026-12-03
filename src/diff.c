#include "diff.h"
#include "common_funcs.h"
#include <math.h>
tree_node_t* diff(tree_node_t* node)
{
    assert(node);
    if (node->type == TYPE_VAR) {
        return NUM(1);
    }
    else if (node->type == TYPE_NUM) {
        return NUM(0);
    }

    if (node->type == TYPE_OP) {
        tree_node_t* (*diff_funcs[]) (tree_node_t* node) = {diff_add, diff_sub, diff_mul, diff_div, diff_sin, diff_cos, diff_tg, diff_ctg, diff_arcsin, diff_arccos, diff_arctg, diff_arcctg, diff_sh, diff_ch, diff_exp, diff_pow, diff_log};
        return diff_funcs[(int) node->val](node);
    }
}

tree_node_t* take_n_derivative(tree_node_t* root, int n)
{
    assert(root);

    tree_node_t* diff_root = copy_tree(root);
    for (int i = 0; i < n; i++) {
        tree_node_t* temp = diff(diff_root);
        destroy_tree(diff_root);

        diff_root = temp;

        count_constant_nodes(&diff_root);
        erase_special_nodes(&diff_root);
        erase_neutral_nodes(&diff_root);
    }
    return diff_root;
}

tree_node_t* diff_num()
{
    return NUM(0);
}

tree_node_t* diff_var()
{
    return NUM(1);
}

tree_node_t* diff_add(tree_node_t* node)
{
    return ADD(diff(COPY_L(node)), diff(COPY_R(node)));
}

tree_node_t* diff_sub(tree_node_t* node)
{
    return SUB(diff(COPY_L(node)), diff(COPY_L(node)));
}

tree_node_t* diff_mul(tree_node_t* node)
{
    return ADD(MUL(diff(COPY_L(node)), COPY_R(node)), MUL(diff(COPY_R(node)), COPY_L(node)));
}

tree_node_t* diff_div(tree_node_t* node)
{
    return DIV(SUB(MUL(diff(COPY_L(node)), COPY_R(node)), MUL(diff(COPY_R(node)), COPY_L(node))), MUL(COPY_R(node), COPY_R(node)));
}

tree_node_t* diff_sin(tree_node_t* node)
{
    return MUL(COS(COPY_R(node)), diff(COPY_R(node)));
}

tree_node_t* diff_cos(tree_node_t* node)
{
    return MUL(MUL(SIN(COPY_R(node)), NUM(-1)), diff(COPY_R(node)));
}

tree_node_t* diff_tg(tree_node_t* node)
{
    //return DIV(NUM(1), POW(COS(diff(COPY_R(node))), NUM(2)));
}

tree_node_t* diff_ctg(tree_node_t* node)
{
    //return DIV(NUM(-1), POW(SIN(diff(COPY_R(node))), NUM(2)));
}

tree_node_t* diff_arcsin(tree_node_t* node)
{
    return MUL(DIV(NUM(1), POW(SUB(NUM(1), POW(COPY_R(node), 2)), 0.5)), diff(COPY_R(node)));
}

tree_node_t* diff_arccos(tree_node_t* node)
{
    return MUL(NUM(-1), MUL(DIV(NUM(1), POW(SUB(NUM(1), POW(COPY_R(node), 2)), 0.5)), diff(COPY_R(node))));
}

tree_node_t* diff_arctg(tree_node_t* node)
{
    //return DIV(NUM(1), ADD(NUM(1), POW(VAR(diff(COPY_R(node))), NUM(2))));
}

tree_node_t* diff_arcctg(tree_node_t* node)
{
    //return MUL(NUM(-1), diff_arctg(COPY_R(node)))
}

tree_node_t* diff_sh(tree_node_t* node)
{
    return MUL(CH(COPY_R(node)), diff(COPY_R(node)));
}

tree_node_t* diff_ch(tree_node_t* node)
{
    return MUL(SH(COPY_R(node)), diff(COPY_R(node)));
}

tree_node_t* diff_exp(tree_node_t* node)
{
    return EXP(diff(COPY_R(node)));
}

tree_node_t* diff_pow(tree_node_t* node)
{
    if (is_var(node->left) && is_num(node->right)) {
                    return MUL(MUL(COPY_R(node), POW(COPY_L(node), COPY_R(node)->val - 1)), diff(COPY_L(node)));
                }
                else if (is_num(node->left) && is_var(node->right)) {
                    return MUL(MUL(COPY(node), LN(COPY_L(node))), diff(COPY_R(node)));
                }
                else if (is_var(node->left) && is_var(node->right)) {
//TODO pupupu
                    return MUL(COPY(node), ADD(MUL(diff(COPY_L(node)), LN(COPY(COPY_R(node)))), MUL(COPY_L(node), DIV(diff(COPY_R(node)), COPY_R(node)))));
                }
}

tree_node_t* diff_log(tree_node_t* node)
{
    if (is_num(node->left) && is_var(node->right)) {
                    return DIV(MUL(COPY(node), LN(COPY_L(node))), diff(COPY_R(node)));
    } /*
                else if (is_var(node->left) && is_num(node->right)) {
                    right = copy_tree(node->right);
                    left = copy_tree(node->left);
                    return MUL(MUL(right, POW(left, right->val - 1)), diff(left));
                }
                else if (is_var(node->left) && is_var(node->right)) {
                    right = copy_tree(node->right);
                    left = copy_tree(node->left);

                    tree_node_t* right_new = copy_tree(right);

                    tree_node_t* node_copy = copy_tree(node);

                    return MUL(node_copy, ADD(MUL(diff(left), LN(right_new)), MUL(left, DIV(diff(right), right)))); */
}





