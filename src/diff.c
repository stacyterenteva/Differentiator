#include "diff.h"
#include "common_funcs.h"
#include <math.h>

tree_node_t* diff(tree_node_t* node)
{
    assert(node);

    // TODO: use switch
    if (node->type == TYPE_VAR) {
        return NUM(1);
    }
    else if (node->type == TYPE_NUM) {
        return NUM(0);
    }
    else if (node->type == TYPE_OP) {
        // TODO: dsl for copy_tree(node->left)
        //TODO: ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

        tree_node_t* left = NULL;
        tree_node_t* right = NULL;

        switch ((int) node->val) {
            case FUNC_ADD:
                left = copy_tree(node->left);
                right = copy_tree(node->right);

                return ADD(diff(left), diff(right));
            case FUNC_SUB:
                left = copy_tree(node->left);
                right = copy_tree(node->right);

                return SUB(diff(left), diff(right));
            case FUNC_DIV: {
                left = copy_tree(node->left);
                right = copy_tree(node->right);

                tree_node_t* right1 = copy_tree(right);
                tree_node_t* right2 = copy_tree(right);
                return DIV(SUB(MUL(diff(left), right), MUL(diff(right), left)), MUL(right1, right2));
            }
            case FUNC_MUL:
                left = copy_tree(node->left);
                right = copy_tree(node->right);

                return ADD(MUL(diff(left), right), MUL(diff(right), left));
            case FUNC_SIN: {
                right = copy_tree(node->right);

                return MUL(COS(right), diff(right));
            }
            case FUNC_COS: {
                right = copy_tree(node->right);

                return MUL(MUL(SIN(right), NUM(-1)), diff(right));
            }
            case FUNC_POW: {
                right = copy_tree(node->right);
                left = copy_tree(node->left);

                if (is_var(node->left) && is_num(node->right)) {
                    return MUL(MUL(right, POW(left, right->val - 1)), diff(left));
                }
                else if (is_num(node->left) && is_var(node->right)) {
                    right = copy_tree(node->right);
                    left = copy_tree(node->left);
                    tree_node_t* node_copy = copy_tree(node);

                    return MUL(MUL(node_copy, LN(left)), diff(right));
                }
                else if (is_var(node->left) && is_var(node->right)) {
                    right = copy_tree(node->right);
                    left = copy_tree(node->left);

                    tree_node_t* right_new = copy_tree(right);

                    tree_node_t* node_copy = copy_tree(node);
//TODO pupupu
                    return MUL(node_copy, ADD(MUL(diff(left), LN(right_new)), MUL(left, DIV(diff(right), right))));
                }
                break;
            }
            case FUNC_SH: {
                right = copy_tree(node->right);

                return MUL(CH(right), diff(right));
            }
            case FUNC_CH:{
                right = copy_tree(node->right);

                return MUL(SH(right), diff(right));
            }
            case FUNC_ARCSIN: {
                right = copy_tree(node->right);

                return MUL(DIV(NUM(1), POW(SUB(NUM(1), POW(right, 2)), 0.5)), diff(right));
            }
            case FUNC_ARCCOS: {
                right = copy_tree(node->right);

                return MUL(NUM(-1), MUL(DIV(NUM(1), POW(SUB(NUM(1), POW(right, 2)), 0.5)), diff(right)));
            }
            case FUNC_LOG: {

                if (is_num(node->left) && is_var(node->right)) {
                    right = copy_tree(node->right);
                    left = copy_tree(node->left);
                    tree_node_t* node_copy = copy_tree(node);

                    return DIV(MUL(node_copy, LN(left)), diff(right));
                }
                /*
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

                    return MUL(node_copy, ADD(MUL(diff(left), LN(right_new)), MUL(left, DIV(diff(right), right))));
                } */
            }
                break;
            default:
                printf("Unknown comand\n");
                printf("num of_comand: %d\n", (int) node->val);
                break;
        }
    }

    return NULL;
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





