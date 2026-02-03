#include <stdio.h>
#include <stdlib.h>

#include "Lista.h"
/**
 * @brief Cria uma nova lista vazia
 * 
 * @return Lista* Ponteiro para a lista criada
 */
Lista *criaLista() {
    Lista *lista = mallocSafe(sizeof(Lista));
    lista->inicio = NULL;
    lista->fim = NULL; 
    lista->tamanho = 0;     
    return lista;
}

/**
 * @brief Libera a memória alocada para uma lista
 * 
 * @param lista Ponteiro para a lista a ser liberada
 */
void liberaLista(Lista* lista) {
    if (!lista) return;

    No *aux = lista->inicio;
    
    while (aux){
        No *proximo = aux->proximo;
        free(aux);
        aux = proximo;
    }
    free(lista);
    lista = NULL;
}

/**
 * @brief Insere um novo elemento no fim da lista
 * 
 * @param lista Ponteiro para a lista
 * @param pos Posição a ser inserida
 */
void insereLista(Lista *lista, Posicao pos) {
    No *novoNo = mallocSafe(sizeof(No));
    novoNo->proximo = NULL;
    novoNo->pos.linha = pos.linha;
    novoNo->pos.coluna = pos.coluna;
    
    if(!lista) lista = criaLista();
    
    if(!lista->fim){
        lista->inicio = lista->fim = novoNo;
    }
    else{
        lista->fim->proximo = novoNo;
        lista->fim = novoNo;
    }

    lista->tamanho++;
}

/**
 * @brief Inclui os elementes da lista 'origem' ao final da lista 'destino'
 *
 * @param destino Lista de destino
 * @param origem Lista de origem
 */
void appendLista(Lista *destino, const Lista *origem){

    if (listaVazia(destino) && listaVazia(origem)) return;
    No *aux = origem->inicio;

    while (aux){
        insereLista(destino, aux->pos);
        aux = aux->proximo;
    }

}

/**
 * @brief Imprime os elementos da lista
 * 
 * @param lista Ponteiro para a lista a ser impressa
 */
void imprimeLista(const Lista *lista){
    printf("--- INFORMAÇÃO LISTA ---\n");
    printf("Tamanho: %d\n", tamanhoLista(lista));
    printf("Elementos: ");
    No *atual = lista->inicio;
    // Enquanto não atingirmos o 'fim' da lista, avançamos. 
    while(atual != lista->fim) {
    	printf("(%d, %d) -> ", atual->pos.coluna, atual->pos.linha);
        atual = atual->proximo;
    }
    if (atual) //Imprime a informação do último nó, caso ele exista
        printf("(%d, %d) -> ", atual->pos.coluna, atual->pos.linha);
    printf("NULL\n");
    printf("------------------------\n\n");
}

/**
 * @brief Verifica se a lista está vazia
 * 
 * @param lista Ponteiro para a lista
 * @return true Se a lista estiver vazia
 * @return false Se a lista não estiver vazia
 */
bool listaVazia(const Lista *lista){
    return (lista == NULL || lista->inicio == NULL);
}

/**
 * @brief Retorna o número de elementos da lista
 * 
 * @param lista Ponteiro para a lista
 * @return int Número de elementos na lista
 */
int tamanhoLista(const Lista *lista){
    return lista->tamanho;
}




