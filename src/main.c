#include <stdio.h>
#include <string.h>

#include "binary_tree.h"
#include "dsl.h"
#include "diff.h"
#include "ui.h"
#include "transformations.h"
#include "row.h"
#include "modes.h"

const char* dump_file_name = "data/report.tex";

int main(int argc, char* argv[])
{
    const char* filename = NULL;
    differentiator_mode_t mode = MODE_DIFF;

    argv_state_t filename_state = process_argv(argc, argv, &filename, &mode);
    if (filename_state != ARGV_STATE_SUCCESS) {
        process_argv_state(filename_state);
        return 1;
    }

    FILE* file_with_expression = open_file(filename, "r");
    if (file_with_expression == NULL) {
        return 1;
    }

    FILE* report = open_file(dump_file_name, "w");
    if (report == NULL) {
        return 1;
    }

    // FIXME:
    char dump_string[MAX_SIZE_OF_DUMP] = {};

    write_header_of_file(report);

    tree_node_t* user_expression = read_tree(file_with_expression);
    assert(user_expression);

    fclose(file_with_expression);

    dump(user_expression);
    text_dump_tex(user_expression, dump_string);
    draw_graph(user_expression, NULL, dump_string);

    switch (mode) {
        case MODE_DIFF: {
            do_mode_diff(user_expression, dump_string, report);
            break;
        }
        case MODE_SERIES: {
            do_mode_series(user_expression, dump_string, report);
            break;
        }
        default:
            printf("Error: unknown mode\n");
            printf("mode %d\n", mode);
            break;
    }
}

