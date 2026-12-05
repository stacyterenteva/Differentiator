#include "transformations.h"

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
    if (node->val.op == FUNC_MUL || node->val.op == FUNC_POW) {
        is_neutral_in_right = is_num(node->right) && is_equal(node->right->val.num, 1);
        is_neutral_in_left = is_num(node->left) && is_equal(node->left->val.num, 1);
    }
    else if (node->val.op == FUNC_SUB || node->val.op == FUNC_ADD) {
        is_neutral_in_right = is_num(node->right) && is_equal(node->right->val.num, 0);
        is_neutral_in_left = is_num(node->left) && is_equal(node->left->val.num, 0);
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
    int num_of_arguments = list_of_funcs[node->val.op].num_of_arguments;


    bool condition_for_one_argument_funcs = (node->val.op != FUNC_FACTORIAL && num_of_arguments == 1 && is_num(node->right));
    bool condition_for_two_argument_funcs = (num_of_arguments == 2 && is_num(node->right) && is_num(node->left));

    return condition_for_one_argument_funcs || condition_for_two_argument_funcs;

}


//TODO: count_func to struct(maybe)
double count_node(tree_node_t* node)
{
    assert(node);

    if (node->type == TYPE_NUM) {
        return node->val.num;
    }

    int num_of_arguments = list_of_funcs[node->val.op].num_of_arguments;

    if ((num_of_arguments == 1 && is_num(node->right)) || (num_of_arguments == 2 && is_num(node->right) && is_num(node->left))) {
        switch (node->val.op) {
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
                return sin(count_node(node->right));
            case FUNC_COS:
                return cos(count_node(node->right));
            case FUNC_POW:
                return pow(count_node(node->right), count_node(node->left));
            default:
                printf("Unknown comand in count node: %d\n", node->type);
                break;
        }
    }

    return 0;
}

int erase_special_nodes(tree_node_t** node)
{
    assert(node);

    bool is_num_in_left = true;
    bool is_zero_mul = true;
    tree_node_t* new_node = *node;
    static int state_of_erase = 0;

    assert(new_node);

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
    assert(node);
    assert(is_num_in_left);
    assert(is_zero_mul);

    bool is_neutral_in_right = false;
    bool is_neutral_in_left = false;

    if (!is_op(node)) {
        return false;
    }
    //TODO: think about this
    if (node->val.op == FUNC_MUL || node->val.op == FUNC_DIV) {

        //bool is_zero_in_right = is_num(node->right)
        if ((is_num(node->right) && (is_equal(node->right->val.num, 0) || is_equal(node->right->val.num, -0))) || (is_num(node->left) && (is_equal(node->left->val.num, 0) || is_equal(node->left->val.num, -0)))) {
            *is_zero_mul = true;
            return true;
        }
    }
    else if (node->val.op == FUNC_POW) {
        is_neutral_in_right = is_num(node->right) && is_equal(node->right->val.num, 0);
        is_neutral_in_left = is_num(node->left) && is_equal(node->left->val.num, 0);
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
        (*func)->val.num = argument;
    }

    return;
}

double count_func_value_without_copy(tree_node_t* func, double argument)
{
    substitute_value(&func, argument);

    count_constant_nodes(&func);

    double func_value = func->val.num;
    destroy_node(func);

    return func_value;
}

double count_func_value(tree_node_t* user_expression, double value)
{
    tree_node_t* user_expression_copy = copy_tree(user_expression);
    value = count_func_value_without_copy(user_expression_copy, value);

    return value;
}

int convert_add_negative_to_sub(tree_node_t** node)
{

    //TODO rename for each func, or think about common name
    static int state_of_erase = 0;

    if ((*node)->left != NULL) {
        convert_add_negative_to_sub(&(*node)->left);
    }

    if ((*node)->right != NULL) {
        convert_add_negative_to_sub(&(*node)->right);
    }

    if ((*node)->type == TYPE_OP && (*node)->val.op == FUNC_ADD && (*node)->right->val.op < 0)
    {
        state_of_erase++;

        assert((*node)->left);
        assert((*node)->right);

        (*node)->right->val.num *= -1;
        (*node)->val.op = FUNC_SUB;
    }

    return state_of_erase;
}
