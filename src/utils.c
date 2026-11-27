#include <stdio.h>
#include "utils.h"

void mensagem_apresentacao(){
    printf("Ola! Seja bem-vindo(a) ao Sistema de Gerenciamento de Biblioteca!\n");
    printf("Nesse sistema, voce podera cadastrar livros, alem de lista-los, armazena-los ou remove-los, caso necessario!\n");
    printf("Vamos nessa?\n");
}

void mensagem_opcoes(){
    printf("\nMENU PRINCIPAL\n");
    printf("1 - Cadastrar livros\n");
    printf("2 - Listar todos os livros\n");
    printf("3 - Buscar livro\n");
    printf("4 - Remover livro\n");
    printf("5 - Salvar dados\n");
    printf("6 - Carregar dados de arquivo\n");
    printf("7 - Gerar relatorios\n");
    printf("8 - Fechar o sistema\n\n");
}

void mensagem_opcoes_saida(){
    printf("Parece que voce quer sair do programa. O que deseja fazer?\n");
    printf("8.0 - Salvar e sair;\n");
    printf("8.1 - Sair sem salvar;\n");
    printf("8.2 - Voltar ao menu principal.\n\n");
}

void limpador_buffer (int *ch){
    while((*ch = getchar()) != '\n' && *ch != EOF);
}