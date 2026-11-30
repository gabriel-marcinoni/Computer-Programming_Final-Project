#ifndef LIVRO_H
#define LIVRO_H

typedef struct {
    int id;
    char titulo[100];
    char autor[100];
    int ano;
    char categoria[50];
} LIVRO;

void cadastrar_livro(LIVRO **lista_livros, int *tam_atual);
void listar_livros(LIVRO *lista_livros, int tam_atual);
void buscar_livro(LIVRO *lista_livros, int tam_atual);
void remover_livro(LIVRO **lista_livros, int *tam_atual);
void gerar_relatorio(LIVRO *lista_livros, int tam_atual);

#endif