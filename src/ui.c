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

void text_dump(tree_node_t* node, char* expression_string, const char* divider1, const char* divider2)
{
    assert(node);

    if (is_op(node) && (int) node->val == FUNC_DIV) {
        strcat(expression_string, "\\frac{");
        text_dump(node->left, expression_string, divider1, divider2);

        strcat(expression_string, "}{");
        text_dump(node->right, expression_string, divider1, divider2);

        strcat(expression_string, "}");
        return;
    }

    else {

        //fprintf(file, "(")
        strcat(expression_string, divider1);

        if (node->left != NULL) {
            text_dump(node->left, expression_string, divider1, divider2);
        }

        switch (node->type) {
            case TYPE_OP: {
                if ((int) node->val == FUNC_MUL) {
                    strcat(expression_string, " \\cdot");
                }

                else if ((int) node->val == FUNC_SIN) {
                     strcat(expression_string, " \\sin");
                }
                else if ((int) node->val == FUNC_COS) {
                    strcat(expression_string, " \\cos");
                }
                else if ((int) node->val == FUNC_TG) {
                    strcat(expression_string, " \\tan");
                }
                else if ((int) node->val == FUNC_LN) {
                    strcat(expression_string, " \\ln");
                }
                else if ((int) node->val == FUNC_FACTORIAL) {
                    strcat(expression_string, "!");
                }
                else {
                    strcat(expression_string, list_of_funcs[(int) node->val].func_name);
                }
                break;
            }
            case TYPE_NUM: {
                char num_to_string[MAX_STRLEN] = {};
                snprintf(num_to_string, MAX_STRLEN, "%lg", node->val);

                strcat(expression_string, num_to_string);
                break;
            }
            case TYPE_VAR: {
                strcat(expression_string, list_of_vars[(int) node->val].var_name);
                break;
            }
            default:
                break;
        }

        if (node->right != NULL) {
            text_dump(node->right, expression_string, divider1, divider2);
        }
        //fprintf(file, ")")
        strcat(expression_string, divider2);
        return;
    }
}



void write_middle_of_file(FILE* report, char* dump_string)
{
    fwrite(dump_string, sizeof(char), strlen(dump_string), report);
}

void ai_moment() {
    int phrase_number = rand() % 8;
    switch(phrase_number) {
        case 0:
            printf("Это очень красивые коэффициенты)\n");
            break;
        case 1:
            printf("RTRTRTRTRTRTRT\n");
            break;
        case 2:
            printf("Это очень красивые коэффициенты)\n");
            break;
        case 3:
            printf("У вас определенно есть вкус в числах!\n");
            break;
        case 4:
            printf("Сейчас решим это интереснейшее уравнение\n");
            break;
        case 5:
            printf("У вас определенно есть вкус в числах!\n");
            break;
        case 6:
            printf("Сейчас решим это интереснейшее уравнение\n");
            break;
        case 7:
            printf("Это очень красивые коэффициенты)\n");
            break;
        default:
            assert(0);
    }
}

void plot_graph(tree_node_t* expression)
{
}

argv_state_t process_argv(int argc, char* argv[], const char** filename, differentiator_mode_t* mode)
{
    if (argc < 1) {
        return ARGV_STATE_NO_ARGUMENTS;
    }

    else if (argc == 2) {
        *filename = argv[1];
        if (strcmp(*filename, "--help") == 0) {
            return ARGV_STATE_HELP;
        }
    }
    else if (argc == 3) {
        *filename = argv[1];
        *mode = (differentiator_mode_t) atoi(argv[2]);

        if (*mode != 1 && *mode != 2) {
            return ARGV_STATE_WRONG_ARGUMENT;
        }
    }
    else {
        return ARGV_STATE_TOO_MANY_ARGUMENTS;
    }

    return ARGV_STATE_SUCCESS;
}

void process_argv_state(argv_state_t state)
{
    if (state == ARGV_STATE_NO_ARGUMENTS) {
        printf("Error: no arguments\n");
        printf("Enter --help to find out the correct input format\n");

        return;
    }
    else if (state == ARGV_STATE_TOO_MANY_ARGUMENTS) {
        printf("Error: too many arguments\n");
        printf("Enter --help to find out the correct input format\n");

        return;
    }
    else if (state == ARGV_STATE_WRONG_ARGUMENT) {
        printf("Error: wrong mode argument\n");
        printf("You can choose only 1 or 2\n");
        printf("Enter --help to get more information\n");

        return;
    }
    else {
        printf("Create a file with expression you want to differentiate\n");
        printf("Our program has 2 modes:\n\n");

        printf("1 - differentiation\n");
        printf("2 - series expansion\n\n");

        printf("Run the program by entering: ./diff.exe <your file> <mode>\n");

        return;
    }
}

void text_dump_tex(tree_node_t* node, char* expression_string)
{
    strcat(expression_string, "$$");
    text_dump(node, expression_string, "(", ")");
    strcat(expression_string, "$$\n\n");
}



