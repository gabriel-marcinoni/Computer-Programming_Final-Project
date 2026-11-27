#ifndef VETOR_H
#define VETOR_H

void aloca_vetor(LIVRO **vetor, int tam_atual);
void inicializa_vetor(LIVRO *vetor, int tam_atual);
int aumenta_vetor(LIVRO **vetor, int *tam_atual);
void diminui_vetor(LIVRO **vetor, int *tam_atual);

#endif