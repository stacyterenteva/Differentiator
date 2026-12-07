#include "binary_tree.h"
#include "dsl.h"
#include "common_funcs.h"
#include "parser.h"

const int MAX_OP_LEN = 10;

void link_right(tree_node_t* parent, tree_node_t* child)
{
    assert(parent);
    assert(child);

    parent->right = child;
    child->parent = parent;
}

void link_left(tree_node_t* parent, tree_node_t* child)
{
    assert(parent);
    assert(child);

    parent->left = child;
    child->parent = parent;
}

tree_node_t* create_node(type_t type, val_t val, tree_node_t* left, tree_node_t* right)
{
    tree_node_t* node = (tree_node_t*) calloc(1, sizeof(tree_node_t));
    *node = {.type = type, .val = val, .left = left, .right = right};
    return node;
}

void convert_into_text(tree_node_t* node, FILE* file)
{
    assert(node);

    if (file == NULL) {
        file = stdout;
    }

    fprintf(file, "(");

    switch (node->type) {
        case TYPE_OP: {
            fprintf(file, "<%s> ", list_of_funcs[node->val.op].func_name);
            break;
        }
        case TYPE_NUM: {
            fprintf(file, "<%lg> ", node->val.num);
            break;
        }
        case TYPE_VAR: { //TODO: list_of_vars in main
            //fprintf(file, "<%s> ", list_of_vars[node->val.var].var_name);
            fprintf(file, "<%s> ", "x");
            break;
        }
        default:
            break;
    }
    if (node->left != NULL) {
        convert_into_text(node->left, file);
    }
    if (node->right != NULL) {
        convert_into_text(node->right, file);
    }
    fprintf(file, ")");
    return;
}

// full_rework
tree_node_t* read_tree(FILE* file) // подумать над тем чем отличается от просто чтения другого дереваю Попробовать найти общие части
{
    if (file == NULL) {
        printf("Error: read tree don't get correct file, program should be stopped\n");
        return NULL;
    }

    tree_node_t* parent = NULL;
    int ch = fgetc(file);

    if (ch == '(') {
        char* string = (char*) calloc(100, sizeof(char)); //FIXME magic num
        read_phrase(string, file);

        bool is_comand = false;
        int num_of_comand = 0;

        for (int i = 0; i < NUM_OF_FUNCS; i++) {
            if (strcmp(string, list_of_funcs[i].func_name) == 0) {
                parent = create_node(TYPE_OP, {list_of_funcs[i].func_num}, NULL, NULL);

                is_comand = true;
                num_of_comand = i;

                break;
            }
        }

        if (!is_comand) {

            if (strcmp("x", string) == 0) {
                parent = create_node(TYPE_VAR, (val_t) {.var = 0}, NULL, NULL);
            }
            else {
                parent = create_node(TYPE_NUM, (val_t) {.num = atoi(string)}, NULL, NULL);
            }
        }

        free(string);

        ch = fgetc(file); //read space
        ch = fgetc(file); //read brace

        if (ch == ')') {
            return parent;
        }
        ungetc(ch, file);

        tree_node_t* child = read_tree(file);
        if (is_op(parent) && (list_of_funcs[num_of_comand].num_of_arguments == 1)) {
            link_right(parent, child);
        }
        else {
            link_left(parent, child);

            child = read_tree(file);
            link_right(parent, child);
        }

        ch = fgetc(file);

        if (ch == ')') {
            return parent;
        }
        ungetc(ch, file);
    }

    return parent;
}

tree_node_t* read_expression_tree(vars_t* vars, line_t* line)
{
    tree_node_t* node = get_e(vars, line);
    if (line->string[line->current_char] != '$') {
        printf("Error: %d\n", line->current_char);
        node = NULL;
    }
    line->current_char++;

    return node;
}

void tree_dump(tree_node_t* node, FILE* graph, vars_t vars)
{
    assert(node);
    assert(graph);

    node_dump(node, graph, vars);

    if (node->left != NULL)
    {
        fprintf(graph, "    node%p->node%p\n", node, node->left);
        tree_dump(node->left, graph, vars);
    }

    if (node->right != NULL)
    {
        fprintf(graph, "    node%p->node%p\n", node, node->right);
        tree_dump(node->right, graph, vars);
    }

    return;
}


