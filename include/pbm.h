/* pbm.h - Imagem em preto e branco e leitura/escrita do formato PBM (P1) */
#ifndef PBM_H
#define PBM_H

typedef struct {
    int largura;
    int altura;
    unsigned char *pixels;  /* largura*altura bytes; 1 = preto, 0 = branco */
} Imagem;

/* Cria imagem toda branca. Retorna NULL se falhar. */
Imagem *imagem_criar(int largura, int altura);

/* Libera a imagem e seus pixels. Aceita NULL. */
void imagem_liberar(Imagem *img);

/* Acesso a um pixel (sem checar limites; o chamador garante). */
unsigned char imagem_get(const Imagem *img, int x, int y);
void imagem_set(Imagem *img, int x, int y, unsigned char valor);

/* Grava em PBM P1 (ASCII). Retorna 0 se ok, -1 se erro. */
int imagem_salvar_pbm(const Imagem *img, const char *nome_arquivo);

/* Lê um PBM P1. Retorna NULL se o arquivo não existe ou é inválido. */
Imagem *imagem_ler_pbm(const char *nome_arquivo);


#endif
