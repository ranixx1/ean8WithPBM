/* extrair.c - Extrai o identificador de um código de barras EAN-8 em PBM
 *
 * Uso: ./extrair arquivo.pbm
 */
#include <stdio.h>
#include "ean8.h"
#include "pbm.h"

/* Procura a menor caixa que contém todos os pixels pretos.
 * Retorna 0 se há algum pixel preto, -1 se a imagem é toda branca. */
static int achar_caixa(const Imagem *img, int *esq, int *dir, int *topo, int *base) {
    int achou = 0;
    *esq = img->largura; *dir = -1; *topo = img->altura; *base = -1;

    for (int y = 0; y < img->altura; y++)
        for (int x = 0; x < img->largura; x++)
            if (imagem_get(img, x, y)) {
                achou = 1;
                if (x < *esq)  *esq = x;
                if (x > *dir)  *dir = x;
                if (y < *topo) *topo = y;
                if (y > *base) *base = y;
            }
    return achou ? 0 : -1;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s arquivo.pbm\n", argv[0]);
        return 1;
    }

    Imagem *img = imagem_ler_pbm(argv[1]);
    if (img == NULL) {
        fprintf(stderr, "Erro: arquivo inválido.\n");
        return 1;
    }

    int esq, dir, topo, base;
    if (achar_caixa(img, &esq, &dir, &topo, &base) != 0) {
        printf("Código de barras não encontrado.\n");
        imagem_liberar(img);
        return 1;
    }

    /* O código começa e termina com barra (marcador 101), então a caixa dos
     * pixels pretos tem exatamente 67 módulos de largura. Isso nos dá a
     * largura da área sem depender da margem usada na geração. */
    int largura_codigo = dir - esq + 1;
    if (largura_codigo % EAN8_MODULOS != 0) {
        printf("Código de barras não encontrado.\n");
        imagem_liberar(img);
        return 1;
    }
    int area = largura_codigo / EAN8_MODULOS;

    /* Amostra uma linha no meio da altura, no centro de cada módulo.
     * Também confere que todos os pixels do módulo têm a mesma cor. */
    int y = (topo + base) / 2;
    char modulos[EAN8_MODULOS + 1];
    int uniforme = 1;

    for (int m = 0; m < EAN8_MODULOS; m++) {
        int x0 = esq + m * area;
        unsigned char cor = imagem_get(img, x0, y);
        for (int x = x0; x < x0 + area; x++)
            if (imagem_get(img, x, y) != cor) uniforme = 0;
        modulos[m] = cor ? '1' : '0';
    }
    modulos[EAN8_MODULOS] = '\0';

    char id[EAN8_DIGITOS + 1];
    Ean8Status status = uniforme ? ean8_decodificar(modulos, id) : EAN8_MARCADOR_INVALIDO;
    imagem_liberar(img);

    if (status == EAN8_OK) {
        printf("%s\n", id);
        return 0;
    }
    if (status == EAN8_VERIFICADOR_INVALIDO)
        fprintf(stderr, "Erro: %s.\n", ean8_mensagem(status));
    else
        printf("Código de barras não encontrado.\n");
    return 1;
}
