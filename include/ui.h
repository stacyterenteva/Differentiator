#ifndef UI_H
#define UI_H

#include <stdio.h>
#include <assert.h>

#include "binary_tree.h"
#include "dsl.h"

const int MAX_EXPRESSION_LEN = 150;

enum file_state_t
{
    FILE_BEGINING,
    FILE_MIDDLE,
    FILE_END
};

FILE* open_file(const char* filename, const char* mode);

void write_beginning_of_file(FILE* report);
void write_middle_of_file(FILE* report, char** array_of_trees, int counter_of_expressions);
void write_end_of_file(FILE* report);

void text_dump(tree_node_t* node, char* expression_string);

#endif /* UI_H */
