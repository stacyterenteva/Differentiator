#include <stdio.h>
#include <string.h>

#include "binary_tree.h"
#include "dsl.h"
#include "diff.h"
#include "ui.h"

//TODO: значение числовых узлов union
//TODO: режимы для дифференцирования и разложения в ряд
//TODO: красивый dump
//TODO: maybe графики

const int MAX_NUM_OF_EXPRESSIONS = 100;

enum argv_state_t
{
    ARGV_STATE_SUCCESS,
    ARGV_STATE_NO_ARGUMENTS,
    ARGV_STATE_TOO_MANY_ARGUMENTS,
    ARGV_STATE_HELP
};

argv_state_t process_argv(int argc, char* argv[], const char** filename);
void process_argv_state(argv_state_t state);

int main(int argc, char* argv[])
{

    system("rm data/report.tex");
    const char* filename = NULL;

    argv_state_t filename_state = process_argv(argc, argv, &filename);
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

    tree_node_t* user_expression_copy = copy_tree(user_expression);

    tree_node_t* n_derivative = take_n_derivative(user_expression_copy, 3);
    dump(n_derivative);
    expression_string = (char*) calloc(MAX_EXPRESSION_LEN, sizeof(char));
    text_dump(user_expression_copy, expression_string);
    array_of_expressions[counter_of_expressions++] = expression_string;

/*/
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

// NOTE: какую-нибудь обёртку, наверное, возможно сделать больщую строку вместо array_of_expressions
    dump(derivative);
    expression_string = (char*) calloc(MAX_EXPRESSION_LEN, sizeof(char));
    text_dump(derivative, expression_string);
    array_of_expressions[counter_of_expressions++] = expression_string;
//

*/
    write_middle_of_file(report, array_of_expressions, counter_of_expressions);

    write_end_of_file(report);

    fclose(report);
    system("pdflatex data/report.tex");

    //destroy_tree(derivative);
    destroy_tree(user_expression_copy);
    destroy_tree(user_expression);

    for (int i = 0; i < counter_of_expressions; i++)
    {
        free(array_of_expressions[i]);
    }
    free(array_of_expressions);
}

argv_state_t process_argv(int argc, char* argv[], const char** filename)
{
    if (argc == 1) {
        return ARGV_STATE_NO_ARGUMENTS;
    }

    else if (argc == 2) {
        *filename = argv[1];
        if (strcmp(*filename, "--help") == 0) {
            return ARGV_STATE_HELP;
        }
        return ARGV_STATE_SUCCESS;
    }
    else {
        return ARGV_STATE_TOO_MANY_ARGUMENTS;
    }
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
    else {
        printf("Create a file with expression you want to differentiate\n");
        printf("Run the program by entering: ./diff.exe <your file>\n");

        return;
    }
}

