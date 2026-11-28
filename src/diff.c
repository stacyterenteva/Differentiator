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
        tree_node_t* left = copy_tree(node->left);
        tree_node_t* right = copy_tree(node->right);
        tree_node_t* node_copy = copy_tree(node);

        switch (node->val) {
            case FUNC_ADD:
                return ADD(MUL(diff(left), right), MUL(diff(right), left));
            case FUNC_SUB:
                return SUB(diff(left), diff(right));
            case FUNC_DIV: {
                tree_node_t* right1 = copy_tree(right);
                tree_node_t* right2 = copy_tree(right);
                return DIV(SUB(MUL(diff(left), right), MUL(diff(right), left)), MUL(right1, right2));
            }
            case FUNC_MUL:
                return ADD(MUL(diff(left), right), MUL(diff(right), left));
            case FUNC_SIN:
                return MUL(COS(right), diff(right));
            case FUNC_COS:
                return MUL(MUL(SIN(right), NUM(-1)), diff(right));
            case FUNC_POW: {
                if (is_var(node->left) && is_num(node->right)) {
                    return MUL(MUL(NUM(right->val), POW(left, right->val - 1)), diff(left));
                }
                else if (is_num(node->left) && is_var(node->right)) {
                    return MUL(MUL(node_copy, LN(left)), diff(right));
                }
                else if (is_var(node->left) && is_var(node->right)) {
                    tree_node_t* right_new = copy_tree(right);
                    tree_node_t* left_new = copy_tree(left);
                    return MUL(node_copy, ADD(MUL(diff(left_new), LN(right)), MUL(left, DIV(diff(right_new), right))));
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

void text_dump(tree_node_t* node, FILE* file)
{
    assert(node);

    if (is_op(node) && node->val == FUNC_DIV) {
        printf("DIV\n");
        fprintf(file, "\\frac{");
        text_dump(node->left, file);
        fprintf(file, "}{");
        text_dump(node->right, file);
        fprintf(file, "}");
        return;
    }

    else {

        //fprintf(file, "(");
        fprintf(file, " ");

        if (node->left != NULL) {
            text_dump(node->left, file);
        }

        switch (node->type) {
            case TYPE_OP: {
                if (node->val == FUNC_MUL) {
                    fprintf(file, " \\cdot");
                }

                else if (node->val == FUNC_SIN) {
                    fprintf(file, " \\sin");
                }
                else if (node->val == FUNC_COS) {
                    fprintf(file, " \\cos");
                }
                else if (node->val == FUNC_TG) {
                    fprintf(file, " \\tan");
                }
                else if (node->val == FUNC_LN) {
                    fprintf(file, " \\ln");
                }

                else {
                    fprintf(file, "%s", list_of_funcs[node->val].func_name);
                }
                break;
            }
            case TYPE_NUM: {
                fprintf(file, "%d", node->val);
                break;
            }
            case TYPE_VAR: {
                fprintf(file, "%c", list_of_vars[node->val].var_name);
                break;
            }
            default:
                break;
        }

        if (node->right != NULL) {
            text_dump(node->right, file);
        }
        //fprintf(file, ")");
        fprintf(file, " ");
        return;
    }
}

int erase_neutral_nodes(tree_node_t** node)
{
    bool is_num_in_left = true;
    tree_node_t* new_node = *node;
    static int state_of_erase = 0;

    if (is_neutral_node(*node, &is_num_in_left))
    {
        state_of_erase++;
        printf("in cond\n");

        assert((*node)->left);
        assert((*node)->right);


        if (!is_num_in_left) {
            new_node = copy_tree((*node)->left);
        }
        else {
            new_node = copy_tree((*node)->right);
        }

        destroy_node((*node)->right);
        destroy_node((*node)->left);

        *node = new_node;
    }

    if (new_node->left != NULL) {
        erase_neutral_nodes(&(*node)->left);
    }

    if (new_node->right != NULL) {
        erase_neutral_nodes(&(*node)->right);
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

void erase_all_neutral_elements(tree_node_t*** root) {

    int state_of_erase = 0;
    while (true) {
        int new_state_of_erase = erase_neutral_nodes(*root);

        if (state_of_erase == new_state_of_erase) {
            break;
        }
        state_of_erase = new_state_of_erase;
    }
}

void count_all_num_nodes(tree_node_t*** root) {

    int state_of_erase = 0;
    while (true) {
        int new_state_of_erase = count_num_nodes(*root);

        if (state_of_erase == new_state_of_erase) {
            break;
        }
        state_of_erase = new_state_of_erase;
    }
}


int count_num_nodes(tree_node_t** node)
{
    assert(node);

    tree_node_t* new_node = *node;
    static int state_of_erase = 0;

    if (is_num_node(*node))
    {
        state_of_erase++;

        new_node = NUM(count_node(*node));

        destroy_node((*node)->right);
        destroy_node((*node)->left);

        *node = new_node;
    }

    if (new_node->left != NULL) {
        count_num_nodes(&(*node)->left);
    }

    if (new_node->right != NULL) {
        count_num_nodes(&(*node)->right);
    }

    return state_of_erase;
}

bool is_num_node(tree_node_t* node)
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

        destroy_node((*node)->right);
        destroy_node((*node)->left);

        *node = new_node;
    }

    if (new_node->left != NULL) {
        erase_special_nodes(&(*node)->left);
    }

    if (new_node->right != NULL) {
        erase_special_nodes(&(*node)->right);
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

void erase_all_special_nodes(tree_node_t*** root) {

    int state_of_erase = 0;
    while (true) {
        int new_state_of_erase = erase_special_nodes(*root);

        if (state_of_erase == new_state_of_erase) {
            break;
        }

        state_of_erase = new_state_of_erase;
    }
}






