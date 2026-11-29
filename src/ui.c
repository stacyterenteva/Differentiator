#include "ui.h"
#include <stdlib.h>

FILE* open_file(const char* filename, const char* mode)
{
    assert(filename);

    FILE* file = fopen(filename, mode);

    if (file == NULL) {
        perror("Error: ");
    }

    return file;
}

void write_beginning_of_file(FILE* report)
{
    fprintf(report, "\\documentclass[12pt, a4paper]{article}\n"
                   "\\usepackage[utf8]{inputenc}\n"
                   "\\usepackage[T2A]{fontenc}\n"
                   "\\usepackage[russian]{babel}\n"
                   "\\usepackage[left=2.5cm, right=2.5cm, top=2cm, bottom=2cm]{geometry}\n"
                   "\\usepackage{amsmath}\n"
                   "\\usepackage{parskip}\n\n"

                   "\\begin{document}\n"
                   "\\section*{Test dump}\n\n");
}

void write_end_of_file(FILE* report)
{
    fprintf(report, "\\end{document}\n");
}

void text_dump(tree_node_t* node, char* expression_string)
{
    assert(node);

    if (is_op(node) && node->val == FUNC_DIV) {
        strcat(expression_string, "\\frac{");
        text_dump(node->left, expression_string);

        strcat(expression_string, "}{");
        text_dump(node->right, expression_string);

        strcat(expression_string, "}");
        return;
    }

    else {

        //fprintf(file, "("))
        strcat(expression_string, " ");

        if (node->left != NULL) {
            text_dump(node->left, expression_string);
        }

        switch (node->type) {
            case TYPE_OP: {
                if (node->val == FUNC_MUL) {
                    strcat(expression_string, " \\cdot");
                }

                else if (node->val == FUNC_SIN) {
                     strcat(expression_string, " \\sin");
                }
                else if (node->val == FUNC_COS) {
                    strcat(expression_string, " \\cos");
                }
                else if (node->val == FUNC_TG) {
                    strcat(expression_string, " \\tan");
                }
                else if (node->val == FUNC_LN) {
                    strcat(expression_string, " \\ln");
                }

                else {
                    strcat(expression_string, list_of_funcs[node->val].func_name);
                }
                break;
            }
            case TYPE_NUM: {
                char num_to_string[MAX_STRLEN] = {};
                snprintf(num_to_string, MAX_STRLEN, "%d", node->val);

                strcat(expression_string, num_to_string);
                break;
            }
            case TYPE_VAR: {
                strcat(expression_string, list_of_vars[node->val].var_name);
                break;
            }
            default:
                break;
        }

        if (node->right != NULL) {
            text_dump(node->right, expression_string);
        }
        //fprintf(file, ")")
        strcat(expression_string, " ");
        return;
    }
}



void write_middle_of_file(FILE* report, char** array_of_trees, int counter_of_expressions)
{
    for (int i = 0; i < counter_of_expressions; i++) {
        fprintf(report, "$$");

        fprintf(report, "%s\n", array_of_trees[i]);

        fprintf(report, "$$");
        fprintf(report, "\n\n");
    }
}



