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

            do{
                printf("\nDigite o titulo do livro (ate 100 caracteres): ");
                fgets((*lista_livros)[i].titulo, 100, stdin);
                if(strchr((*lista_livros)[i].titulo, '\n') == NULL){
                    limpador_buffer(&caractere);
                }
                else{
                    (*lista_livros)[i].titulo[strcspn((*lista_livros)[i].titulo, "\n")] = '\0';
                }
                remove_espacos_beiradas((*lista_livros)[i].titulo);
                remove_espacos_entre_palavras((*lista_livros)[i].titulo);
                if(((*lista_livros)[i].titulo[0] == '\0') || (strchr((*lista_livros)[i].titulo, '|') != NULL)){
                    printf("Nao digitou nada ou escreveu '|'. Tente novamente.\n");
                }
            } while (((*lista_livros)[i].titulo[0] == '\0') || (strchr((*lista_livros)[i].titulo, '|') != NULL));

            do{
                printf("\nDigite o autor do livro (ate 100 caracteres): ");
                fgets((*lista_livros)[i].autor, 100, stdin);
                if(strchr((*lista_livros)[i].autor, '\n') == NULL){
                    limpador_buffer(&caractere);
                }
                else{
                    (*lista_livros)[i].autor[strcspn((*lista_livros)[i].autor, "\n")] = '\0';
                }
                remove_espacos_beiradas((*lista_livros)[i].autor);
                remove_espacos_entre_palavras((*lista_livros)[i].autor);
                if(((*lista_livros)[i].autor[0] == '\0') || (strchr((*lista_livros)[i].autor, '|') != NULL)){
                    printf("Nao digitou nada ou escreveu '|'. Tente novamente.\n");
                }
            } while (((*lista_livros)[i].autor[0] == '\0') || (strchr((*lista_livros)[i].autor, '|') != NULL));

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

            do{
                printf("\nDigite a categoria do livro (ate 50 caracteres): ");
                fgets((*lista_livros)[i].categoria, 50, stdin);
                if(strchr((*lista_livros)[i].categoria, '\n') == NULL){
                    limpador_buffer(&caractere);
                }
                else{
                    (*lista_livros)[i].categoria[strcspn((*lista_livros)[i].categoria, "\n")] = '\0';
                }
                remove_espacos_beiradas((*lista_livros)[i].categoria);
                remove_espacos_entre_palavras((*lista_livros)[i].categoria);
                if(((*lista_livros)[i].categoria[0] == '\0') || (strchr((*lista_livros)[i].categoria, '|') != NULL)){
                    printf("Nao digitou nada ou escreveu '|'. Tente novamente.\n");
                }
            } while (((*lista_livros)[i].categoria[0] == '\0') || (strchr((*lista_livros)[i].categoria, '|') != NULL));

            break;
        }
    }
}

void listar_livros(LIVRO *lista_livros, int tam_atual){

    if (lista_livros[0].id == 0){
        printf("Nao ha livros registrados ate o momento!\n");
        return;
    }

    mensagem_opcoes_listagem();

    char opcao_secundaria[100];
    int caractere;
    int entrada_valida = 0;
    
    do {

        printf("Selecione uma opcao, digitando a string correspondente (ex: 2.0): ");
        fgets(opcao_secundaria, 100, stdin);
        if(strchr(opcao_secundaria, '\n') == NULL){
            limpador_buffer(&caractere);
        }
        else{
            opcao_secundaria[strcspn(opcao_secundaria, "\n")] = '\0';
        }
        remove_espacos_beiradas(opcao_secundaria);
        if ((strcmp(opcao_secundaria, "2.0") == 0) || (strcmp(opcao_secundaria, "2.1") == 0) || (strcmp(opcao_secundaria, "2.2") == 0) || (strcmp(opcao_secundaria, "2.3") == 0) || (strcmp(opcao_secundaria, "2.4") == 0) || (strcmp(opcao_secundaria, "2.5") == 0)){
            entrada_valida = 1;
        } else {
            printf("\nOpcao invalida! Tente novamente!\n");
        }

    } while (!entrada_valida && caractere != EOF);

    printf("\nOpcao selecionada: %s\n", opcao_secundaria);

    if (strcmp(opcao_secundaria, "2.0") == 0) {
        ordenar_id(lista_livros, tam_atual);
    } else if (strcmp(opcao_secundaria, "2.1") == 0){
        ordenar_titulo(lista_livros, tam_atual);
    } else if (strcmp(opcao_secundaria, "2.2") == 0){
        ordenar_autor(lista_livros, tam_atual);
    } else if (strcmp(opcao_secundaria, "2.3") == 0){
        ordenar_ano(lista_livros, tam_atual);
    } else if (strcmp(opcao_secundaria, "2.4") == 0){
        ordenar_categoria(lista_livros, tam_atual);
    }
    
    int i = 0;
    printf("\nLIVROS\n");
    while((i < tam_atual) && (lista_livros[i].id != 0)){
        printf("ID: %d | Titulo: %s | Autor: %s | Ano: %d | Categoria: %s\n", lista_livros[i].id, lista_livros[i].titulo, lista_livros[i].autor, lista_livros[i].ano, lista_livros[i].categoria);
        i++;
    }

}

