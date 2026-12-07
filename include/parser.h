#ifndef PARSER_H
#define PARSER_H

#include <stdio.h>
#include "binary_tree.h"
#include "dsl.h"

struct line_t
{
    const char* string;
    int current_char;
};

tree_node_t* get_n(line_t* line);
tree_node_t* get_e(vars_t* vars, line_t* line);
tree_node_t* get_t(vars_t* vars, line_t* line);
tree_node_t* get_p(vars_t* vars, line_t* line);
tree_node_t* get_v(vars_t* vars, line_t* line);
tree_node_t* get_d(vars_t* vars, line_t* line);
tree_node_t* get_func(vars_t* vars, line_t* line);

#endif /* PARSER_H */



