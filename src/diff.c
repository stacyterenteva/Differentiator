#include "../include/diff.h"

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

        switch (node->val) {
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

                    tree_node_t* right1 = copy_tree(right);
                    tree_node_t* right2 = copy_tree(right);

                    tree_node_t* left_new = copy_tree(left);
                    tree_node_t* node_copy = copy_tree(node);

                    return MUL(node_copy, ADD(MUL(diff(left_new), LN(right1)), MUL(left, DIV(diff(right2), right))));
                }
            }
                break;
            default:
                printf("Unknown comand\n");
                printf("num of_comand: %d\n", node->val);
                break;
        }
    }

    return NULL;
}


/*
tree_node_t* count_num_tree(tree_node_t* node)
{
    assert(node);

    if (
} */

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
    if (node->val == FUNC_MUL || node->val == FUNC_POW) {
        is_neutral_in_right = is_num(node->right) && node->right->val == 1;
        is_neutral_in_left = is_num(node->left) && node->left->val == 1;
    }
    else if (node->val == FUNC_SUB || node->val == FUNC_ADD) {
        is_neutral_in_right = is_num(node->right) && node->right->val == 0;
        is_neutral_in_left = is_num(node->left) && node->left->val == 0;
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

int count_num_nodes(tree_node_t** node)
{
    assert(node);

    tree_node_t* new_node = *node;
    static int state_of_erase = 0;

    if (new_node->left != NULL) {
        count_num_nodes(&(*node)->left);
    }

    if (new_node->right != NULL) {
        count_num_nodes(&(*node)->right);
    }

    if (is_num_node(*node))
    {
        state_of_erase++;

        int temp = count_node(*node);

        new_node = NUM(temp);

        // new_node->type = TYPE_NUM;
        // new_node->val = temp;

        printf("count_node = %d\n", temp);

        destroy_node((*node)->right);
        destroy_node((*node)->left);
        destroy_node(*node);

        *node = new_node;
    }

    return state_of_erase;
}

bool is_num_node(tree_node_t* node) // FIXME name
{
    return is_op(node) && is_num(node->right) && is_num(node->left);
}

int count_node(tree_node_t* node)
{
    assert(node);

    if (node->type == TYPE_NUM || node->type == TYPE_VAR) {
        return node->val;
    }

    else if (is_op(node) && is_num(node->left) && is_num(node->right)) {
        switch (node->val) {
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
    if (node->val == FUNC_MUL) {
        if ((is_num(node->right) && node->right->val == 0) || (is_num(node->left) && node->left->val == 0)) {
            *is_zero_mul = true;
            return true;
        }
    }
    else if (node->val == FUNC_POW) {
        is_neutral_in_right = is_num(node->right) && node->right->val == 0;
        is_neutral_in_left = is_num(node->left) && node->left->val == 0;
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





