#ifndef MODES_H
#define MODES_H


#include "binary_tree.h"
#include "dsl.h"
#include "diff.h"
#include "ui.h"
#include "row.h"

inline const char* toxic_phrase1 = "И эту фигню ты не смог сам посчитать?!!!   Люди...\n\n\n";
inline const char* toxic_phrase2 = "Ну это даже человеку должно быть очевидно\n\n\n";
inline const char* toxic_phrase3 = "Мур-мяу, тут вот так вот\n\n";
inline const char* toxic_phrase4 = "Мяу-мяу\n\n";

void do_mode_diff(tree_node_t* user_expression, char* dump_string, FILE* report, vars_t vars);
void do_mode_series(tree_node_t* user_expression, char* dump_string, FILE* report, vars_t vars);

#endif /* MODES_H */