#ifdef ON_DEBUG

void node_dump(tree_node_t* node, FILE* graph)
{
    assert(node);

    switch (node->type) {
        case TYPE_OP:
            fprintf(graph, "    node%p [shape=Mrecord, style=filled, fillcolor=\"#ba0aae\", color=\"#250228\", label=\"{ptr = %p | val = %lg | type = %s | {left = %p | right = %p | parent = %p}}\"];\n", node, node, node->val, "OP",  node->left, node->right, node->parent);
            break;
        case TYPE_NUM:
            fprintf(graph, "    node%p [shape=Mrecord, style=filled, fillcolor=\"#ba0aae\", color=\"#250228\", label=\"{ptr = %p | val = %lg | type = %s | {left = %p | right = %p | parent = %p}}\"];\n", node, node, node->val, "NUM",  node->left, node->right, node->parent);
            break;
        case TYPE_VAR:
            fprintf(graph, "    node%p [shape=Mrecord, style=filled, fillcolor=\"#ba0aae\", color=\"#250228\", label=\"{ptr = %p | val = %lg | type = %s | {left = %p | right = %p | parent = %p}}\"];\n", node, node, node->val, "VAR",  node->left, node->right, node->parent);
            break;
        default:
            break;
    }
}

#else

void node_dump(tree_node_t* node, FILE* graph, vars_t vars)
{
    assert(node);

    switch (node->type) {
        case TYPE_OP: {
            const char* op = list_of_funcs[node->val.op].func_name;
            fprintf(graph, "    node%p [shape=circle, style=filled, fillcolor=\"#dbef2a\", label = \"%s\"];\n", node, op);
            break;
        }
        case TYPE_NUM:
            fprintf(graph, "    node%p [shape=square, style=filled, fillcolor=\"#05bfee\", label= %lg];\n", node, node->val.num);
            break;
        case TYPE_VAR: {  //TODO: list of vars in main
            const char* var = vars.list_of_vars[node->val.var].var_name;
            //const char* var = "x";
            fprintf(graph, "    node%p [shape=invtriangle, style=filled, fillcolor=\"#ba0aae\", label= %s];\n", node, var);
            break;
        }
        default:
            break;
    }
}

#endif

void dump(tree_node_t* node, vars_t vars) // FIXME не относится к древу
{
    assert(node);

    static int counter = 0;
    counter++;

    char file_name[100] = {};
    snprintf(file_name, 100, "dump/graph%d.dot", counter);

    FILE* graph = fopen(file_name, "w");
    assert(graph);

    fprintf(graph, "digraph {\n");
    tree_dump(node, graph, vars);
    fprintf(graph, "}\n");
    fclose(graph);
    char temp[100] = {};
    snprintf(temp, 100, "dot -Tsvg dump/graph%d.dot -o dump/graph%d.svg", counter, counter);
    system(temp);
}

void destroy_tree(tree_node_t* root)
{
    assert(root);

    if (root->left != NULL) {
        destroy_tree(root->left);
    }

    if (root->right != NULL) {
        destroy_tree(root->right);
    }

    destroy_node(root);
    return;
}

void destroy_node(tree_node_t* node)
{
    if (node == NULL) {
        return;
    }

    free(node);
    node = NULL;
}

tree_node_t* copy_node(tree_node_t* node)
{
    return create_node(node->type, node->val, NULL, NULL);
}

tree_node_t* copy_tree(tree_node_t* node_old)
{
    // assert(node_old);

    if (node_old == NULL) {
        return NULL;
    }

    tree_node_t* node_new = copy_node(node_old);

    if (node_old->left != NULL) {
        link_left(node_new, copy_tree(node_old->left));
    }

    if (node_old->right != NULL) {
        link_right(node_new, copy_tree(node_old->right));
    }

    return node_new;
}

