#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "livro.h"
#include "vetor.h"
#include "utils.h"
#include "arquivo.h"

#define TAM_INICIAL 2

void salvar_arquivo_texto(LIVRO *lista_livros, int tam_atual){
    FILE *fp;
    fp = fopen("livros.txt", "w");
    if (fp == NULL){
        fprintf(stderr, "Nao foi possivel salvar o arquivo de texto!\n");
        return;
    }
    int i = 0;
    while((i < tam_atual) && (lista_livros[i].id != 0)){
        fprintf(fp, "%d|%s|%s|%d|%s\n", lista_livros[i].id, lista_livros[i].titulo, lista_livros[i].autor, lista_livros[i].ano, lista_livros[i].categoria);
        i++;
    }
    fclose(fp);
}

void carregar_arquivo_texto(LIVRO **lista_livros, int *tam_atual){
    FILE *fp;
    fp = fopen("livros.txt", "r");
    if (fp == NULL){
        fprintf(stderr, "Nao foi possivel localizar um arquivo de texto chamado 'livros.txt'!\n");
        return;
    }

    int i = 0;
    char linha[260];

    while (fgets(linha, sizeof linha, fp)){
        linha[strcspn(linha, "\n")] = '\0';
        if (sscanf(linha, " %d|%99[^|]|%99[^|]|%d|%99[^|]\n", &(*lista_livros)[i].id, (*lista_livros)[i].titulo, (*lista_livros)[i].autor, &(*lista_livros)[i].ano, (*lista_livros)[i].categoria) == 5){
            i++;
            if ((*lista_livros)[*tam_atual - 1].id != 0){
                if(aumenta_vetor(lista_livros, tam_atual) == 0){
                    printf("Erro! Nao foi possivel salvar mais livros!\n");
                    return;
                }
            }
        }
    }
    fclose(fp);    
}

void salvar_arquivo_binario(LIVRO *lista_livros, int tam_atual){
    FILE *fp;
    fp = fopen("livros.dat", "wb");
    if (fp == NULL){
        fprintf(stderr, "Nao foi possivel salvar o arquivo binario!\n");
        return;
    }
    int i = 0;
    while((i < tam_atual) && (lista_livros[i].id != 0)){
        i++;
    }
    fwrite(lista_livros, sizeof(LIVRO), i, fp);
    fclose(fp);
}

void carregar_arquivo_binario(LIVRO **lista_livros, int *tam_atual){
    FILE *fp;
    fp = fopen("livros.dat", "rb");
    if (fp == NULL){
        fprintf(stderr, "Nao foi possivel salvar o arquivo binario!\n");
        return;
    }
    int i = 0;
    LIVRO temp;

    while (fread(&temp, sizeof(LIVRO), 1, fp) == 1){
        (*lista_livros)[i] = temp;
        i++;

        if ((*lista_livros)[*tam_atual - 1].id != 0){
            if(aumenta_vetor(lista_livros, tam_atual) == 0){
                printf("Erro! Nao foi possivel salvar mais livros!\n");
                return;
            }
        }
    }
    fclose(fp);
}


void salvamento_arquivo(LIVRO *lista_livros, int tam_atual){

    if (lista_livros[0].id == 0){
        printf("Nao ha livros registrados ate o momento!\n");
        return;
    }

    mensagem_opcoes_salvamento();

    char opcao_secundaria[100];
    int caractere;
    int entrada_valida = 0;
    
    do {

        printf("Selecione uma opcao, digitando a string correspondente (ex: 5.0): ");
        fgets(opcao_secundaria, 100, stdin);
        if(strchr(opcao_secundaria, '\n') == NULL){
            limpador_buffer(&caractere);
        }
        else{
            opcao_secundaria[strcspn(opcao_secundaria, "\n")] = '\0';
        }
        remove_espacos_beiradas(opcao_secundaria);
        if ((strcmp(opcao_secundaria, "5.0") == 0) || (strcmp(opcao_secundaria, "5.1") == 0)){
            entrada_valida = 1;
        } else {
            printf("\nOpcao invalida! Tente novamente!\n");
        }

    } while (!entrada_valida && caractere != EOF);
    
    if (strcmp(opcao_secundaria, "5.0") == 0) {
        salvar_arquivo_texto(lista_livros, tam_atual);
    } else if (strcmp(opcao_secundaria, "5.1") == 0){
        salvar_arquivo_binario(lista_livros, tam_atual);
    }

}

int carregamento_arquivo(LIVRO **lista_livros, int *tam_atual){

    mensagem_opcoes_carregamento();

    char opcao_secundaria[100];
    int caractere;
    int entrada_valida = 0;
    
    do {

        printf("Selecione uma opcao, digitando a string correspondente (ex: 6.0): ");
        fgets(opcao_secundaria, 100, stdin);
        if(strchr(opcao_secundaria, '\n') == NULL){
            limpador_buffer(&caractere);
        }
        else{
            opcao_secundaria[strcspn(opcao_secundaria, "\n")] = '\0';
        }
        remove_espacos_beiradas(opcao_secundaria);
        if ((strcmp(opcao_secundaria, "6.0") == 0) || (strcmp(opcao_secundaria, "6.1") == 0)){
            entrada_valida = 1;
        } else {
            printf("\nOpcao invalida! Tente novamente!\n");
        }

    } while (!entrada_valida && caractere != EOF);

    free(*lista_livros);
    *lista_livros = NULL;
    *tam_atual = TAM_INICIAL;

    aloca_vetor(lista_livros, *tam_atual);
    if(*lista_livros == NULL){
        printf("Erro! Nao foi possivel alocar o vetor, e por isso o programa sera encerrado!\n");
        return 1;
    }
    inicializa_vetor(*lista_livros, *tam_atual);
    
    if (strcmp(opcao_secundaria, "6.0") == 0) {
        carregar_arquivo_texto(lista_livros, tam_atual);        
    } else if (strcmp(opcao_secundaria, "6.1") == 0){
        carregar_arquivo_binario(lista_livros, tam_atual);
    }

    return 0;

}

void salvamento_arquivo_saida(LIVRO *lista_livros, int tam_atual){

    mensagem_opcoes_salvamento_saida();

    char opcao_secundaria[100];
    int caractere;
    int entrada_valida = 0;
    
    do {

        printf("Selecione uma opcao, digitando a string correspondente (ex: 5.0): ");
        fgets(opcao_secundaria, 100, stdin);
        if(strchr(opcao_secundaria, '\n') == NULL){
            limpador_buffer(&caractere);
        }
        else{
            opcao_secundaria[strcspn(opcao_secundaria, "\n")] = '\0';
        }
        remove_espacos_beiradas(opcao_secundaria);
        if ((strcmp(opcao_secundaria, "8.0.0") == 0) || (strcmp(opcao_secundaria, "8.0.1") == 0)){
            entrada_valida = 1;
        } else {
            printf("\nOpcao invalida! Tente novamente!\n");
        }

    } while (!entrada_valida && caractere != EOF);
    
    if (strcmp(opcao_secundaria, "8.0.0") == 0) {
        salvar_arquivo_texto(lista_livros, tam_atual);
    } else if (strcmp(opcao_secundaria, "8.0.1") == 0){
        salvar_arquivo_binario(lista_livros, tam_atual);
    }

}