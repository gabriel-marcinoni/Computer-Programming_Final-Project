#include <stdio.h>
#include "arquivo.h"
#include "livro.h"
#include "utils.h"
#include "vetor.h"

int main (){

    printf("Ola! Seja bem-vindo(a) ao Sistema de Gerenciamento de Biblioteca!\n");
    printf("Nesse sistema, voce podera cadastrar livros, alem de lista-los, armazena-los ou remove-los, caso necessario!\n");
    printf("Vamos nessa?\n");

    // while (1){
        
        int opcao;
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
            if ((scanf("%d", &opcao) == 1) && (opcao >= 1) && (opcao <= 8)){
                entrada_valida = 1;
            } else {
                printf("\nOpcao invalida! Tente novamente!\n");
            }
            while((caractere = getchar() != '\n') && (caractere != EOF));

        } while (!entrada_valida && caractere != EOF);

        
        
    // }
    // Evitar o loop infinito nesse início de trabalho
    return 0;
}