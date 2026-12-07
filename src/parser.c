#include "parser.h"
#include "binary_tree.h"
#include "dsl.h"
#include "common_funcs.h"

tree_node_t* read_expression_tree(vars_t* vars, line_t* line);

int main() {

    char* string = (char*) calloc(MAX_STRLEN, sizeof(char));
    scanf("%s", string);
    line_t line = {string, 0};

    var_t* list_of_vars = (var_t*) calloc(MAX_NUM_OF_VARS, sizeof(var_t));
    vars_t vars = {list_of_vars, 0};

    tree_node_t* node = read_expression_tree(&vars, &line);

    if (node == NULL) {
        printf("Incorrect tree\n");
        return 1;
    }

    dump(node);

    destroy_tree(node);
    free(string);
    for (int i = 0; i < vars.num_of_vars; i++) {
        free(vars.list_of_vars[i].var_name);
    }
}

tree_node_t* get_n(line_t* line) {  //TODO: do something with 0
    int val = 0;  //TODO: double and NAN
    while ('0' <= line->string[line->current_char] && line->string[line->current_char] <= '9') {
        val = val * 10 + line->string[line->current_char] - '0';
        line->current_char++;
    }

    return NUM(val);
}

tree_node_t* get_d(vars_t* vars, line_t* line)
{
    tree_node_t* val1 = get_func(vars, line);
    while (line->string[line->current_char] == '^')
    {
        int op = line->string[line->current_char];
        line->current_char++;
        tree_node_t* val2 = get_func(vars, line);
        val1 = POW(val1, val2);
    }

    return val1;
}

tree_node_t* get_v(vars_t* vars, line_t* line)
{
    int offset = 0;

    printf("current char = %c\n", line->string[line->current_char]);

    char* var = (char*) calloc(MAX_STRLEN, sizeof(char));
    sscanf(line->string + line->current_char, "%[A-Za-z]%n", var, &offset);
    line->current_char += offset;

    printf("%d\n", offset);
    printf("var = %s\n", var);

    vars->list_of_vars[vars->num_of_vars].var_name = var;
    vars->list_of_vars[vars->num_of_vars].var_num = vars->num_of_vars;

    vars->num_of_vars++;

    return VAR(vars->num_of_vars - 1);
}

tree_node_t* get_e(vars_t* vars, line_t* line)
{
    tree_node_t* val1 = get_t(vars, line);
    printf("after geting var\n");
    while (line->string[line->current_char] == '+' || line->string[line->current_char] == '-')
    {
        //line->current_char++;
        int op = line->string[line->current_char];
        printf("char = %d\n", line->current_char);
        line->current_char++;
        tree_node_t* val2 = get_t(vars, line);
        if (op == '+') {
            val1 = ADD(val1, val2);
        }
        else {
            val1 = SUB(val1, val2);
        }
    }

    return val1;
}

tree_node_t* get_t(vars_t* vars, line_t* line)
{
    tree_node_t* val1 = get_d(vars, line);
    while (line->string[line->current_char] == '*' || line->string[line->current_char] == '/')
    {
        int op = line->string[line->current_char];
        line->current_char++;
        tree_node_t* val2 = get_d(vars, line);
        if (op == '*') {
            val1 = MUL(val1, val2);
        }
        else {
            val1 = DIV(val1, val2);
        }
    }

    return val1;
}

tree_node_t* get_p(vars_t* vars, line_t* line)
{
    if (line->string[line->current_char] == '(') {
        line->current_char++;
        tree_node_t* val = get_e(vars, line);
        assert(line->string[line->current_char] == ')');
        line->current_char++;
        return val;
    }
    else {
        tree_node_t* element = get_n(line);
        if (element->val.num == 0) {
            element = get_v(vars, line);
        }

        return element;
    }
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

tree_node_t* get_func(vars_t* vars, line_t* line)
{
    bool is_func = 0;
    int func = -1;

    int offset = 0;

    char* func_name = (char*) calloc(MAX_STRLEN, sizeof(char));
    sscanf(line->string + line->current_char, "%[A-Za-z]%n", func_name, &offset);
    line->current_char += offset;

    for (int i = 0; i < NUM_OF_FUNCS; i++) {
        if (list_of_funcs[i].num_of_arguments == 1 && strcmp(list_of_funcs[i].func_name, func_name) == 0) {
            is_func = 1;
            func = i;
            break;
        }
    }

    if  (is_func)
    {
    tree_node_t* val = get_p(vars, line);

    switch (func) {
        case FUNC_SIN:
            val = SIN(val);
            break;
        case FUNC_COS:
            val = COS(val);
            break;
        case FUNC_TG:
            val = TG(val);
            break;
        case FUNC_CTG:
            val = CTG(val);
            break;
        case FUNC_ARCSIN:
            val = ARCSIN(val);
            break;
        case FUNC_ARCCOS:
            val = ARCCOS(val);
            break;
        case FUNC_ARCTG:
            val = ARCTG(val);
            break;
        case FUNC_LN:
            val = LN(val);
            break;
        default:
            break;
    }
    return val;
    }
    else {
        line->current_char -= offset;
        return get_p(vars, line);
    }
}

