#include <stdio.h>
#include <string.h>

#include "binary_tree.h"
#include "dsl.h"
#include "diff.h"
#include "ui.h"
#include "transformations.h"
#include "row.h"

void draw_graph(tree_node_t* user_expression, char* dump_string);

const char* graph_string_f = "\\begin{figure}[h]\n"
                              "\\centering\n"
                              "\\includegraphics[width=0.8\\textwidth]{%s}\n"
                              "\\end{figure}\n\n";

//TODO: добавить все функции, используя указатели на функции
//TODO: скобочки в dump
//TODO: обертка для разложения в ряд сразу с упрощением


int main(int argc, char* argv[])
{
    const char* filename = NULL;
    differentiator_mode_t mode = MODE_DIFF;

    argv_state_t filename_state = process_argv(argc, argv, &filename, &mode);
    if (filename_state != ARGV_STATE_SUCCESS) {
        process_argv_state(filename_state);
        return 1;
    }

    FILE* file_with_expression = open_file(filename, "r");
    if (file_with_expression == NULL) {
        return 1;
    }

    FILE* report = open_file("data/report.tex", "w");
    if (report == NULL) {
        return 1;
    }

    char dump_string[MAX_SIZE_OF_DUMP] = {};

//TODO: header
    write_beginning_of_file(report);

    tree_node_t* user_expression = read_tree(file_with_expression);
    assert(user_expression);

    fclose(file_with_expression);

    dump(user_expression);
    text_dump_tex(user_expression, dump_string);
    draw_graph(user_expression, dump_string);

    switch (mode) {
        case MODE_DIFF: {
            tree_node_t* user_expression_copy = copy_tree(user_expression);

            tree_node_t* derivative = diff(user_expression_copy);
            dump(derivative);
            text_dump_tex(derivative, dump_string);

            int is_transformation_done = count_constant_nodes(&derivative);
            if (is_transformation_done) {
                dump(derivative);
                text_dump_tex(derivative, dump_string);
            }

            is_transformation_done = erase_special_nodes(&derivative);
            if (is_transformation_done) {
                dump(derivative);
                text_dump_tex(derivative, dump_string);
            }

            is_transformation_done = erase_neutral_nodes(&derivative);
            if (is_transformation_done) {
                dump(derivative);
                text_dump_tex(derivative, dump_string);
            }

            draw_graph(derivative, dump_string);

            destroy_tree(derivative);
            destroy_tree(user_expression_copy);
            break;
        }
        case MODE_SERIES: {
            tree_node_t* user_expression_copy = copy_tree(user_expression);

            tree_node_t* polynom = arrange_in_row(user_expression_copy, 3);
            dump(polynom);

            erase_special_nodes(&polynom);
            dump(polynom);

            erase_neutral_nodes(&polynom);
            dump(polynom);

            text_dump_tex(polynom, dump_string);
            draw_graph(polynom, dump_string);

            destroy_tree(polynom);
            destroy_tree(user_expression_copy);
            break;
        }
        default:
            printf("Error: unknown mode\n");
            printf("mode %d\n", mode);
            break;
    }

    write_middle_of_file(report, dump_string);

    write_end_of_file(report);

    fclose(report);
    system("pdflatex data/report.tex");

    destroy_tree(user_expression);
}

void draw_graph(tree_node_t* user_expression, char* dump_string)
{
    char* file_name = plot_graph(user_expression);
    char graph_string[MAX_STRLEN] = {};
    snprintf(graph_string, MAX_STRLEN, graph_string_f, file_name);
    strcat(dump_string, graph_string);
    free(file_name);
}

