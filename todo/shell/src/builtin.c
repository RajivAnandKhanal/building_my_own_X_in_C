#include "cell.h"

int cell_exit(char **args){
    (void)args;
    exit_function_wrapper();
    exit(EXIT_SUCCESS);
}