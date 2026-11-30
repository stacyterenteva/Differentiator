#include "diff.h"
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
         //FIXME надо ли явно закладываться на то, что обязательно используем копию? Если закладвыемся то как-то явно

        tree_node_t* left = NULL;
        tree_node_t* right = NULL;

        switch ((int) node->val) {
            case FUNC_ADD:
                left = copy_tree(node->left);
                right = copy_tree(node->right);

                return ADD(MUL(diff(left), right), MUL(diff(right), left));
            case FUNC_SUB:
                left = copy_tree(node->left);
                right = copy_tree(node->right);

                return SUB(MUL(diff(left), right), MUL(diff(right), left));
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

int erase_neutral_nodes(tree_node_t** node)
{
    bool is_num_in_left = true;
    tree_node_t* new_node = *node;
    static int state_of_erase = 0;

    if (new_node->left != NULL) {
        erase_neutral_nodes(&(*node)->left);
    }

    if (new_node->right != NULL) {
        erase_neutral_nodes(&(*node)->right);
    }

    if (is_neutral_node(*node, &is_num_in_left))
    {
        state_of_erase++;

        assert((*node)->left);
        assert((*node)->right);

        if (!is_num_in_left) {
            new_node = copy_tree((*node)->left);
        }
        else {
            new_node = copy_tree((*node)->right);
        }

        destroy_tree((*node)->right);
        destroy_tree((*node)->left);
        destroy_node(*node);

        *node = new_node;
    }

    return state_of_erase;
}

bool is_neutral_node(tree_node_t* node, bool* is_num_in_left)
{

    bool is_neutral_in_right = false;
    bool is_neutral_in_left = false;

    if (!is_op(node)) {
        return false;
    }
    if ((int) node->val == FUNC_MUL || (int) node->val == FUNC_POW) {
        is_neutral_in_right = is_num(node->right) && is_equal(node->right->val, 1);
        is_neutral_in_left = is_num(node->left) && is_equal(node->left->val, 1);
    }
    else if ((int) node->val == FUNC_SUB || (int) node->val == FUNC_ADD) {
        is_neutral_in_right = is_num(node->right) && is_equal(node->right->val, 0);
        is_neutral_in_left = is_num(node->left) && is_equal(node->left->val, 0);
    }

    if (is_neutral_in_left) {
        *is_num_in_left = true;
        return true;
    }

    else if (is_neutral_in_right) {
        *is_num_in_left = false;
        return true;
    }

    return false;
}

int count_constant_nodes(tree_node_t** node)
{
    assert(node);

    tree_node_t* new_node = *node;
    static int state_of_erase = 0;

    if (new_node->left != NULL) {
        count_constant_nodes(&(*node)->left);
    }

    if (new_node->right != NULL) {
        count_constant_nodes(&(*node)->right);
    }

    if (is_constant_node(*node))
    {
        state_of_erase++;

        double temp = count_node(*node);

        new_node = NUM(temp);

        destroy_node((*node)->right);
        destroy_node((*node)->left);
        destroy_node(*node);

        *node = new_node;
    }

    return state_of_erase;
}

bool is_constant_node(tree_node_t* node)
{
    if (!is_op(node)) {
        return false;
    }
    int num_of_arguments = list_of_funcs[(int) node->val].num_of_arguments;


    bool condition_for_one_argument_funcs = (num_of_arguments == 1 && is_num(node->right));
    bool condition_for_two_argument_funcs = (num_of_arguments == 2 && is_num(node->right) && is_num(node->left));

    return condition_for_one_argument_funcs || condition_for_two_argument_funcs;

}

double count_node(tree_node_t* node)
{
    assert(node);

    if (node->type == TYPE_NUM || node->type == TYPE_VAR) {
        return node->val;
    }

    int num_of_arguments = list_of_funcs[(int) node->val].num_of_arguments;

    if ((num_of_arguments == 1 && is_num(node->right)) || (num_of_arguments == 2 && is_num(node->right) && is_num(node->left))) {
        switch ((int) node->val) {
            case FUNC_ADD:
                return count_node(node->left) + count_node(node->right);
                break;
            case FUNC_SUB:
                return count_node(node->left) - count_node(node->right);
                break;
            case FUNC_MUL:
                return count_node(node->left) * count_node(node->right);
                break;
            case FUNC_DIV:
                return count_node(node->left) / count_node(node->right);
                break;
            case FUNC_SIN:
                //FIXME union or do smth with double
                return (int) sin(count_node(node->right));
            case FUNC_COS:
                return (int) cos(count_node(node->right));
            default:
                printf("Unknown comand: %d\n", node->type);
                break;
        }
    }

    return 0;
}

int erase_special_nodes(tree_node_t** node)
{
    bool is_num_in_left = true;
    bool is_zero_mul = true;
    tree_node_t* new_node = *node;
    static int state_of_erase = 0;

    if (new_node->left != NULL) {
        erase_special_nodes(&(*node)->left);
    }

    if (new_node->right != NULL) {
        erase_special_nodes(&(*node)->right);
    }

    if (is_special_node(*node, &is_num_in_left, &is_zero_mul))
    {
        state_of_erase++;

        if (is_zero_mul) {
            new_node = NUM(0);
        }

        else if (!is_num_in_left) {
            new_node = NUM(0);
        }
        else {
            new_node = NUM(1);
        }

        destroy_tree((*node)->right);
        destroy_tree((*node)->left);
        destroy_node(*node);


        *node = new_node;
    }

    return state_of_erase;
}

bool is_special_node(tree_node_t* node, bool* is_num_in_left, bool* is_zero_mul)
{

    bool is_neutral_in_right = false;
    bool is_neutral_in_left = false;

    if (!is_op(node)) {
        return false;
    }
    if ((int) node->val == FUNC_MUL) {
        if ((is_num(node->right) && is_equal(node->right->val, 0)) || (is_num(node->left) && is_equal(node->left->val, 0))) {
            *is_zero_mul = true;
            return true;
        }
    }
    else if ((int) node->val == FUNC_POW) {
        is_neutral_in_right = is_num(node->right) && is_equal(node->right->val, 0);
        is_neutral_in_left = is_num(node->left) && is_equal(node->left->val, 0);
    }
    if (is_neutral_in_left) {
        *is_num_in_left = true;
        return true;
    }
    else if (is_neutral_in_right) {
        *is_num_in_left = false;
        return true;
    }

    return false;
}

tree_node_t* take_n_derivative(tree_node_t* root, int n)
{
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

int factorial(int n)
{
    if (n == 1) {
        return 1;
    }

    return n * factorial(n - 1);
}

void substitute_value(tree_node_t** func, double argument)
{

    if ((*func)->left != NULL) {
        substitute_value(&(*func)->left, argument);
    }
    if ((*func)->right != NULL) {
        substitute_value(&(*func)->right, argument);
    }

    if ((*func)->type == TYPE_VAR) {
        (*func)->type = TYPE_NUM;
        (*func)->val = argument;
    }

    return;
}

double count_func_value_without_copy(tree_node_t* func, double argument)
{
    substitute_value(&func, argument);

    count_constant_nodes(&func);

    double func_value = func->val;
    destroy_node(func);

    return func_value;
}

double count_func_value(tree_node_t* user_expression, double value)
{
    tree_node_t* user_expression_copy = copy_tree(user_expression);
    value = count_func_value_without_copy(user_expression_copy, value);

    return value;
}

tree_node_t* arrange_in_row(tree_node_t* func, int n)
{
    assert(func);

    if (n == 1) {
        return NUM(count_func_value(func, 0));
    }

    else {
        tree_node_t* n_derivate = take_n_derivative(func, n - 1);
        double n_derivate_value = count_func_value(n_derivate, 0);
        destroy_tree(n_derivate);

        return ADD(arrange_in_row(func, n - 1), MUL(DIV(NUM(n_derivate_value), NUM(factorial(n - 1))), POW(VAR(0), n - 1)));
    }
}


//TODO: new file for common funcs
bool is_equal(double a, double b)
{
    return (fabs(a - b) < EPS);
}





