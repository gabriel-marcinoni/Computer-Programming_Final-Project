#include <stdlib.h>
#include "livro.h"
#include "vetor.h"

void aloca_vetor(LIVRO **vetor, int tam_atual){
    *vetor = malloc(tam_atual * sizeof(LIVRO));
}

void inicializa_vetor(LIVRO *vetor, int tam_atual){
    for (int i = 0; i < tam_atual; i++){
        vetor[i].id = 0;
        vetor[i].titulo[0] = '\0';
        vetor[i].autor[0] = '\0';
        vetor[i].ano = 0;
        vetor[i].categoria[0] = '\0';
    }
}

int aumenta_vetor(LIVRO **vetor, int *tam_atual){
    int tamanho_temp = *tam_atual + 1;
    LIVRO *temp = realloc(*vetor, tamanho_temp * sizeof(*temp));
    if(temp != NULL){
        *vetor = temp;
        *tam_atual = tamanho_temp;
        (*vetor)[*tam_atual - 1].id = 0;
        (*vetor)[*tam_atual - 1].titulo[0] = '\0';
        (*vetor)[*tam_atual - 1].autor[0] = '\0';
        (*vetor)[*tam_atual - 1].ano = 0;
        (*vetor)[*tam_atual - 1].categoria[0] = '\0';
        return 1;
    }
    else{
        return 0;
    }
}
