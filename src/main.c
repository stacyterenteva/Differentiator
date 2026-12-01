#include <stdio.h>
#include <string.h>

#include "binary_tree.h"
#include "dsl.h"
#include "diff.h"
#include "ui.h"
#include "transformations.h"
#include "row.h"

//TODO: красивый dump
//TODO: maybe графики
//TODO: скобочки в dump
//TODO: обертка для разложения в ряд сразу с упрощением

const int MAX_NUM_OF_EXPRESSIONS = 100;


int main(int argc, char* argv[])
{
    system("rm data/report.tex");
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

    FILE* report = open_file("data/report.tex", "a");
    if (report == NULL) {
        return 1;
    }

    char** array_of_expressions = (char**) calloc(MAX_NUM_OF_EXPRESSIONS, sizeof(char*));
    int counter_of_expressions = 0;

    write_beginning_of_file(report);

    tree_node_t* user_expression = read_tree(file_with_expression);
    assert(user_expression);

    fclose(file_with_expression);

    dump(user_expression);
    char* expression_string = (char*) calloc(MAX_EXPRESSION_LEN, sizeof(char));
    text_dump(user_expression, expression_string);
    array_of_expressions[counter_of_expressions++] = expression_string;

    switch (mode) {
        case MODE_DIFF: {
            tree_node_t* user_expression_copy = copy_tree(user_expression);

            expression_string = (char*) calloc(MAX_EXPRESSION_LEN, sizeof(char));
            text_dump(user_expression_copy, expression_string);
            array_of_expressions[counter_of_expressions++] = expression_string;

            tree_node_t* derivative = diff(user_expression_copy);

            dump(derivative);
            expression_string = (char*) calloc(MAX_EXPRESSION_LEN, sizeof(char));
            text_dump(derivative, expression_string);
            array_of_expressions[counter_of_expressions++] = expression_string;

            count_constant_nodes(&derivative);

            dump(derivative);
            expression_string = (char*) calloc(MAX_EXPRESSION_LEN, sizeof(char));
            text_dump(derivative, expression_string);
            array_of_expressions[counter_of_expressions++] = expression_string;

            erase_special_nodes(&derivative);

            dump(derivative);
            expression_string = (char*) calloc(MAX_EXPRESSION_LEN, sizeof(char));
            text_dump(derivative, expression_string);
            array_of_expressions[counter_of_expressions++] = expression_string;

            erase_neutral_nodes(&derivative);

            //NOTE: какую-нибудь обёртку, наверное, возможно сделать большую строку вместо array_of_expressions
            dump(derivative);
            expression_string = (char*) calloc(MAX_EXPRESSION_LEN, sizeof(char));
            text_dump(derivative, expression_string);
            array_of_expressions[counter_of_expressions++] = expression_string;
            //

            destroy_tree(derivative);
            destroy_tree(user_expression_copy);
            break;
        }
        case MODE_SERIES: {
            tree_node_t* user_expression_copy = copy_tree(user_expression);

            tree_node_t* polynom = arrange_in_row(user_expression_copy, 7);
            dump(polynom);

            //expression_string = (char*) calloc(MAX_EXPRESSION_LEN, sizeof(char));
            //text_dump(polynom, expression_string);
            //array_of_expressions[counter_of_expressions++] = expression_string;

            //count_constant_nodes(&polynom);

            //expression_string = (char*) calloc(MAX_EXPRESSION_LEN, sizeof(char));
            //text_dump(polynom, expression_string);
            //array_of_expressions[counter_of_expressions++] = expression_string;

            erase_special_nodes(&polynom);
            dump(polynom);

            erase_neutral_nodes(&polynom);
            dump(polynom);

            expression_string = (char*) calloc(MAX_EXPRESSION_LEN, sizeof(char));
            text_dump(polynom, expression_string);
            array_of_expressions[counter_of_expressions++] = expression_string;

            destroy_tree(polynom);
            destroy_tree(user_expression_copy);
            break;
        }
        default:
            printf("Error: unknown mode\n");
            printf("mode %d\n", mode);
            break;
    }

    write_middle_of_file(report, array_of_expressions, counter_of_expressions);

    write_end_of_file(report);

    fclose(report);
    system("pdflatex data/report.tex");

    destroy_tree(user_expression);
    for (int i = 0; i < counter_of_expressions; i++)
    {
        free(array_of_expressions[i]);
    }
    free(array_of_expressions);
}

