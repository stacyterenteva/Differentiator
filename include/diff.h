#ifndef DIFFERENTIATOR_H
#define DIFFERENTIATOR_H

#include "binary_tree.h"
#include "dsl.h"

tree_node_t* diff(tree_node_t* node);

tree_node_t* count_num_tree(tree_node_t* node);
int erase_neutral_nodes(tree_node_t** node);
bool is_neutral_node(tree_node_t* node, bool* is_left);

void text_dump(tree_node_t* node, FILE* file);

#endif
