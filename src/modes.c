#include "modes.h"

void do_mode_diff(tree_node_t* user_expression, char* dump_string, FILE* report, vars_t vars)
{
    tree_node_t* user_expression_copy = copy_tree(user_expression);

    tree_node_t* derivative = diff(user_expression_copy);
    dump(derivative, vars);
    text_dump_tex(derivative, dump_string, 0, vars);

    int is_transformation_done = count_constant_nodes(&derivative);

    if (is_transformation_done) {
        dump(derivative, vars);
        text_dump_tex(derivative, dump_string, 0, vars);
        }

        is_transformation_done = erase_special_nodes(&derivative);
        if (is_transformation_done) {
            dump(derivative, vars);
            text_dump_tex(derivative, dump_string, 0, vars);
        }

        is_transformation_done = erase_neutral_nodes(&derivative);
        if (is_transformation_done) {
            dump(derivative, vars);
            text_dump_tex(derivative, dump_string, 0, vars);
        }

        draw_graph(user_expression, derivative, dump_string, vars);
        destroy_tree(derivative);
        destroy_tree(user_expression_copy);

    write_middle_of_file(report, dump_string);

    write_end_of_file(report);

    fclose(report);
    system("pdflatex data/report.tex");

    system("xdg-open \"report.pdf\"");

}

void do_mode_series(tree_node_t* user_expression, char* dump_string, FILE* report, vars_t vars)
{
    tree_node_t* user_expression_copy = copy_tree(user_expression);

    for (int i = 1; i < 7; i++) { // constant
        tree_node_t* polynom = expand_in_series(user_expression_copy, i);

        dump(polynom, vars);

        erase_special_nodes(&polynom);

        dump(polynom, vars);

        erase_neutral_nodes(&polynom);

        text_dump_tex(polynom, dump_string, 1, vars);

        char temp[MAX_STRLEN] = {};

        if (i == 1) {
            strcat(dump_string, " + o(1)");
            strcat(dump_string, "$$\n\n");
        }
        else if (i == 2) {
            strcat(dump_string, " + o(x)");
            strcat(dump_string, "$$\n\n");
        }
        else {
            snprintf(temp, MAX_STRLEN, " + o(x ^ {%d})", i - 1);
            strcat(dump_string, temp);
            strcat(dump_string, "$$\n\n");
        }

        draw_graph(user_expression, polynom, dump_string, vars);

        destroy_tree(polynom);
    }

    destroy_tree(user_expression_copy);

    write_middle_of_file(report, dump_string);

    write_end_of_file(report);

    fclose(report);
    system("pdflatex data/report.tex");

    system("xdg-open \"report.pdf\"");
}
