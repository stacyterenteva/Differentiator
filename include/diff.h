#ifndef DIFFERENTIATOR_H
#define DIFFERENTIATOR_H

#include "binary_tree.h"
#include "dsl.h"

const double EPS = 1e-9;

tree_node_t* diff(tree_node_t* node);

int count_constant_nodes(tree_node_t** node);
bool is_constant_node(tree_node_t* node);
double count_node(tree_node_t* node);

int erase_special_nodes(tree_node_t** node);
bool is_special_node(tree_node_t* node, bool* is_num_in_left, bool* is_zero_mul);

int erase_neutral_nodes(tree_node_t** node);
bool is_neutral_node(tree_node_t* node, bool* is_left);

tree_node_t* take_n_derivative(tree_node_t* root, int n);
int factorial(int n);

void substitute_value(tree_node_t** func, double argument);
double count_func_value_without_copy(tree_node_t* func, double argument);
double count_func_value(tree_node_t* user_expression, double value);
tree_node_t* arrange_in_row(tree_node_t* func, int n);

bool is_equal(double a, double b);

#endif
