#ifndef ROW_H
#define ROW_H

#include "binary_tree.h"
#include "dsl.h"
#include "transformations.h"
#include "diff.h"

tree_node_t* expand_in_series(tree_node_t* func, int n, vars_t vars);

#endif /* ROW_H */
