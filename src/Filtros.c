#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "Imagem.h"
#include "Filtros.h"

// Define direcoes que sao utilizadas em deslocamentoHorizontal,
//funcao chamada em meuFiltro
typedef enum {ESQUERDA, DIREITA} Direcao;

struct imagem {
    int largura;   /* Número de colunas (largura) da imagem em pixels */
    int altura;    /* Número de linhas (altura) da imagem em pixels */
    int maxval;    /* Valor máximo dos pixels (deixe sempre 255)*/
    Cor **pixel;   /* Matriz altura x largura de pixels com os níveis RGB */
};
/**
 * @brief Converte uma imagem para escala de cinza
 * 
 * @param img Ponteiro para a imagem a ser convertida
 */
void escalaDeCinzaImagem(Imagem *img){
    
    if (img == NULL || img->pixel == NULL) return;

    for (int i = 0; i < img->altura; i++)
        for (int j = 0; j < img->largura; j++){

            Byte cinza = 0.3*img->pixel[i][j].r + 0.59*img->pixel[i][j].g + 0.11*img->pixel[i][j].b;
            img->pixel[i][j].r = img->pixel[i][j].g = img->pixel[i][j].b = cinza;
        }
}

/**
 * @brief Aplica o filtro Sobel a uma imagem
 * 
 * @param img Ponteiro para a imagem a ser filtrada
 */
void filtroSobel(Imagem *img){
    if(img == NULL || img->pixel == NULL) return;
    
    int i, j;
    // Aloca a imagem auxiliar 'medias'
    Cor **medias = mallocSafe(img->altura * sizeof(Cor *));
    for (i = 0; i < img->altura; i++) {
        medias[i] = mallocSafe(img->largura * sizeof(Cor));
    }
    // Matrizes de convolucao
    int matrizGx[3][3] = {   {1,  0, -1},
                             {2,  0, -2},
                             {1,  0, -1} };

    int matrizGy[3][3] = {   {1,  2,  1},
                             {0,  0,  0},
                             {-1, -2, -1} };

    

    for (i = 0; i < img->altura; i++){
        for (j = 0; j < img->largura; j ++){
            // Listas que guardam soma de cada parametro de Cor 
            //no molde {r, g, b}
            int soma_Gx[3] = {0,0,0}, soma_Gy[3] = {0,0,0};
            
            if (i == 0 || i == img->altura-1 || j == 0 || j == img->largura-1){ 
                soma_Gx[0] = 0;
                soma_Gx[1] = 0;
                soma_Gx[2] = 0;
                
                soma_Gy[0] = 0;
                soma_Gy[1] = 0;
                soma_Gy[2] = 0;
                continue;
            }

            for (int l = -1; l <= 1; l++){
                for(int c = -1; c <= 1; c++){
                    int lin_v = i+l;
                    int col_v = j+c;

                    if (lin_v >= 0 && lin_v <= img->altura-1 && col_v >= 0 && col_v <= img->largura-1){
                        // Soma utilizando as devidas matrizes
                        soma_Gx[0] += img->pixel[lin_v][col_v].r * matrizGx[1+l][1+c];
                        soma_Gx[1] += img->pixel[lin_v][col_v].g * matrizGx[1+l][1+c];
                        soma_Gx[2] += img->pixel[lin_v][col_v].b * matrizGx[1+l][1+c];
                        
                        soma_Gy[0] += img->pixel[lin_v][col_v].r * matrizGy[1+l][1+c];
                        soma_Gy[1] += img->pixel[lin_v][col_v].g * matrizGy[1+l][1+c];
                        soma_Gy[2] += img->pixel[lin_v][col_v].b * matrizGy[1+l][1+c];
                        
                    }
                }
            }
            // Ajusta as somas para se transformarem em cores da imagem auxiliar 'medias'
            medias[i][j].r = ajustaCor(sqrt(pow((soma_Gx[0]),2) + pow((soma_Gy[0]),2)));
            medias[i][j].g = ajustaCor(sqrt(pow((soma_Gx[1]),2) + pow((soma_Gy[1]),2)));
            medias[i][j].b = ajustaCor(sqrt(pow((soma_Gx[2]),2) + pow((soma_Gy[2]),2)));
        }
    }
    // Realiza copia profunda de 'medias' para imagem apos sair do loop 
    for (i = 0; i < img->altura; i++){
        for(j = 0; j < img->largura; j++)
            recolorePixel (img, i, j, medias[i][j]);
    }
    // Libera a imagem auxiliar medias
    for(i = 0; i < img->altura; i++)
        free(medias[i]);
    free(medias);
}

/**
 * @brief Aplica o filtro Laplace a uma imagem
 * 
 * @param img Ponteiro para a imagem a ser filtrada
 */
