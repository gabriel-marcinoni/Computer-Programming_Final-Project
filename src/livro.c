#include <stdio.h>
#include <string.h>
#include "livro.h"
#include "vetor.h"
#include "utils.h"

void cadastrar_livro(LIVRO **lista_livros, int *tam_atual){
    int entrada_valida = 0;
    int repetido;
    int caractere;

    if ((*lista_livros)[*tam_atual - 1].id != 0){ // Faltou espaço? Aumenta o vetor de tamanho!
        if(aumenta_vetor(lista_livros, tam_atual) == 0){
            printf("Erro! Nao foi possivel cadastrar livros!\n");
            return; // Se não dá mais pra aumentar o vetor, a função se encerra
        }
    }

    for (int i = 0; i < *tam_atual; i++){
        // Percorre o vetor até encontrar uma posição que esteja vazia
        if((*lista_livros)[i].id == 0){

            // Leitura do ID
            do{
                repetido = 0; // Assume que não tem valor repetido, até que se diga o contrário
                printf("\nDigite o ID do livro: ");
                if ((scanf("%d", &(*lista_livros)[i].id) == 1) && ((*lista_livros)[i].id > 0)){ // Testa se o usuário digitou um inteiro e se o inteiro é maior que 0
                    for(int j = 0; j < i; j++){
                        if ((*lista_livros)[j].id == (*lista_livros)[i].id){
                            repetido = 1; // Opa! ID repetido!
                            break;
                        }
                    }
                    if(repetido == 1){ // Caso seja identificado que ao menos um dos ids é repetido, o programa pedirá pro usuário digitar novamente
                        printf("ID ja existente! Tente novamente!\n");
                    }
                    else { // Se não for repetido, a entrada é válida
                        entrada_valida = 1;
                    }
                } else {
                    printf("ID invalido! Tente novamente!\n");
                }
                limpador_buffer(&caractere);
            } while (!entrada_valida && caractere != EOF);

            // Leitura do título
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
                // Se o usuário não tiver digitado nada ou se a string tiver o caractere '|', que prejudicará a leitura de arquivos, o usuário terá que digitar novamente
                if(((*lista_livros)[i].titulo[0] == '\0') || (strchr((*lista_livros)[i].titulo, '|') != NULL)){ 
                    printf("Nao digitou nada ou escreveu '|'. Tente novamente.\n");
                }
            } while (((*lista_livros)[i].titulo[0] == '\0') || (strchr((*lista_livros)[i].titulo, '|') != NULL));

            // Leitura do autor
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
                // Se o usuário não tiver digitado nada ou se a string tiver o caractere '|', que prejudicará a leitura de arquivos, o usuário terá que digitar novamente
                if(((*lista_livros)[i].autor[0] == '\0') || (strchr((*lista_livros)[i].autor, '|') != NULL)){
                    printf("Nao digitou nada ou escreveu '|'. Tente novamente.\n");
                }
            } while (((*lista_livros)[i].autor[0] == '\0') || (strchr((*lista_livros)[i].autor, '|') != NULL));

            entrada_valida = 0;

            // Leitura do ano
            do{
                printf("\nDigite o ano do livro: ");
                if ((scanf("%d", &(*lista_livros)[i].ano) == 1) && ((*lista_livros)[i].ano > 0)){ // Testa se o usuário digitou um inteiro e se o inteiro é maior que 0
                    entrada_valida = 1;
                } else {
                    printf("Ano invalido! Tente novamente!\n");
                }
                limpador_buffer(&caractere);
            } while (!entrada_valida && caractere != EOF);

            // Leitura da categoria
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
                // Se o usuário não tiver digitado nada ou se a string tiver o caractere '|', que prejudicará a leitura de arquivos, o usuário terá que digitar novamente
                if(((*lista_livros)[i].categoria[0] == '\0') || (strchr((*lista_livros)[i].categoria, '|') != NULL)){
                    printf("Nao digitou nada ou escreveu '|'. Tente novamente.\n");
                }
            } while (((*lista_livros)[i].categoria[0] == '\0') || (strchr((*lista_livros)[i].categoria, '|') != NULL));

            // Como só vai se cadastrar um livro por vez, o laço de repetição será quebrado
            break;
        }
    }
}

void listar_livros(LIVRO *lista_livros, int tam_atual){

    // Testar se tem livro registrado
    if (lista_livros[0].id == 0){
        printf("Nao ha livros registrados ate o momento!\n");
        return;
    }

    mensagem_opcoes_listagem();

    char opcao_secundaria[100];
    int caractere;
    int entrada_valida = 0;
    
    // Leitura da opção secundária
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

    // O programa vai executar a função de acordo com a opção selecionada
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
    
    // Mostrar os livros ordenados
    int i = 0;
    printf("\nLIVROS\n");
    while((i < tam_atual) && (lista_livros[i].id != 0)){
        printf("ID: %d | Titulo: %s | Autor: %s | Ano: %d | Categoria: %s\n", lista_livros[i].id, lista_livros[i].titulo, lista_livros[i].autor, lista_livros[i].ano, lista_livros[i].categoria);
        i++;
    }

}

