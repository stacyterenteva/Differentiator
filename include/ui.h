#ifndef UI_H
#define UI_H

#include <stdio.h>
#include <assert.h>

#include "binary_tree.h"
#include "dsl.h"
#include "common_funcs.h"

const int MAX_EXPRESSION_LEN = 150;
const int MAX_NUM_OF_EXPRESSIONS = 100;
const int MAX_SIZE_OF_DUMP = 5000;
const int MAX_GRAPH_FILE_SIZE = 1000;

enum argv_state_t
{
    ARGV_STATE_SUCCESS,
    ARGV_STATE_NO_ARGUMENTS,
    ARGV_STATE_TOO_MANY_ARGUMENTS,
    ARGV_STATE_HELP,
    ARGV_STATE_WRONG_ARGUMENT
};

enum dump_mode_t {
    TEX_DUMP,
    GRAPH_DUMP
};

enum differentiator_mode_t
{
    MODE_DIFF = 1,
    MODE_SERIES
};

FILE* open_file(const char* filename, const char* mode);

void write_header_of_file(FILE* report);
void write_middle_of_file(FILE* report, char* dump_string);
void write_end_of_file(FILE* report);

void text_dump(tree_node_t* node, char* expression_string, const char* divider1, const char* divider2, dump_mode_t mode, vars_t vars);
void text_dump_tex(tree_node_t* node, char* expression_string, int mode, vars_t vars);

argv_state_t process_argv(int argc, char* argv[], const char** filename, differentiator_mode_t* mode);
void process_argv_state(argv_state_t state);

char* plot_graph(tree_node_t* expression1, tree_node_t* expression2, vars_t vars);
void draw_graph(tree_node_t* expression1, tree_node_t* expression2, char* dump_string, vars_t vars);

#endif /* UI_H */
