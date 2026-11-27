#include <stdio.h>
#include <string.h>
#include "livro.h"
#include "vetor.h"
#include "utils.h"

void cadastrar_livro(LIVRO **lista_livros, int *tam_atual){
    int entrada_valida = 0;
    int repetido;
    int caractere;

    if ((*lista_livros)[*tam_atual - 1].id != 0){
        if(aumenta_vetor(lista_livros, tam_atual) == 0){
            printf("Erro! Nao foi possivel cadastrar livros!\n");
            return;
        }
    }

    for (int i = 0; i < *tam_atual; i++){
        if((*lista_livros)[i].id == 0){
            do{
                repetido = 0;
                printf("\nDigite o ID do livro: ");
                if ((scanf("%d", &(*lista_livros)[i].id) == 1) && ((*lista_livros)[i].id > 0)){
                    for(int j = 0; j < i; j++){
                        if ((*lista_livros)[j].id == (*lista_livros)[i].id){
                            repetido = 1;
                            break;
                        }
                    }
                    if(repetido == 1){
                        printf("ID ja existente! Tente novamente!\n");
                    }
                    else {
                        entrada_valida = 1;
                    }
                } else {
                    printf("ID invalido! Tente novamente!\n");
                }
                limpador_buffer(&caractere);
            } while (!entrada_valida && caractere != EOF);

            //printf("ID do livro: %d\n", lista_livros[i].id);

            printf("\nDigite o titulo do livro: ");
            fgets((*lista_livros)[i].titulo, 100, stdin);
            if(strchr((*lista_livros)[i].titulo, '\n') == NULL){
                limpador_buffer(&caractere);
            }
            else{
                (*lista_livros)[i].titulo[strcspn((*lista_livros)[i].titulo, "\n")] = '\0';
            }
            
            //printf("Titulo do livro: %s\n", lista_livros[i].titulo);

            printf("\nDigite o autor do livro: ");
            fgets((*lista_livros)[i].autor, 100, stdin);
            if(strchr((*lista_livros)[i].autor, '\n') == NULL){
                limpador_buffer(&caractere);
            }
            else{
                (*lista_livros)[i].autor[strcspn((*lista_livros)[i].autor, "\n")] = '\0';
            }

            //printf("Autor do livro: %s\n", lista_livros[i].autor);
            entrada_valida = 0;

            do{
                printf("\nDigite o ano do livro: ");
                if ((scanf("%d", &(*lista_livros)[i].ano) == 1) && ((*lista_livros)[i].ano > 0)){
                    entrada_valida = 1;
                } else {
                    printf("Ano invalido! Tente novamente!\n");
                }
                limpador_buffer(&caractere);
            } while (!entrada_valida && caractere != EOF);

            //printf("Ano do livro: %d\n", lista_livros[i].ano);

            printf("\nDigite a categoria do livro: ");
            fgets((*lista_livros)[i].categoria, 50, stdin);
            if(strchr((*lista_livros)[i].categoria, '\n') == NULL){
                limpador_buffer(&caractere);
            }
            else{
                (*lista_livros)[i].categoria[strcspn((*lista_livros)[i].categoria, "\n")] = '\0';
            }

            //printf("Categoria do livro: %s\n", lista_livros[i].categoria);

            break;
        }
    }

}

void listar_livros(LIVRO *lista_livros, int tam_atual){
    if (lista_livros[0].id == 0){
        printf("Nao ha livros registrados ate o momento!\n");
        return;
    }
    int i = 0;
    printf("\nLIVROS\n");
    while((i < tam_atual) && (lista_livros[i].id != 0)){
        printf("ID: %d | Titulo: %s | Autor: %s | Ano: %d | Categoria: %s\n", lista_livros[i].id, lista_livros[i].titulo, lista_livros[i].autor, lista_livros[i].ano, lista_livros[i].categoria);
        i++;
    }
}