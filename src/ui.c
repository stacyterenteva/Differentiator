#include "ui.h"
#include <stdlib.h>

//pupupup2 (error if it situated in ui.h //NOTE
const char* graph_string_f = "\\begin{figure}[H]\n"
                              "\\centering\n"
                              "\\includegraphics[width=0.8\\textwidth]{%s}\n"
                              "\\end{figure}\n\n";


FILE* open_file(const char* filename, const char* mode)
{
    assert(filename);

    FILE* file = fopen(filename, mode);

    if (file == NULL) {
        perror("Error: ");
    }

    return file;
}

void write_header_of_file(FILE* report)
{
    fprintf(report, "\\documentclass[12pt, a4paper]{article}\n"
                    "\\usepackage{float}\n"
                   "\\usepackage[utf8]{inputenc}\n"
                   "\\usepackage[T2A]{fontenc}\n"
                   "\\usepackage[russian]{babel}\n"
                   "\\usepackage[left=2.5cm, right=2.5cm, top=3.5cm, bottom=2cm]{geometry}\n"
                   "\\usepackage{amsmath}\n"
                   "\\usepackage{parskip}\n\n"
                   "\\usepackage{graphicx}\n"
                   "\\graphicspath{{data/}}\n"

                   "\\begin{document}\n"
                    "\\AddToHook{shipout/foreground}{%}{%%\n"
                    "\\put(0, 0){%%\n"
                    "\\raisebox{-\\height}{\\includegraphics[width=4cm]{data/logo2.pdf}}%%\n"
                    "}%%\n"
                    "\\put(0, -\\paperheight){%%\n"
                    "\\makebox[\\paperwidth][r]{\\includegraphics[width=6cm]{data/poltarashka.pdf}}%%\n"
                    "}%%\n"
                    "}%%\n"
                    "\\section*{\\centering Муррртртртрт}\n\n");

                    // \AddToHook{shipout/background}{%
    // \put(0, -\paperheight){%
        // \includegraphics[width=6cm]{data/poltarashka.pdf}%
    // }%
}

void write_end_of_file(FILE* report)
{
    fprintf(report, "\\end{document}\n");
}

void text_dump(tree_node_t* node, char* expression_string, const char* divider1, const char* divider2, dump_mode_t mode, vars_t vars)
{
    assert(node);

    if (is_op(node) && node->val.op == FUNC_DIV && mode == TEX_DUMP) {
        strcat(expression_string, "\\frac{");
        text_dump(node->left, expression_string, divider1, divider2, mode, vars);

        strcat(expression_string, "}{");
        text_dump(node->right, expression_string, divider1, divider2, mode, vars);

        strcat(expression_string, "}");
        return;
    }

    if (is_op(node) && (node->val.op == FUNC_FACTORIAL && mode == GRAPH_DUMP)) {
        char factorial_string[MAX_STRLEN] = {};
        snprintf(factorial_string, MAX_STRLEN, "%d", factorial(node->left->val.num));
        strcat(expression_string, factorial_string);

        node = node->left;

        //text_dump(node->left, expression_string, divider1, divider2, mode);
    }

    /* if (is_op(node) && (int) node->val == FUNC_POW && mode == TEX_DUMP && is_var(node->left)) {
        char pow_string[MAX_STRLEN] = {};

        snprintf(pow_string, MAX_STRLEN, " %s ^ {%d}", list_of_vars[(int) node->left->val].var_name, (int) node->right->val);
        strcat(expression_string, pow_string);

        node = node->right;
    } */

    else {

        //fprintf(file, "(")
        strcat(expression_string, divider1);

        if (node->left != NULL) {
            text_dump(node->left, expression_string, divider1, divider2, mode, vars);
        }

        switch (node->type) {
                case TYPE_OP: {
                    if (mode == TEX_DUMP) {
                        strcat(expression_string, list_of_funcs[node->val.op].name_for_tex);
                    }
                    if (mode == GRAPH_DUMP) {
                        if (node->val.op == FUNC_POW) {
                            strcat(expression_string, "**");
                        }
                        else if (node->val.op == FUNC_FACTORIAL) {
                            char factorial_string[MAX_STRLEN] = {};
                            snprintf(factorial_string, MAX_STRLEN, "%d!", factorial(node->left->val.op));
                            strcat(expression_string, factorial_string);
                            node = node->left;
                        }
                        else
                            strcat(expression_string, list_of_funcs[node->val.op].func_name);
                    }
                    break;
            }
            case TYPE_NUM: {
                char num_to_string[MAX_STRLEN] = {};

                if (mode == GRAPH_DUMP) {
                    snprintf(num_to_string, MAX_STRLEN, "%lf", node->val.num);
                }
                else {
                    snprintf(num_to_string, MAX_STRLEN, "%lg", node->val.num);
                }

                strcat(expression_string, num_to_string);
                break;
            }
            case TYPE_VAR: {  //TODO: list_of_vars in main
                strcat(expression_string, vars.list_of_vars[node->val.var].var_name);
                //strcat(expression_string, "x");
                break;
            }
            default:
                break;
        }

        if (node->right != NULL) {
            text_dump(node->right, expression_string, divider1, divider2, mode, vars);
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


char* plot_graph(tree_node_t* expression1, tree_node_t* expression2, vars_t vars) //if expression2 == NULL -> only one plot
{
    assert(expression1);

    static int file_counter = 0;
    file_counter++;

    char* file_name = (char*) calloc(MAX_STRLEN, sizeof(char));
    snprintf(file_name, MAX_STRLEN, "data/graph%d.pdf", file_counter);

    FILE* graph = fopen("graph.gp", "w");

    fprintf(graph, "set encoding utf8\n"
                   "set terminal pdfcairo size 8,5 enhanced color font \"Sans,12\"\n"
                   "set output \"%s\"\n"
                   "set border 3 lw 1.5\n"
                   "set tics nomirror\n"
                   "set grid lc rgb \"#e0e0e0\" lw 1\n"
                   "set zeroaxis lc rgb \"#aaaaaa\" lw 1 dt 2\n"
                   "set yrange [-1.15:1.15]\n"
                   "set dummy %s\n"
                   "unset key\n"
                   "plot",  file_name, vars.list_of_vars[vars.num_of_vars - 1].var_name);

    char expression_string1[MAX_STRLEN] = {};
    text_dump(expression1, expression_string1, "(", ")", GRAPH_DUMP, vars);

    fprintf(graph, "%s lc rgb \"#1d4ed8\" lw 2.5", expression_string1);

    if (expression2 != NULL) {
        char expression_string2[MAX_STRLEN] = {};
        text_dump(expression2, expression_string2, "(", ")", GRAPH_DUMP, vars);

        printf(expression_string2);

        fprintf(graph, ", %s lc rgb \"#dc2626\" lw 2.5", expression_string2);
    }

    fclose(graph);
    // TODO: const char *plot_filename;
    system("gnuplot graph.gp");

    return file_name;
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

void text_dump_tex(tree_node_t* node, char* expression_string, int mode, vars_t vars)
{

    assert(node);
    assert(expression_string);

    strcat(expression_string, "$$");
    text_dump(node, expression_string, " ", " ", TEX_DUMP, vars);

    if (mode == 0) {
        strcat(expression_string, "$$\n\n");
    }
}

void draw_graph(tree_node_t* expression1, tree_node_t* expression2, char* dump_string, vars_t vars)
{
    char* file_name = plot_graph(expression1, expression2, vars);

    char graph_string[MAX_STRLEN] = {};
    snprintf(graph_string, MAX_STRLEN, graph_string_f, file_name);

    strcat(dump_string, graph_string);
    free(file_name);
}



