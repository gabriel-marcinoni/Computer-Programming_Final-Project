#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "livro.h"
#include "vetor.h"
#include "utils.h"
#include "arquivo.h"

#define TAM_INICIAL 2

int detecta_id_repetido(LIVRO **lista_livros, int *tam_atual){
    int repetido = 0; // Assumir que não há id repetidos, até que se diga o contrário
    for(int i = 0; i < *tam_atual; i++){
        for(int j = 0; j < i; j++){
            if((*lista_livros)[j].id == (*lista_livros)[i].id){
                repetido = 1; // Caso seja identificado que ao menos um dos ids é repetido, a função retorna 1
                break;
            }
        }
    }
    return repetido; // A função retorna 0 se não há valores repetidos
}

void salvar_arquivo_texto(LIVRO *lista_livros, int tam_atual){
    FILE *fp; // Ponteiro que aponta para o arquivo
    fp = fopen("livros.txt", "w"); // Criando o arquivo "livros.txt" para escrita

    // Controle de erro
    if (fp == NULL){
        fprintf(stderr, "Nao foi possivel salvar o arquivo de texto!\n");
        return;
    }

    // Escrevendo os livros no arquivo
    int i = 0;
    while((i < tam_atual) && (lista_livros[i].id != 0)){
        fprintf(fp, "%d|%s|%s|%d|%s\n", lista_livros[i].id, lista_livros[i].titulo, lista_livros[i].autor, lista_livros[i].ano, lista_livros[i].categoria);
        i++;
    }

    // Salva o arquivo
    fclose(fp);
}

int carregar_arquivo_texto(LIVRO **lista_livros, int *tam_atual){
    FILE *fp; // Ponteiro que aponta para o arquivo
    fp = fopen("livros.txt", "r"); // Abrindo o arquivo "livros.txt" para leitura

    // Se não encontra o arquivo, a função retorna 1
    if (fp == NULL){
        fprintf(stderr, "Nao foi possivel localizar um arquivo de texto chamado 'livros.txt'!\n");
        return 1;
    }

    // Lendo os livros do arquivo
    int i = 0;
    char linha[260];

    while (fgets(linha, sizeof linha, fp)){ // A string 'linha' recebe cada linha do arquivo de texto
        linha[strcspn(linha, "\n")] = '\0'; // Muda o '\n' do final da string 'linha' e muda para '\0'
        if (sscanf(linha, " %d|%99[^|]|%99[^|]|%d|%99[^|]\n", &(*lista_livros)[i].id, (*lista_livros)[i].titulo, (*lista_livros)[i].autor, &(*lista_livros)[i].ano, (*lista_livros)[i].categoria) == 5){ // Escaneia os valores por meio da string 'linha'
            i++;
            if ((*lista_livros)[*tam_atual - 1].id != 0){ // Faltou espaço? Aumenta o vetor de tamanho!
                if(aumenta_vetor(lista_livros, tam_atual) == 0){ 
                    printf("Erro! So salvou %d livros. Nao foi possivel salvar mais livros!\n", i);
                    return 0; // Se não dá mais pra aumentar o vetor, a função retorna 0
                }
            }
        }
    }

    // Fecha o arquivo
    fclose(fp);
    
    // Se deu tudo certo, retorna 0
    return 0;
}

void salvar_arquivo_binario(LIVRO *lista_livros, int tam_atual){
    FILE *fp; // Ponteiro que aponta para o arquivo
    fp = fopen("livros.dat", "wb"); // Criando o arquivo "livros.dat" para escrita

    // Controle de erro
    if (fp == NULL){
        fprintf(stderr, "Nao foi possivel salvar o arquivo binario!\n");
        return;
    }

    // Escrevendo os livros no arquivo
    int i = 0;
    while((i < tam_atual) && (lista_livros[i].id != 0)){
        i++;
    }
    fwrite(lista_livros, sizeof(LIVRO), i, fp);

    // Salva o arquivo
    fclose(fp);
}

int carregar_arquivo_binario(LIVRO **lista_livros, int *tam_atual){
    FILE *fp; // Ponteiro que aponta para o arquivo
    fp = fopen("livros.dat", "rb"); // Abrindo o arquivo "livros.dat" para leitura

    // Se não encontra o arquivo, a função retorna 1
    if (fp == NULL){
        fprintf(stderr, "Nao foi possivel salvar o arquivo binario!\n");
        return 1;
    }

    // Lendo os livros do arquivo
    int i = 0;
    LIVRO temp;

    while (fread(&temp, sizeof(LIVRO), 1, fp) == 1){ // Testar se foi possível ler dados de uma linha do arquivo binário
        (*lista_livros)[i] = temp; // Salvar os dados no vetor
        i++;

        if ((*lista_livros)[*tam_atual - 1].id != 0){
            if(aumenta_vetor(lista_livros, tam_atual) == 0){ // Faltou espaço? Aumenta o vetor de tamanho!
                printf("Erro! So salvou %d livros. Nao foi possivel salvar mais livros!\n", i);
                return 0; // Se não dá mais pra aumentar o vetor, a função retorna 0
            }
        }
    }

    // Fecha o arquivo
    fclose(fp);

    // Se deu tudo certo, retorna 0
    return 0;
}


