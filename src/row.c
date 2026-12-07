#include "row.h"

tree_node_t* expand_in_series(tree_node_t* func, int n, vars_t vars)
{
    assert(func);

    if (n == 1) {
        return NUM(count_func_value(func, 0));
        printf("value = %lg\n", count_func_value(func, 0));
    }

    else {
        tree_node_t* n_derivate = take_n_derivative(func, n - 1);

        double n_derivate_value = count_func_value(n_derivate, 0);
        destroy_tree(n_derivate);
        if (n_derivate_value >= 0) {
            return ADD(expand_in_series(func, n - 1, vars), MUL(DIV(NUM(n_derivate_value), FACTORIAL(NUM(n - 1))), POW(VAR(vars.num_of_vars - 1), NUM(n - 1))));
        }
        else {
            return SUB(expand_in_series(func, n - 1, vars), MUL(DIV(NUM(n_derivate_value * (-1)), FACTORIAL(NUM(n - 1))), POW(VAR(vars.num_of_vars - 1), NUM(n - 1))));
        }
    }
}
