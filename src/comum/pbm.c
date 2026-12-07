/* pbm.c - Imagem em preto e branco e leitura/escrita do formato PBM (P1) */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include "pbm.h"

#define DIMENSAO_MAXIMA 20000  /* evita malloc gigante com cabeçalho corrompido */

Imagem *imagem_criar(int largura, int altura) {
    if (largura <= 0 || altura <= 0) return NULL;

    Imagem *img = malloc(sizeof(Imagem));
    if (img == NULL) return NULL;

    img->largura = largura;
    img->altura = altura;
    /* calloc já zera: imagem começa toda branca */
    img->pixels = calloc((size_t)largura * altura, 1);
    if (img->pixels == NULL) {
        free(img);
        return NULL;
    }
    return img;
}

void imagem_liberar(Imagem *img) {
    if (img == NULL) return;
    free(img->pixels);
    free(img);
}

unsigned char imagem_get(const Imagem *img, int x, int y) {
    return img->pixels[(size_t)y * img->largura + x];
}

void imagem_set(Imagem *img, int x, int y, unsigned char valor) {
    img->pixels[(size_t)y * img->largura + x] = valor;
}
