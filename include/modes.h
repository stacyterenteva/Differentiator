#ifndef MODES_H
#define MODES_H


#include "binary_tree.h"
#include "dsl.h"
#include "diff.h"
#include "ui.h"
#include "row.h"

void do_mode_diff(tree_node_t* user_expression, char* dump_string, FILE* report);
void do_mode_series(tree_node_t* user_expression, char* dump_string, FILE* report);

#endif /* MODES_H */
