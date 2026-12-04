#ifndef ARQUIVO_H
#define ARQUIVO_H

#include "livro.h"

int detecta_id_repetido(LIVRO **lista_livros, int *tam_atual);

void salvar_arquivo_texto(LIVRO *lista_livros, int tam_atual);
int carregar_arquivo_texto(LIVRO **lista_livros, int *tam_atual);
void salvar_arquivo_binario(LIVRO *lista_livros, int tam_atual);
int carregar_arquivo_binario(LIVRO **lista_livros, int *tam_atual);

void salvamento_arquivo(LIVRO *lista_livros, int tam_atual);
int carregamento_arquivo(LIVRO **lista_livros, int *tam_atual);
void salvamento_arquivo_saida(LIVRO *lista_livros, int tam_atual);

#endif