void buscar_livro(LIVRO *lista_livros, int tam_atual){

    // Testar se tem livro registrado
    if (lista_livros[0].id == 0){
        printf("Nao ha livros registrados ate o momento!\n");
        return;
    }

    char opcao_secundaria[100];
    char substring[50];
    int caractere;
    int entrada_valida = 0;

    mensagem_opcoes_busca();

    // Entrada da opção secundária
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

    // Entrada da substring a ser procurada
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
        // Se o usuário não tiver digitado nada, o programa pedirá para digitar novamente
        if(substring[0] == '\0'){
            printf("Nao digitou nada. Tente novamente.\n");
        }
    } while (substring[0] == '\0');

    int i = 0;
    int j;
    int encontrado = 0;
    int len_string;
    int len_substring = strlen(substring); // Tamanho da substring
    
    // O programa vai executar a função de acordo com a opção selecionada
    if (strcmp(opcao_secundaria, "3.0") == 0) { // Busca por titulo
        while((i < tam_atual) && (lista_livros[i].id != 0)){
            len_string = strlen(lista_livros[i].titulo); // Tamanho da string
            for(j = 0; j <= (len_string - len_substring); j++){ // Percorrendo a string até encontrar a substring
                if(strncmp(&lista_livros[i].titulo[j], substring, len_substring) == 0){
                    encontrado = 1;
                    printf("ID: %d | Titulo: %s | Autor: %s | Ano: %d | Categoria: %s\n", lista_livros[i].id, lista_livros[i].titulo, lista_livros[i].autor, lista_livros[i].ano, lista_livros[i].categoria);
                    break;
                }
            }
            i++;
        }
        // Se não encontrado, o programa vai avisar que não foi encontrada correspondência exata
        if(encontrado == 0){
            printf("Nenhuma correspondencia para '%s' no campo titulo!\n", substring);
        }
    } else if (strcmp(opcao_secundaria, "3.1") == 0){ // Busca por autor
        while((i < tam_atual) && (lista_livros[i].id != 0)){
            len_string = strlen(lista_livros[i].autor); // Tamanho da string
            for(j = 0; j <= (len_string - len_substring); j++){ // Percorrendo a string até encontrar a substring
                if(strncmp(&lista_livros[i].autor[j], substring, len_substring) == 0){
                    encontrado = 1;
                    printf("ID: %d | Titulo: %s | Autor: %s | Ano: %d | Categoria: %s\n", lista_livros[i].id, lista_livros[i].titulo, lista_livros[i].autor, lista_livros[i].ano, lista_livros[i].categoria);
                    break;
                }
            }
            i++;
        }
        // Se não encontrado, o programa vai avisar que não foi encontrada correspondência exata
        if(encontrado == 0){
            printf("Nenhuma correspondencia para '%s' no campo autor!\n", substring);
        }        
    } else if (strcmp(opcao_secundaria, "3.2") == 0){ // Busca por categoria
        while((i < tam_atual) && (lista_livros[i].id != 0)){
            len_string = strlen(lista_livros[i].categoria); // Tamanho da string
            for(j = 0; j <= (len_string - len_substring); j++){ // Percorrendo a string até encontrar a substring
                if(strncmp(&lista_livros[i].categoria[j], substring, len_substring) == 0){
                    encontrado = 1;
                    printf("ID: %d | Titulo: %s | Autor: %s | Ano: %d | Categoria: %s\n", lista_livros[i].id, lista_livros[i].titulo, lista_livros[i].autor, lista_livros[i].ano, lista_livros[i].categoria);
                    break;
                }
            }
            i++;
        }  
        // Se não encontrado, o programa vai avisar que não foi encontrada correspondência exata
        if(encontrado == 0){
            printf("Nenhuma correspondencia para '%s' no campo categoria!\n", substring);
        }       
    }

}