void salvamento_arquivo(LIVRO *lista_livros, int tam_atual){

    // Testar se tem livro registrado
    if (lista_livros[0].id == 0){
        printf("Nao ha livros registrados ate o momento!\n");
        return;
    }

    mensagem_opcoes_salvamento();

    char opcao_secundaria[100];
    int caractere;
    int entrada_valida = 0;
    
    // Entrada da opção secundária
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
    
    // O programa vai executar a função de acordo com a opção selecionada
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
    
    // Entrada da opção secundária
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

    // Criando o backup da biblioteca, caso a leitura do arquivo dê errado ou tenha ID repetido
    LIVRO *backup = *lista_livros;
    int tam_backup = *tam_atual;

    // Reinicia o vetor
    *lista_livros = NULL;
    *tam_atual = TAM_INICIAL;
    aloca_vetor(lista_livros, *tam_atual);

    // Se não der nem pra alocar o vetor, o programa vai ser encerrado na função main
    if(*lista_livros == NULL){
        printf("Erro! Nao foi possivel alocar o vetor, e por isso o programa sera encerrado!\n");
        return 1;
    }
    inicializa_vetor(*lista_livros, *tam_atual);

    int resultado_carregamento;
    
    if (strcmp(opcao_secundaria, "6.0") == 0) {
        resultado_carregamento = carregar_arquivo_texto(lista_livros, tam_atual);        
    } else if (strcmp(opcao_secundaria, "6.1") == 0){
        resultado_carregamento = carregar_arquivo_binario(lista_livros, tam_atual);
    }

    // Mensagem para caso o id seja repetido
    if((detecta_id_repetido(lista_livros, tam_atual) == 1) && (resultado_carregamento == 0)){
        printf("Nao foi possivel carregar dados do arquivo. Detectado pelo menos um ID repetido!\n");
    }

    // Estabelecendo o backup para a falha no carregamento do arquivo e para a ocorrência de id repetido
    if((resultado_carregamento == 1) || ((detecta_id_repetido(lista_livros, tam_atual) == 1) && (resultado_carregamento == 0))){

        // Reinicia o vetor
        free(*lista_livros);
        *lista_livros = NULL;
        *tam_atual = TAM_INICIAL;
        aloca_vetor(lista_livros, *tam_atual);
        // Se não der nem pra alocar o vetor, o programa vai ser encerrado na função main
        if(*lista_livros == NULL){
            printf("Erro! Nao foi possivel alocar o vetor, e por isso o programa sera encerrado!\n");
            return 1;
        }
        inicializa_vetor(*lista_livros, *tam_atual);

        // Registrar os dados novamente
        *tam_atual = tam_backup;
        int i = 0;

        while ((i < *tam_atual) || ((backup[i].id != 0))){
            (*lista_livros)[i].id = backup[i].id;
            strcpy((*lista_livros)[i].titulo, backup[i].titulo);
            strcpy((*lista_livros)[i].autor, backup[i].autor);
            (*lista_livros)[i].ano = backup[i].ano;
            strcpy((*lista_livros)[i].categoria, backup[i].categoria);

            if ((*lista_livros)[*tam_atual - 1].id != 0){
                if(aumenta_vetor(lista_livros, tam_atual) == 0){
                    printf("Erro! Nao foi possivel salvar mais livros!\n");
                    return 0;
                }
            }

            i++;
        }
 
    }

    // Liberar a memória do backup
    free(backup);

    // Se deu tudo certo, retorna 0
    return 0;

}

void salvamento_arquivo_saida(LIVRO *lista_livros, int tam_atual){

    mensagem_opcoes_salvamento_saida();

    char opcao_secundaria[100];
    int caractere;
    int entrada_valida = 0;
    
    // Entrada da opção secundária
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
    
    // O programa vai executar a função de acordo com a opção selecionada
    if (strcmp(opcao_secundaria, "8.0.0") == 0) {
        salvar_arquivo_texto(lista_livros, tam_atual);
    } else if (strcmp(opcao_secundaria, "8.0.1") == 0){
        salvar_arquivo_binario(lista_livros, tam_atual);
    }

}