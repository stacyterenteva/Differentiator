#ifndef UI_H
#define UI_H

#include <stdio.h>
#include <assert.h>

#include "binary_tree.h"
#include "dsl.h"
#include "common_funcs.h"

const int MAX_EXPRESSION_LEN = 150;

enum argv_state_t
{
    ARGV_STATE_SUCCESS,
    ARGV_STATE_NO_ARGUMENTS,
    ARGV_STATE_TOO_MANY_ARGUMENTS,
    ARGV_STATE_HELP,
    ARGV_STATE_WRONG_ARGUMENT
};

enum differentiator_mode_t
{
    MODE_DIFF = 1,
    MODE_SERIES
};

FILE* open_file(const char* filename, const char* mode);

void write_beginning_of_file(FILE* report);
void write_middle_of_file(FILE* report, char** array_of_trees, int counter_of_expressions);
void write_end_of_file(FILE* report);

void text_dump(tree_node_t* node, char* expression_string);

argv_state_t process_argv(int argc, char* argv[], const char** filename, differentiator_mode_t* mode);
void process_argv_state(argv_state_t state);

#endif /* UI_H */
