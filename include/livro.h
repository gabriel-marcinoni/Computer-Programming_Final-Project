#ifndef LIVRO_H
#define LIVRO_H

typedef struct {
    int id;
    char titulo[100];
    char autor[100];
    int ano;
    char categoria[50];
} LIVRO;

#endif