void remover_livro(LIVRO **lista_livros, int *tam_atual){

    // Testar se tem livro registrado
    if ((*lista_livros)[0].id == 0){
        printf("Nao ha livros registrados ate o momento!\n");
        return;
    }

    // Listar todos os livros para facilitar pro usuário qual ele quer remover
    int i = 0;
    printf("\nLIVROS\n");
    while((i < *tam_atual) && ((*lista_livros)[i].id != 0)){
        printf("ID: %d | Titulo: %s | Autor: %s | Ano: %d | Categoria: %s\n", (*lista_livros)[i].id, (*lista_livros)[i].titulo, (*lista_livros)[i].autor, (*lista_livros)[i].ano, (*lista_livros)[i].categoria);
        i++;
    }

    int id_removido;
    int entrada_valida = 0;
    int caractere;

    // Entrada do ID que o usuário quer excluir
    do{
        printf("\nDigite o ID do livro que deseja remover: ");
        if (scanf("%d", &id_removido) == 1){
            entrada_valida = 1;
        } else {
            printf("ID invalido! Tente novamente!\n");
        }
        limpador_buffer(&caractere);
    } while (!entrada_valida && caractere != EOF);

    // Procura da posição do vetor que contém o ID que o usuário quer excluir
    i = 0;
    int j;
    int posicao = -1;
    while((i < *tam_atual) && ((*lista_livros)[i].id != 0)){
        if((*lista_livros)[i].id == id_removido){ // Se o id for encontrado, a variável posicao guardará i.
            posicao = i;
            break;
        }
        i++;
    }

    // Senão, posicao guardará -1
    if (posicao == -1){
        printf("Nao foi possivel remover o livro. ID não encontrado!\n");
    }

    // Removendo o livro do vetor, deslocando de baixo para cima, pra evitar buracos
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

        // Limpa a última posição do vetor
        (*lista_livros)[*tam_atual - 1].id = 0;
        (*lista_livros)[*tam_atual - 1].titulo[0] = '\0';
        (*lista_livros)[*tam_atual - 1].autor[0] = '\0';
        (*lista_livros)[*tam_atual - 1].ano = 0;
        (*lista_livros)[*tam_atual - 1].categoria[0] = '\0';

        diminui_vetor(lista_livros, tam_atual);
    }

}

void gerar_relatorio(LIVRO *lista_livros, int tam_atual){

    // Testar se tem livro registrado
    if (lista_livros[0].id == 0){
        printf("Nao ha livros registrados ate o momento!\n");
        return;
    }

    // Verificar a quantidade de livros
    int i = 0;
    while((i < tam_atual) && (lista_livros[i].id != 0)){
        i++;
    }
    int qtd_livros = i;

    // Printar a quantidade de livros
    printf("\nQuantidade total de livros: %d\n", qtd_livros);

    // Criar um vetor temporário para ordenar por ano
    LIVRO temp[qtd_livros];
    i = 0;
    
    // Preenchendo o vetor temporário
    while(i < qtd_livros){
        temp[i].id = lista_livros[i].id;
        strcpy(temp[i].titulo, lista_livros[i].titulo);
        strcpy(temp[i].autor, lista_livros[i].autor);
        temp[i].ano = lista_livros[i].ano;
        strcpy(temp[i].categoria, lista_livros[i].categoria);
        i++;
    }

    ordenar_ano(temp, qtd_livros);

    // Mostrar livro mais antigo e mais novo
    printf("Livro mais antigo:\nID: %d | Titulo: %s | Autor: %s | Ano: %d | Categoria: %s\n", temp[0].id, temp[0].titulo, temp[0].autor, temp[0].ano, temp[0].categoria);
    printf("Livro mais recente:\nID: %d | Titulo: %s | Autor: %s | Ano: %d | Categoria: %s\n", temp[qtd_livros - 1].id, temp[qtd_livros - 1].titulo, temp[qtd_livros - 1].autor, temp[qtd_livros - 1].ano, temp[qtd_livros - 1].categoria);

    // Criar um vetor de strings (matriz de caracteres) a fim de listar as categorias dos livros registrados
    ordenar_categoria(temp, qtd_livros);
    char categorias[qtd_livros][50];
    i = 0;
    while(i < qtd_livros){
        strcpy(categorias[i], temp[i].categoria);
        i++;
    }

    // Criar um vetor de strings a fim de unificar as categorias dos livros registrados
    char categorias_unicas[qtd_livros][50];
    int qtd_categorias = remove_duplicatas_vetor_categoria(categorias, qtd_livros, categorias_unicas);

    // Printar quantos livros existem por categorias
    int qtd_por_categoria;
    printf("\nQuantidade de livros por categoria:\n");
    for(i = 0; i < qtd_categorias; i++){
        qtd_por_categoria = 0; // Sempre começa com 0 a quantidade por categoria
        printf("%s: ", categorias_unicas[i]);
        for(int j = 0; j < qtd_livros; j++){
            if(strcmp(temp[j].categoria, categorias_unicas[i]) == 0){
                qtd_por_categoria++;
            }
        }
        printf("%d\n", qtd_por_categoria);
    }

}