#ifndef TRANSFORMATIONS_H
#define TRANSFORMATIONS_H

#include "binary_tree.h"
#include "common_funcs.h"
#include "dsl.h"

int count_constant_nodes(tree_node_t** node);
bool is_constant_node(tree_node_t* node);
double count_node(tree_node_t* node);

int erase_special_nodes(tree_node_t** node);
bool is_special_node(tree_node_t* node, bool* is_num_in_left, bool* is_zero_mul);

int erase_neutral_nodes(tree_node_t** node);
bool is_neutral_node(tree_node_t* node, bool* is_left);

void substitute_value(tree_node_t** func, double argument);
double count_func_value_without_copy(tree_node_t* func, double argument);
double count_func_value(tree_node_t* user_expression, double value);

int convert_add_negative_to_sub(tree_node_t** node);


#endif /* TRANSFORMATIONS_H */

