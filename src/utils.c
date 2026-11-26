#include <stdio.h>
#include "utils.h"

void limpador_buffer (int *ch){
    while((*ch = getchar()) != '\n' && *ch != EOF);
}