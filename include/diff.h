#ifndef DIFF_H
#define DIFF_H

#include "binary_tree.h"
#include "dsl.h"
#include "transformations.h"

const double EPS = 1e-9;

tree_node_t* diff(tree_node_t* node);


tree_node_t* diff_num();
tree_node_t* diff_var();
tree_node_t* diff_add(tree_node_t* node);
tree_node_t* diff_sub(tree_node_t* node);
tree_node_t* diff_mul(tree_node_t* node);
tree_node_t* diff_div(tree_node_t* node);
tree_node_t* diff_sin(tree_node_t* node);
tree_node_t* diff_cos(tree_node_t* node);
tree_node_t* diff_tg(tree_node_t* node);
tree_node_t* diff_ctg(tree_node_t* node);
tree_node_t* diff_arcsin(tree_node_t* node);
tree_node_t* diff_arccos(tree_node_t* node);
tree_node_t* diff_arctg(tree_node_t* node);
tree_node_t* diff_arcctg(tree_node_t* node);
tree_node_t* diff_sh(tree_node_t* node);
tree_node_t* diff_ch(tree_node_t* node);
tree_node_t* diff_exp(tree_node_t* node);
tree_node_t* diff_pow(tree_node_t* node);
tree_node_t* diff_log(tree_node_t* node);

tree_node_t* take_n_derivative(tree_node_t* root, int n);

#endif /* DIFF_H */
