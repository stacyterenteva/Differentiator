#ifndef DIFFERENTIATOR_H
#define DIFFERENTIATOR_H

#include "binary_tree.h"
#include "dsl.h"

tree_node_t* diff(tree_node_t* node);

int count_num_nodes(tree_node_t** node);
bool is_num_node(tree_node_t* node);
int count_node(tree_node_t* node);
void count_all_num_nodes(tree_node_t*** root);

int erase_special_nodes(tree_node_t** node);
bool is_special_node(tree_node_t* node, bool* is_num_in_left, bool* is_zero_mul);
void erase_all_special_nodes(tree_node_t*** root);

int erase_neutral_nodes(tree_node_t** node);
bool is_neutral_node(tree_node_t* node, bool* is_left);
void erase_all_neutral_elements(tree_node_t*** root);

void text_dump(tree_node_t* node, FILE* file);

#endif
