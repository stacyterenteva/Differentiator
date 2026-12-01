#ifndef DIFFERENTIATOR_H
#define DIFFERENTIATOR_H

#include "binary_tree.h"
#include "dsl.h"
#include "transformations.h"

const double EPS = 1e-9;

tree_node_t* diff(tree_node_t* node);

tree_node_t* take_n_derivative(tree_node_t* root, int n);

#endif /* DIFFERENTEATOR_H */
