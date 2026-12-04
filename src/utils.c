#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "livro.h"
#include "utils.h"

void mensagem_apresentacao(){
    printf("Ola! Seja bem-vindo(a) ao Sistema de Gerenciamento de Biblioteca!\n");
    printf("Nesse sistema, voce podera cadastrar livros, alem de lista-los, armazena-los ou remove-los, caso necessario!\n");
    printf("Vamos nessa?\n");
}

void mensagem_opcoes(){
    printf("\nMENU PRINCIPAL\n");
    printf("1 - Cadastrar livros;\n");
    printf("2 - Ordenar e listar todos os livros;\n");
    printf("3 - Buscar livro;\n");
    printf("4 - Remover livro;\n");
    printf("5 - Salvar dados;\n");
    printf("6 - Carregar dados de arquivo;\n");
    printf("7 - Gerar relatorios;\n");
    printf("8 - Fechar o sistema.\n\n");
}

void mensagem_opcoes_saida_1(){
    printf("Parece que voce quer sair do programa. O que deseja fazer? Lembre-se que ainda nao ha livros registrados.\n");
    printf("8.0 - Sair sem salvar;\n");
    printf("8.1 - Voltar ao menu principal.\n\n");
}

void mensagem_opcoes_saida_2(){
    printf("Parece que voce quer sair do programa. O que deseja fazer?\n");
    printf("8.0 - Salvar e sair;\n");
    printf("8.1 - Sair sem salvar;\n");
    printf("8.2 - Voltar ao menu principal.\n\n");
}

void mensagem_opcoes_listagem(){
    printf("Como deseja ordenar a lista?\n");
    printf("2.0 - Ordenar por ID;\n");
    printf("2.1 - Ordenar por titulo;\n");
    printf("2.2 - Ordenar por autor;\n");
    printf("2.3 - Ordenar por ano;\n");
    printf("2.4 - Ordenar por categoria;\n");
    printf("2.5 - Nao ordenar.\n\n");
}

void mensagem_opcoes_busca(){
    printf("Deseja fazer a busca por qual campo?\n");
    printf("3.0 - Busca por titulo;\n");
    printf("3.1 - Busca por autor;\n");
    printf("3.2 - Busca por categoria.\n\n");
}

void mensagem_opcoes_salvamento(){
    printf("Em qual tipo de arquivo deseja salvar?\n");
    printf("5.0 - Arquivo de texto;\n");
    printf("5.1 - Arquivo binario;\n\n");
}

void mensagem_opcoes_salvamento_saida(){
    printf("Em qual tipo de arquivo deseja salvar?\n");
    printf("8.0.0 - Arquivo de texto;\n");
    printf("8.0.1 - Arquivo binario;\n\n");
}

void mensagem_opcoes_carregamento(){
    printf("Qual tipo de arquivo deseja carregar?\n");
    printf("6.0 - Arquivo de texto;\n");
    printf("6.1 - Arquivo binario;\n\n");    
}

// Limpa o buffer de entrada
void limpador_buffer (int *ch){
    while((*ch = getchar()) != '\n' && *ch != EOF);
}

// Remove os espaços que estiverem nas extremidades da string
void remove_espacos_beiradas (char *string){

    // 1. Avança o ponteiro inicial sobre os espaços do começo
    char *inicio = string;
    while (isspace((unsigned char)*inicio)) {
        inicio++;
    }

    // 2. Encontra o fim da string e recua sobre os espaços do final
    char *fim = inicio + strlen(inicio);
    while (fim > inicio && isspace((unsigned char)*(fim - 1))) {
        fim--;
    }

    // 3. Termina a string no novo fim
    *fim = '\0';

    // 4. Se o endereço guardado em 'inicio' é diferente do endreço guardado em 'string', move o conteúdo para o começo do buffer
    if (inicio != string) {
        memmove(string, inicio, fim - inicio + 1); // +1 para copiar o '\0'
    }

}

// Remove os espaços extras que estiverem entre as palavras
void remove_espacos_entre_palavras (char *string){
    int i = 0;
    int j;
    int len = strlen(string); // Tamanho da string
    while(i < len){ // Percorrendo a string
        // Se encontrado espaço extra, move o conteúdo para a esquerda
        if((string[i] == ' ') && (string[i + 1] == ' ')){
            for(j = i; j < len; j++){
                string[j] = string[j + 1];
            }
            len--; // Consequentemente, o tamanho da string diminui (o '\0' ja se move)
        }
        // Se não tem espaço extra, analisa o próximo elemento da string
        else{
            i++;
        }
          
    }

}

// Auxiliar para a função qsort
int comparar_crescente_id(const void *p1, const void *p2){
    const LIVRO *a = (const LIVRO *)p1;
    const LIVRO *b = (const LIVRO *)p2;

    const int s1 = (*a).id;
    const int s2 = (*b).id;

    return (s1 > s2) - (s1 < s2);

}

