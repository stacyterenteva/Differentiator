#include "ui.h"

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

/*
void write_middle_of_file(FILE* report, array_of_trees)
{
    dump(array_of_trees);
} */

void write_end_of_file(FILE* report)
{
    fprintf(report, "\\end{document}\n");
}

void text_dump(tree_node_t* node, FILE* file) // точно зависит от дифференицрования? Или логично вынести?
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



