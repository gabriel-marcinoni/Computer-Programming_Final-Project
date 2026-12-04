#ifndef UTILS_H
#define UTILS_H

void mensagem_apresentacao();
void mensagem_opcoes();
void mensagem_opcoes_saida_1();
void mensagem_opcoes_saida_2();
void mensagem_opcoes_listagem();
void mensagem_opcoes_busca();
void mensagem_opcoes_salvamento();
void mensagem_opcoes_salvamento_saida();
void mensagem_opcoes_carregamento();

void limpador_buffer (int *ch);

void remove_espacos_beiradas (char *string);
void remove_espacos_entre_palavras (char *string);

int comparar_crescente_id(const void *p1, const void *p2);
int comparar_crescente_ano(const void *p1, const void *p2);

int sem_diferenciar_maiuscula_minuscula_titulo(const void *p1, const void *p2); 
// p1 e p2 vão apontar para o endereço dos elementos da string

int sem_diferenciar_maiuscula_minuscula_autor(const void *p1, const void *p2);
// p1 e p2 vão apontar para o endereço dos elementos da string

int sem_diferenciar_maiuscula_minuscula_categoria(const void *p1, const void *p2);
// p1 e p2 vão apontar para o endereço dos elementos da string

#endif