// Auxiliar para a função qsort
int comparar_crescente_ano(const void *p1, const void *p2){
    const LIVRO *a = (const LIVRO *)p1;
    const LIVRO *b = (const LIVRO *)p2;

    const int s1 = (*a).ano;
    const int s2 = (*b).ano;

    return (s1 > s2) - (s1 < s2); 
}

// Auxiliar para a função qsort
int sem_diferenciar_maiuscula_minuscula_titulo(const void *p1, const void *p2){ 
    const LIVRO *a = (const LIVRO *)p1; // Como p1 é do tipo void, é preciso fazer um casting para endereço de const LIVRO
    const LIVRO *b = (const LIVRO *)p2; // Como p2 é do tipo void, é preciso fazer um casting para endereço de const LIVRO

    const char *s1 = (*a).titulo; // Como a é um ponteiro pra struct, a variável s1 guardará o endereço do primeiro elemento da primeira string
    const char *s2 = (*b).titulo; // Como b é um ponteiro pra struct, a variável s2 guardará o endereço do primeiro elemento da segunda string

    while (*s1 != '\0' && *s2 != '\0') {
        unsigned char c1 = (unsigned char)*s1; // c1 recebe o valor contido no endereço do elemento atual da primeira string
        unsigned char c2 = (unsigned char)*s2; // c2 recebe o valor contido no endereço do elemento atual da segunda string

        int l1 = tolower(c1); // converte c1 para minúscula
        int l2 = tolower(c2); // converte c2 para minuscula

        if (l1 != l2)
            return l1 - l2; // negativo se l1 < l2, zero se l1 = l2, positivo se l1 > l2

        s1++; // Incremento do endereço de s1 em 1 byte
        s2++; // Incremento do endereço de s2 em 1 byte
    }

    return (unsigned char)*s1 - (unsigned char)*s2; // se os nomes são iguais, s1 = s2, retorna 0
}

// Auxiliar para a função qsort
int sem_diferenciar_maiuscula_minuscula_autor(const void *p1, const void *p2){ 
    const LIVRO *a = (const LIVRO *)p1; // Como p1 é do tipo void, é preciso fazer um casting para endereço de const LIVRO
    const LIVRO *b = (const LIVRO *)p2; // Como p2 é do tipo void, é preciso fazer um casting para endereço de const LIVRO

    const char *s1 = (*a).autor; // Como a é um ponteiro pra struct, a variável s1 guardará o endereço do primeiro elemento da primeira string
    const char *s2 = (*b).autor; // Como b é um ponteiro pra struct, a variável s2 guardará o endereço do primeiro elemento da segunda string

    while (*s1 != '\0' && *s2 != '\0') {
        unsigned char c1 = (unsigned char)*s1; // c1 recebe o valor contido no endereço do elemento atual da primeira string
        unsigned char c2 = (unsigned char)*s2; // c2 recebe o valor contido no endereço do elemento atual da segunda string

        int l1 = tolower(c1); // converte c1 para minúscula
        int l2 = tolower(c2); // converte c2 para minuscula

        if (l1 != l2)
            return l1 - l2; // negativo se l1 < l2, zero se l1 = l2, positivo se l1 > l2

        s1++; // Incremento do endereço de s1 em 1 byte
        s2++; // Incremento do endereço de s2 em 1 byte
    }

    return (unsigned char)*s1 - (unsigned char)*s2; // se os nomes são iguais, s1 = s2, retorna 0
}

// Auxiliar para a função qsort
int sem_diferenciar_maiuscula_minuscula_categoria(const void *p1, const void *p2){ 
    const LIVRO *a = (const LIVRO *)p1; // Como p1 é do tipo void, é preciso fazer um casting para endereço de const LIVRO
    const LIVRO *b = (const LIVRO *)p2; // Como p2 é do tipo void, é preciso fazer um casting para endereço de const LIVRO

    const char *s1 = (*a).categoria; // Como a é um ponteiro pra struct, a variável s1 guardará o endereço do primeiro elemento da primeira string
    const char *s2 = (*b).categoria; // Como b é um ponteiro pra struct, a variável s2 guardará o endereço do primeiro elemento da segunda string

    while (*s1 != '\0' && *s2 != '\0') {
        unsigned char c1 = (unsigned char)*s1; // c1 recebe o valor contido no endereço do elemento atual da primeira string
        unsigned char c2 = (unsigned char)*s2; // c2 recebe o valor contido no endereço do elemento atual da segunda string

        int l1 = tolower(c1); // converte c1 para minúscula
        int l2 = tolower(c2); // converte c2 para minuscula

        if (l1 != l2)
            return l1 - l2; // negativo se l1 < l2, zero se l1 = l2, positivo se l1 > l2

        s1++; // Incremento do endereço de s1 em 1 byte
        s2++; // Incremento do endereço de s2 em 1 byte
    }

    return (unsigned char)*s1 - (unsigned char)*s2; // se os nomes são iguais, s1 = s2, retorna 0
}