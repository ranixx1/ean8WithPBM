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

int imagem_salvar_pbm(const Imagem *img, const char *nome_arquivo) {
    FILE *f = fopen(nome_arquivo, "w");
    if (f == NULL) return -1;

    fprintf(f, "P1\n%d %d\n", img->largura, img->altura);
    for (int y = 0; y < img->altura; y++) {
        for (int x = 0; x < img->largura; x++)
            fputc(imagem_get(img, x, y) ? '1' : '0', f);
        fputc('\n', f);
    }

    /* fclose também pode falhar (disco cheio, por exemplo) */
    return fclose(f) == 0 ? 0 : -1;
}

/* Pula espaços e comentários (# até o fim da linha) e lê um inteiro positivo.
 * Retorna 0 se ok, -1 se não houver número. */
static int ler_inteiro(FILE *f, int *valor) {
    int c;
    do {
        c = fgetc(f);
        if (c == '#')
            while (c != '\n' && c != EOF) c = fgetc(f);
    } while (c != EOF && isspace(c));

    if (!isdigit(c)) return -1;

    long n = 0;
    while (isdigit(c)) {
        n = n * 10 + (c - '0');
        if (n > DIMENSAO_MAXIMA) return -1;
        c = fgetc(f);
    }
    *valor = (int)n;
    return 0;
}