void buscar_livro(LIVRO *lista_livros, int tam_atual){

    if (lista_livros[0].id == 0){
        printf("Nao ha livros registrados ate o momento!\n");
        return;
    }

    char opcao_secundaria[100];
    char substring[50];
    int caractere;
    int entrada_valida = 0;

    mensagem_opcoes_busca();

    do {

        printf("Selecione uma opcao, digitando a string correspondente (ex: 3.0): ");
        fgets(opcao_secundaria, 100, stdin);
        if(strchr(opcao_secundaria, '\n') == NULL){
            limpador_buffer(&caractere);
        }
        else{
            opcao_secundaria[strcspn(opcao_secundaria, "\n")] = '\0';
        }

        remove_espacos_beiradas(opcao_secundaria);

        if ((strcmp(opcao_secundaria, "3.0") == 0) || (strcmp(opcao_secundaria, "3.1") == 0) || (strcmp(opcao_secundaria, "3.2") == 0)){
            entrada_valida = 1;
        } else {
            printf("\nOpcao invalida! Tente novamente!\n");
        }

    } while (!entrada_valida && caractere != EOF);

    do{
        printf("\nDigite a palavra ou frase a ser buscada (ate 50 caracteres): ");
        fgets(substring, 50, stdin);
        if(strchr(substring, '\n') == NULL){
            limpador_buffer(&caractere);
        }
        else{
            substring[strcspn(substring, "\n")] = '\0';
        }
        remove_espacos_beiradas(substring);
        remove_espacos_entre_palavras(substring);
        if(substring[0] == '\0'){
            printf("Nao digitou nada. Tente novamente.\n");
        }
    } while (substring[0] == '\0');

    int i = 0;
    int j;
    int encontrado = 0;
    int len_string;
    int len_substring = strlen(substring);
    
    if (strcmp(opcao_secundaria, "3.0") == 0) {
        while((i < tam_atual) && (lista_livros[i].id != 0)){
            len_string = strlen(lista_livros[i].titulo);
            for(j = 0; j <= (len_string - len_substring); j++){
                if(strncmp(&lista_livros[i].titulo[j], substring, len_substring) == 0){
                    encontrado = 1;
                    printf("ID: %d | Titulo: %s | Autor: %s | Ano: %d | Categoria: %s\n", lista_livros[i].id, lista_livros[i].titulo, lista_livros[i].autor, lista_livros[i].ano, lista_livros[i].categoria);
                    break;
                }
            }
            i++;
        }
        if(encontrado == 0){
            printf("Nenhuma correspondencia para '%s' no campo titulo!\n", substring);
        }
    } else if (strcmp(opcao_secundaria, "3.1") == 0){
        while((i < tam_atual) && (lista_livros[i].id != 0)){
            len_string = strlen(lista_livros[i].autor);
            for(j = 0; j <= (len_string - len_substring); j++){
                if(strncmp(&lista_livros[i].autor[j], substring, len_substring) == 0){
                    encontrado = 1;
                    printf("ID: %d | Titulo: %s | Autor: %s | Ano: %d | Categoria: %s\n", lista_livros[i].id, lista_livros[i].titulo, lista_livros[i].autor, lista_livros[i].ano, lista_livros[i].categoria);
                    break;
                }
            }
            i++;
        }
        if(encontrado == 0){
            printf("Nenhuma correspondencia para '%s' no campo autor!\n", substring);
        }        
    } else if (strcmp(opcao_secundaria, "3.2") == 0){
        while((i < tam_atual) && (lista_livros[i].id != 0)){
            len_string = strlen(lista_livros[i].categoria);
            for(j = 0; j <= (len_string - len_substring); j++){
                if(strncmp(&lista_livros[i].categoria[j], substring, len_substring) == 0){
                    encontrado = 1;
                    printf("ID: %d | Titulo: %s | Autor: %s | Ano: %d | Categoria: %s\n", lista_livros[i].id, lista_livros[i].titulo, lista_livros[i].autor, lista_livros[i].ano, lista_livros[i].categoria);
                    break;
                }
            }
            i++;
        }  
        if(encontrado == 0){
            printf("Nenhuma correspondencia para '%s' no campo categoria!\n", substring);
        }       
    }

}

