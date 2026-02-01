#include <stdio.h>
#include <stdlib.h>

#include "Pilha.h"

/**
 * @brief Estrutura de dados para representar um nó da pilha
 * 
 */
typedef struct no {
    Imagem *imagem;
    struct no *proximo;
} No;
struct imagem {
    int largura;   /* Número de colunas (largura) da imagem em pixels */
    int altura;    /* Número de linhas (altura) da imagem em pixels */
    int maxval;    /* Valor máximo dos pixels (deixe sempre 255)*/
    Cor **pixel;   /* Matriz altura x largura de pixels com os níveis RGB */
};
/**
 * @brief Estrutura de dados para representar uma pilha
 * 
 */
struct pilha {
    No *inicio;
    int n;
};

/**
 * @brief Cria uma nova pilha vazia
 * 
 * @return Pilha* Ponteiro para a pilha criada
 */
Pilha *criaPilha() {
    Pilha *p = malloc(sizeof(Pilha));
    p->inicio = NULL;
    p->n = 0;
    return p;
}

/**
 * @brief Libera a memória alocada para uma pilha
 * 
 * @param pilha Ponteiro para a pilha a ser liberada
 */
void liberaPilha(Pilha *pilha) {

    if (pilha == NULL) return;
    
    No *aux1 = pilha->inicio;

    while (aux1){
        No *aux2 = aux1->proximo;

        if(aux1->imagem) liberaImagem(aux1->imagem);
        free(aux1);

        aux1 = aux2;
    }

    free(pilha);
}

/**
 * @brief Adiciona um elemento na pilha
 * 
 * @param pilha Ponteiro para a pilha
 * @param img Ponteiro para a imagem a ser adicionada
 */
void pushPilha(Pilha *pilha, Imagem *img) {
    
    if(pilha == NULL) return;
    
    No *aux = pilha->inicio;

    pilha->inicio = mallocSafe(sizeof(No));
    pilha->n ++;
    pilha->inicio->imagem = img;
    
    pilha->inicio->proximo = aux;

   return;
}

/**
 * @brief Remove o elemento do topo da pilha
 * 
 * @param pilha Ponteiro para a pilha
 */
void popPilha(Pilha *pilha) {
    if (pilha == NULL || pilha->inicio == NULL) return;
    
    No *aux = pilha->inicio->proximo;

    liberaImagem(pilha->inicio->imagem);
    free(pilha->inicio);

    pilha->inicio = aux;
    pilha->n--;
    return;
}

/**
 * @brief Retorna o elemento do topo da pilha
 * 
 * @param pilha Ponteiro para a pilha
 * @return Imagem* Ponteiro para a imagem do topo da pilha
 */
Imagem *topPilha(Pilha *pilha){

    if(pilha == NULL || pilha->inicio == NULL) return NULL; 

    return pilha->inicio->imagem;
    
}

/**
 * @brief Verifica se a pilha está vazia
 * 
 * @param pilha Ponteiro para a pilha
 * @return true Se a pilha estiver vazia
 * @return false Se a pilha não estiver vazia
 */
bool pilhaVazia(Pilha *pilha) {
    return pilha == NULL || pilha->inicio == NULL;
}

/**
 * @brief Retorna o tamanho da pilha
 * 
 * @param pilha Ponteiro para a pilha
 * @return int Tamanho da pilha
 */
int tamanhoPilha(Pilha *pilha) {
    return pilha->n;
}
