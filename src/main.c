#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "arquivo.h"
#include "livro.h"
#include "utils.h"
#include "vetor.h"

#define TAM_INICIAL 2

int main (){

    // Inicializa o vetor
    int tamanho_atual = TAM_INICIAL;
    LIVRO *lista_livros = NULL;
    aloca_vetor(&lista_livros, tamanho_atual);
    // Controle de erro na alocação do vetor
    if(lista_livros == NULL){
        printf("Erro! Nao foi possivel alocar o vetor de livros, e por isso o programa sera encerrado :(\n");
        return 1;
    }
    inicializa_vetor(lista_livros, tamanho_atual);

    int opcao_principal;
    char opcao_secundaria[100];

    int caractere;
    int entrada_valida;

    mensagem_apresentacao();

    // Até que se encerre o programa, o menu principal aparecerá repetidamente
    while (1){
        
        opcao_principal = 0;    
        entrada_valida = 0;
        

        // Opções do menu principal
        mensagem_opcoes();

        // Testando a entrada do usuário em relação a opção principal
        do {

            printf("Selecione uma opcao, digitando o numero correspondente (de 1 a 8): ");
            if ((scanf("%d", &opcao_principal) == 1) && (opcao_principal >= 1) && (opcao_principal <= 8)){
                entrada_valida = 1;
            } else {
                printf("\nOpcao invalida! Tente novamente!\n");
            }
            limpador_buffer(&caractere);

        } while (!entrada_valida && caractere != EOF);

        printf("\nOpcao selecionada: %d\n", opcao_principal);

        // O programa vai executar a função de acordo com a opção selecionada
        switch (opcao_principal){
            case 1:
                cadastrar_livro(&lista_livros, &tamanho_atual);
                break;
            case 2:
                listar_livros(lista_livros, tamanho_atual);
                break;
            case 3:
                buscar_livro(lista_livros, tamanho_atual);
                break;
            case 4:
                remover_livro(&lista_livros, &tamanho_atual);
                break;
            case 5:
                salvamento_arquivo(lista_livros, tamanho_atual);
                break;
            case 6:
                if(carregamento_arquivo(&lista_livros, &tamanho_atual) == 1){
                    return 0;
                }
                break;
            case 7:
                gerar_relatorio(lista_livros, tamanho_atual);
                break;
            case 8:
                // Se o vetor está vazio, o programa pedirá apenas duas opções
                if(lista_livros[0].id == 0){
                    entrada_valida = 0;
                    mensagem_opcoes_saida_1();
                    // Entrada da opção secundária
                    do {
                    printf("Selecione uma opcao, digitando a string correspondente (ex: 8.0): ");
                    fgets(opcao_secundaria, 100, stdin);
                    if(strchr(opcao_secundaria, '\n') == NULL){
                        limpador_buffer(&caractere);
                    }
                    else{
                        opcao_secundaria[strcspn(opcao_secundaria, "\n")] = '\0';
                    }

                    remove_espacos_beiradas(opcao_secundaria);

                    if ((strcmp(opcao_secundaria, "8.0") == 0) || (strcmp(opcao_secundaria, "8.1") == 0)){
                        entrada_valida = 1;
                    } else {
                        printf("\nOpcao invalida! Tente novamente!\n");
                    }

                    } while (!entrada_valida && caractere != EOF);

                    printf("\nOpcao selecionada: %s\n", opcao_secundaria);

                    // O programa vai executar a função de acordo com a opção selecionada
                    if (strcmp(opcao_secundaria, "8.0") == 0) {
                        free(lista_livros);
                        return 0;
                    } else if (strcmp(opcao_secundaria, "8.1") == 0){
                        break;
                    }

                }

                entrada_valida = 0;
                mensagem_opcoes_saida_2();

                // Entrada da opção secundária
                do {

                printf("Selecione uma opcao, digitando a string correspondente (ex: 8.0): ");
                fgets(opcao_secundaria, 100, stdin);
                if(strchr(opcao_secundaria, '\n') == NULL){
                    limpador_buffer(&caractere);
                }
                else{
                    opcao_secundaria[strcspn(opcao_secundaria, "\n")] = '\0';
                }

                remove_espacos_beiradas(opcao_secundaria);

                if ((strcmp(opcao_secundaria, "8.0") == 0) || (strcmp(opcao_secundaria, "8.1") == 0) || (strcmp(opcao_secundaria, "8.2") == 0)){
                    entrada_valida = 1;
                } else {
                    printf("\nOpcao invalida! Tente novamente!\n");
                }

                } while (!entrada_valida && caractere != EOF);

                printf("\nOpcao selecionada: %s\n", opcao_secundaria);

                // O programa vai executar a função de acordo com a opção selecionada
                if (strcmp(opcao_secundaria, "8.0") == 0) {
                    salvamento_arquivo_saida(lista_livros, tamanho_atual);
                    free(lista_livros);
                    return 0;
                } else if (strcmp(opcao_secundaria, "8.1") == 0){
                    free(lista_livros);
                    return 0;
                } else if (strcmp(opcao_secundaria, "8.2") == 0){
                    break;
                }
        }

    }

}