void deteccaoBordasLaplace(Imagem *img) {
    if(img == NULL || img->pixel == NULL) return;
    
    int i, j;

    Cor **matriz_aux = mallocSafe(img->altura * sizeof(Cor *));
    for (i = 0; i < img->altura; i++) {
        matriz_aux[i] = mallocSafe(img->largura * sizeof(Cor));
    }
    
    int matriz_laplace[3][3] = {{ 0,  -1,  0},
                                {-1,   4, -1},
                                { 0,  -1,  0} };

    for (i = 0; i < img->altura; i++){
        for (j = 0; j < img->largura; j ++){
            int soma[3] = {0,0,0};

            for (int l = -1; l <= 1; l++){
                for(int c = -1; c <= 1; c++){
                    int lin_v = i+l;
                    int col_v = j+c;

                    if (lin_v >= 0 && lin_v <= img->altura-1 && col_v >= 0 && col_v <= img->largura-1){
                    
                        soma[0] += img->pixel[lin_v][col_v].r * matriz_laplace[1+l][1+c];
                        soma[1] += img->pixel[lin_v][col_v].g * matriz_laplace[1+l][1+c];
                        soma[2] += img->pixel[lin_v][col_v].b * matriz_laplace[1+l][1+c]; 
                    }
                }
            }
            matriz_aux[i][j].r = ajustaCor(soma[0]);
            matriz_aux[i][j].g = ajustaCor(soma[1]);
            matriz_aux[i][j].b = ajustaCor(soma[2]);
        }
    }
    for (i = 0; i < img->altura; i++){
        for(j = 0; j < img->largura; j++)
            recolorePixel (img, i, j, matriz_aux[i][j]);
    }

    for(i = 0; i < img->altura; i++)
        free(matriz_aux[i]);
    free(matriz_aux);
    
    
}

/**
 * @brief Aplica um efeito de aberracao cromatica junto com uma
 * mudanca na paleta de cores
 * 
 * @param img Ponteiro para a imagem a ser filtrada
 */
void aberracaoCromaticaTv(Imagem *img){

    Imagem *copia_img = copiaImagem(img);

    for (int i = 0; i < img->altura; i++){
        for (int j = 10; j < img->largura; j++){
            for(int k = 10, p = 0; k > 0 && p < 10; k--, p++){
                // Deslocamento dos tons r,g e b em direcoes diferentes e soma 
                //algumas unidades para mudar a paleta de cores
                if (i-p > 0){
                    img->pixel[i-p][j].r = ajustaCor(copia_img->pixel[i][j-k].r +15);
                }
                if (i+p < img->altura-1 && j+k < img->largura-1){
                    img->pixel[i+p][j].b = ajustaCor(copia_img->pixel[i][j+k].b +30);
                }
                if (i+p < img->altura-1){
                    
                    img->pixel[i][j-k].g = ajustaCor(copia_img->pixel[i+p][j].g +30);
                }
            }
            img->pixel[i][j].b = copia_img->pixel[i][j-1].b;
        }
    }
    liberaImagem(copia_img);
}
/**
 * @brief Aplica um deslocamento horizontal de uma area dada
 * 
 * @param img Ponteiro para a imagem a ser filtrada
 * @param altura_min aonde comeca a altura da area que sera deslocada
 * @param altura_max aonde termina a altura da area que sera deslocada
 * @param Direcao direcao aonde para aonde a area sera deslocada (direita ou esquerda)
 */
void deslocaHorizontal(Imagem *img, int altura_min, int altura_max, Direcao direcao, int intensidade){
    int desloc = direcao == ESQUERDA ? intensidade : -intensidade;
    Imagem *copia_img = copiaImagem(img);

    for (int i = altura_min; i < altura_max; i++) {

        if (direcao == ESQUERDA) {
            // Desloca para a esquerda
            for (int j = img->largura - 1; j >= 0; j--) {
                if (j+desloc < img->largura && j+desloc >= 0)
                    img->pixel[i][j] = copia_img->pixel[i][j + desloc];
            }
        } else {
            // Desloca para a direita
            for (int j = 0; j < img->largura; j++) {
                if (j+desloc >= 0 && j+desloc < img->largura)
                    img->pixel[i][j] = copia_img->pixel[i][j + desloc];
            }
        }
    }
    liberaImagem(copia_img);
}
/**
 * @brief Aplica um filtro que acrescenta ruido/listas inspiradas tvs antigas
 * 
 * @param img Ponteiro para a imagem a ser filtrada
 */
void listasTv(Imagem *img){
    for (int i = 0; i < img->altura; i += 5)
        for (int j = 0; j < img->largura; j++){
            img->pixel[i][j].r = ajustaCor( img->pixel[i][j].r - 10);
            img->pixel[i][j].g = ajustaCor( img->pixel[i][j].g - 10);
            img->pixel[i][j].g = ajustaCor( img->pixel[i][j].b - 10);
        }
}

/**
 * @brief Aplica um filtro personalizado a uma imagem
 * 
 * @param img Ponteiro para a imagem a ser filtrada
 */
void meuFiltro(Imagem *img){
    // Aplica o efeito de aberracao cromatica diretamente na imagem junto 
    //a uma modficaccao nos tons
    aberracaoCromaticaTv(img);

    // Desloca algumas regioes para causar o efeito de glitch 
    deslocaHorizontal(img,img->altura*0.05,img->altura*0.1, ESQUERDA, 20);
    deslocaHorizontal(img,img->altura*0.3,img->altura*0.38, DIREITA, 30);
    deslocaHorizontal(img,img->altura*0.65,img->altura*0.7, ESQUERDA, 15);
    deslocaHorizontal(img,img->altura*0.8,img->altura*0.85, DIREITA, 25);
    
    listasTv(img);
}