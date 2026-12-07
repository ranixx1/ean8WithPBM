/* pbm.h - Imagem em preto e branco e leitura/escrita do formato PBM (P1) */
#ifndef PBM_H
#define PBM_H

typedef struct {
    int largura;
    int altura;
    unsigned char *pixels;  /* largura*altura bytes; 1 = preto, 0 = branco */
} Imagem;


#endif
