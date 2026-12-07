#include <stdio.h>
#include <string.h>

#include "binary_tree.h"
#include "dsl.h"
#include "diff.h"
#include "ui.h"
#include "transformations.h"
#include "row.h"
#include "modes.h"

const char* poltarashka_greeting = "\nЗдравствуй, глупый пекус, муррр-мяу\n"
"Я - мудрая кошка Полторашка, и за годы жизни среди настоящих ртшников\n"
"я заботала матан точно получше тебя. Мурр-мяу. ...... потягивается .......\n"
"Но так как я очень добрая кошка, я постараюсь объяснить тебе как брать производные и\n"
"раскладывать функции по формуле Тейлора. Мур-мяу.. С картинками, потому что я по глазам твоим\n"
"вижу, что умом, мур-мяу, ты не отличаешься\n\n\n\n";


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


    char dump_string[MAX_SIZE_OF_DUMP] = {};

    write_header_of_file(report);

    char* string = (char*) calloc(MAX_STRLEN, sizeof(char));
    fscanf(file_with_expression, "%s", string);
    line_t line = {string, 0};

    var_t* list_of_vars = (var_t*) calloc(MAX_NUM_OF_VARS, sizeof(var_t));
    vars_t vars = {list_of_vars, 0};

    tree_node_t* user_expression = read_expression_tree(&vars, &line);
    assert(user_expression);

    fclose(file_with_expression);

    dump(user_expression, vars);

    strcat(dump_string, poltarashka_greeting);
    text_dump_tex(user_expression, dump_string, 0, vars);  //TODO: magic number
    draw_graph(user_expression, NULL, dump_string, vars);

    strcat(dump_string, toxic_phrase1);

    switch (mode) {
        case MODE_DIFF: {
            do_mode_diff(user_expression, dump_string, report, vars);
            break;
        }
        case MODE_SERIES: {
            do_mode_series(user_expression, dump_string, report, vars);
            break;
        }
        default:
            printf("Error: unknown mode\n");
            printf("mode %d\n", mode);
            break;
    }
}