void remover_livro(LIVRO **lista_livros, int *tam_atual){
    if ((*lista_livros)[0].id == 0){
        printf("Nao ha livros registrados ate o momento!\n");
        return;
    }

    int i = 0;
    printf("\nLIVROS\n");
    while((i < *tam_atual) && ((*lista_livros)[i].id != 0)){
        printf("ID: %d | Titulo: %s | Autor: %s | Ano: %d | Categoria: %s\n", (*lista_livros)[i].id, (*lista_livros)[i].titulo, (*lista_livros)[i].autor, (*lista_livros)[i].ano, (*lista_livros)[i].categoria);
        i++;
    }

    int id_removido;
    int entrada_valida = 0;
    int caractere;

    do{
        printf("\nDigite o ID do livro que deseja remover: ");
        if (scanf("%d", &id_removido) == 1){
            entrada_valida = 1;
        } else {
            printf("ID invalido! Tente novamente!\n");
        }
        limpador_buffer(&caractere);
    } while (!entrada_valida && caractere != EOF);

    i = 0;
    int j;
    int posicao = -1;
    while((i < *tam_atual) && ((*lista_livros)[i].id != 0)){
        if((*lista_livros)[i].id == id_removido){
            posicao = i;
            break;
        }
        i++;
    }

    if (posicao == -1){
        printf("Nao foi possivel remover o livro. ID não encontrado!\n");
    }
    else{
        j = posicao;
        while((j < (*tam_atual - 1)) && ((*lista_livros)[j].id != 0)){
            (*lista_livros)[j].id = (*lista_livros)[j + 1].id;
            strcpy((*lista_livros)[j].titulo, (*lista_livros)[j + 1].titulo);
            strcpy((*lista_livros)[j].autor, (*lista_livros)[j + 1].autor);
            (*lista_livros)[j].ano = (*lista_livros)[j + 1].ano;
            strcpy((*lista_livros)[j].categoria, (*lista_livros)[j + 1].categoria);
            j++;
        }

        (*lista_livros)[*tam_atual - 1].id = 0;
        (*lista_livros)[*tam_atual - 1].titulo[0] = '\0';
        (*lista_livros)[*tam_atual - 1].autor[0] = '\0';
        (*lista_livros)[*tam_atual - 1].ano = 0;
        (*lista_livros)[*tam_atual - 1].categoria[0] = '\0';

        diminui_vetor(lista_livros, tam_atual);
    }

}

void gerar_relatorio(LIVRO *lista_livros, int tam_atual){

    if (lista_livros[0].id == 0){
        printf("Nao ha livros registrados ate o momento!\n");
        return;
    }

    int i = 0;

    while((i < tam_atual) && (lista_livros[i].id != 0)){
        i++;
    }

    int qtd_livros = i;

    printf("\nQuantidade total de livros: %d\n", qtd_livros);
    LIVRO temp[qtd_livros];
    i = 0;
    
    while(i < qtd_livros){
        temp[i].id = lista_livros[i].id;
        strcpy(temp[i].titulo, lista_livros[i].titulo);
        strcpy(temp[i].autor, lista_livros[i].autor);
        temp[i].ano = lista_livros[i].ano;
        strcpy(temp[i].categoria, lista_livros[i].categoria);
        i++;
    }

    ordenar_ano(temp, qtd_livros);

    printf("Livro mais antigo:\nID: %d | Titulo: %s | Autor: %s | Ano: %d | Categoria: %s\n", temp[0].id, temp[0].titulo, temp[0].autor, temp[0].ano, temp[0].categoria);
    printf("Livro mais recente:\nID: %d | Titulo: %s | Autor: %s | Ano: %d | Categoria: %s\n", temp[qtd_livros - 1].id, temp[qtd_livros - 1].titulo, temp[qtd_livros - 1].autor, temp[qtd_livros - 1].ano, temp[qtd_livros - 1].categoria);

    ordenar_categoria(temp, qtd_livros);

    char categorias[qtd_livros][50];
    char categorias_unicas[qtd_livros][50];

    i = 0;

    while(i < qtd_livros){
        strcpy(categorias[i], temp[i].categoria);
        i++;
    }

    int qtd_categorias = remove_duplicatas_vetor_categoria(categorias, qtd_livros, categorias_unicas);
    int qtd_por_categoria;

    printf("\nQuantidade de livros por categoria:\n");
    for(i = 0; i < qtd_categorias; i++){
        qtd_por_categoria = 0;
        printf("%s: ", categorias_unicas[i]);
        for(int j = 0; j < qtd_livros; j++){
            if(strcmp(temp[j].categoria, categorias_unicas[i]) == 0){
                qtd_por_categoria++;
            }
        }
        printf("%d\n", qtd_por_categoria);
    }

}