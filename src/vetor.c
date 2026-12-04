#include <stdlib.h>
#include <string.h>
#include "livro.h"
#include "vetor.h"
#include "utils.h"

// Aloca na heap o vetor de livros, de acordo com o tamanho atual do vetor
void aloca_vetor(LIVRO **vetor, int tam_atual){
    *vetor = malloc(tam_atual * sizeof(LIVRO));
}

// Inicializa os elementos do vetor
void inicializa_vetor(LIVRO *vetor, int tam_atual){
    for (int i = 0; i < tam_atual; i++){
        vetor[i].id = 0;
        vetor[i].titulo[0] = '\0';
        vetor[i].autor[0] = '\0';
        vetor[i].ano = 0;
        vetor[i].categoria[0] = '\0';
    }
}

// Realoca o espaço na heap para adicionar mais uma posição, ou seja, mais 258 bytes (tamanho da struct)
int aumenta_vetor(LIVRO **vetor, int *tam_atual){
    int tamanho_temp = *tam_atual + 1;
    LIVRO *temp = realloc(*vetor, tamanho_temp * sizeof(*temp));
    
    // Controle de erro
    if(temp != NULL){
        *vetor = temp;
        *tam_atual = tamanho_temp;
        (*vetor)[*tam_atual - 1].id = 0;
        (*vetor)[*tam_atual - 1].titulo[0] = '\0';
        (*vetor)[*tam_atual - 1].autor[0] = '\0';
        (*vetor)[*tam_atual - 1].ano = 0;
        (*vetor)[*tam_atual - 1].categoria[0] = '\0';
        return 1; // Deu certo a realocação
    }
    else{
        return 0; // Deu errado a realocação
    }
}

// Realoca o espaço na heap para retirar uma posição, ou seja, retirar 258 bytes (tamanho da struct)
void diminui_vetor(LIVRO **vetor, int *tam_atual){
    if (*tam_atual < 2){
        return;
    }

    int tamanho_temp = *tam_atual - 1;
    LIVRO *temp = realloc(*vetor, tamanho_temp * sizeof(*temp));

    // Controle de erro
    if(temp != NULL){
        *vetor = temp;
        *tam_atual = tamanho_temp;
    }

}

void ordenar_titulo(LIVRO *vetor, int tam_atual){
    int i = 0;
    int tam_ordenacao;
    while((i < tam_atual) && (vetor[i].id != 0)){
        i++;
    }
    tam_ordenacao = i;
    qsort(vetor, tam_ordenacao, sizeof vetor[0], sem_diferenciar_maiuscula_minuscula_titulo);
}

void ordenar_autor(LIVRO *vetor, int tam_atual){
    int i = 0;
    int tam_ordenacao;
    while((i < tam_atual) && (vetor[i].id != 0)){
        i++;
    }
    tam_ordenacao = i;
    qsort(vetor, tam_ordenacao, sizeof vetor[0], sem_diferenciar_maiuscula_minuscula_autor);
}

void ordenar_categoria(LIVRO *vetor, int tam_atual){
    int i = 0;
    int tam_ordenacao;
    while((i < tam_atual) && (vetor[i].id != 0)){
        i++;
    }
    tam_ordenacao = i;
    qsort(vetor, tam_ordenacao, sizeof vetor[0], sem_diferenciar_maiuscula_minuscula_categoria);
}

void ordenar_id(LIVRO *vetor, int tam_atual){
    int i = 0;
    int tam_ordenacao;
    while((i < tam_atual) && (vetor[i].id != 0)){
        i++;
    }
    tam_ordenacao = i;
    qsort(vetor, tam_ordenacao, sizeof vetor[0], comparar_crescente_id);
}

void ordenar_ano(LIVRO *vetor, int tam_atual){
    int i = 0;
    int tam_ordenacao;
    while((i < tam_atual) && (vetor[i].id != 0)){
        i++;
    }
    tam_ordenacao = i;
    qsort(vetor, tam_ordenacao, sizeof vetor[0], comparar_crescente_ano);
}

// Remover valores duplicados do vetor de entrada
int remove_duplicatas_vetor_categoria(char entrada[][50], int tam, char saida[][50]){

    int qtd_categorias = 0;

    for(int i = 0; i < tam; i++){
        int repetido = 0; // Não há valores repetidos, até que se diga o contrário

        for (int j = 0; j < qtd_categorias; j++){
            if(strcmp(entrada[i], saida[j]) == 0){
                repetido = 1; // Há valor repetido
                break;
            }
        }

        // Se não for repetido, adiciona o valor no vetor de saída
        if(!repetido){
            strcpy(saida[qtd_categorias], entrada[i]);
            qtd_categorias++;
        }
    }

    return qtd_categorias;

}

