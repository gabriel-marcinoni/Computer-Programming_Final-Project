#include <stdio.h>
#include <string.h>
#include "arquivo.h"
#include "livro.h"
#include "utils.h"
#include "vetor.h"

int main (){

    printf("Ola! Seja bem-vindo(a) ao Sistema de Gerenciamento de Biblioteca!\n");
    printf("Nesse sistema, voce podera cadastrar livros, alem de lista-los, armazena-los ou remove-los, caso necessario!\n");
    printf("Vamos nessa?\n");

    while (1){
        
        int opcao_principal = 0;
        char opcao_secundaria[4];
        int entrada_valida = 0;
        int caractere;

        // Opções do menu principal
        printf("\nMENU PRINCIPAL\n");
        printf("1 - Cadastrar livros\n");
        printf("2 - Listar todos os livros\n");
        printf("3 - Buscar livro\n");
        printf("4 - Remover livro\n");
        printf("5 - Salvar dados\n");
        printf("6 - Carregar dados de arquivo\n");
        printf("7 - Gerar relatorios\n");
        printf("8 - Fechar o sistema\n\n");

        // Testando a entrada do usuário em relação a opção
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

        switch (opcao_principal){
            case 1:
                break;
            case 2:
                break;
            case 3:
                break;
            case 4:
                break;
            case 5:
                break;
            case 6:
                break;
            case 7:
                break;
            case 8:
                entrada_valida = 0;
                printf("Parece que voce quer sair do programa. O que deseja fazer?\n");
                printf("8.0 - Salvar e sair;\n");
                printf("8.1 - Sair sem salvar;\n");
                printf("8.2 - Voltar ao menu principal.\n\n");

                do {

                printf("Selecione uma opcao, digitando a string correspondente (ex: 8.0): ");
                fgets(opcao_secundaria, 4, stdin);
                if (strlen(opcao_secundaria) > 3){
                    opcao_secundaria[strcspn(opcao_secundaria, "\n")] = '\0';
                }
                if ((strcmp(opcao_secundaria, "8.0") == 0) || (strcmp(opcao_secundaria, "8.1") == 0) || (strcmp(opcao_secundaria, "8.2") == 0)){
                    entrada_valida = 1;
                } else {
                    printf("\nOpcao invalida! Tente novamente!\n");
                }

                if(strchr(opcao_secundaria, '\n') == NULL){
                    limpador_buffer(&caractere);
                }

                } while (!entrada_valida && caractere != EOF);

                printf("\nOpcao selecionada: %s\n", opcao_secundaria);
                if (strcmp(opcao_secundaria, "8.0") == 0) {
                    return 0;
                } else if (strcmp(opcao_secundaria, "8.1") == 0){
                    return 0;
                } else if (strcmp(opcao_secundaria, "8.2") == 0){
                    break;
                }
        }

    }

}