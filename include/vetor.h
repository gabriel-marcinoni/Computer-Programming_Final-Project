#ifndef VETOR_H
#define VETOR_H

#include "livro.h"

void aloca_vetor(LIVRO **vetor, int tam_atual);
void inicializa_vetor(LIVRO *vetor, int tam_atual);
int aumenta_vetor(LIVRO **vetor, int *tam_atual);
void diminui_vetor(LIVRO **vetor, int *tam_atual);

void ordenar_titulo(LIVRO *vetor, int tam_atual);
void ordenar_autor(LIVRO *vetor, int tam_atual);
void ordenar_categoria(LIVRO *vetor, int tam_atual);
void ordenar_id(LIVRO *vetor, int tam_atual);
void ordenar_ano(LIVRO *vetor, int tam_atual);

#endif