/* gerar.c - Gera uma imagem PBM com código de barras EAN-8
 *
 * Uso: ./gerar IDENTIFICADOR [margem] [largura_area] [altura] [arquivo]
 *   margem        espaçamento lateral em pixels (padrão 4)
 *   largura_area  pixels por área/módulo        (padrão 3)
 *   altura        altura das barras em pixels   (padrão 50)
 *   arquivo       nome do PBM de saída          (padrão codigo.pbm)
 */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ean8.h"
#include "pbm.h"

#define MARGEM_PADRAO   4
#define AREA_PADRAO     3
#define ALTURA_PADRAO   50
#define ARQUIVO_PADRAO  "codigo.pbm"
#define VALOR_MAXIMO    2000   /* limite sensato para não gerar imagem absurda */

/* Converte texto em inteiro dentro de [minimo, VALOR_MAXIMO]. 0 se ok. */
static int ler_argumento(const char *texto, const char *nome, int minimo, int *destino) {
    char *fim;
    long v = strtol(texto, &fim, 10);
    if (*texto == '\0' || *fim != '\0' || v < minimo || v > VALOR_MAXIMO) {
        fprintf(stderr, "Erro: %s deve ser um inteiro entre %d e %d.\n",
                nome, minimo, VALOR_MAXIMO);
        return -1;
    }
    *destino = (int)v;
    return 0;
}

static int arquivo_existe(const char *nome) {
    FILE *f = fopen(nome, "r");
    if (f == NULL) return 0;
    fclose(f);
    return 1;
}

/* Pergunta se pode sobrescrever. Retorna 1 só se a resposta for sim. */
static int confirmar_sobrescrita(const char *nome) {
    char resposta[16];
    printf("O arquivo \"%s\" já existe. Deseja sobrescrevê-lo? (s/n): ", nome);
    if (fgets(resposta, sizeof resposta, stdin) == NULL) return 0;
    return tolower((unsigned char)resposta[0]) == 's';
}

int main(int argc, char *argv[]) {
    if (argc < 2 || argc > 6) {
        fprintf(stderr, "Uso: %s IDENTIFICADOR [margem] [largura_area] [altura] [arquivo]\n",
                argv[0]);
        return 1;
    }

    const char *id = argv[1];
    int margem = MARGEM_PADRAO, area = AREA_PADRAO, altura = ALTURA_PADRAO;
    const char *arquivo = ARQUIVO_PADRAO;

    /* Opcionais: só sobrescrevem o padrão se foram informados */
    if (argc > 2 && ler_argumento(argv[2], "margem", 0, &margem) != 0) return 1;
    if (argc > 3 && ler_argumento(argv[3], "largura da área", 1, &area) != 0) return 1;
    if (argc > 4 && ler_argumento(argv[4], "altura", 1, &altura) != 0) return 1;
    if (argc > 5) arquivo = argv[5];

    Ean8Status status = ean8_validar(id);
    if (status != EAN8_OK) {
        fprintf(stderr, "Erro: %s.\n", ean8_mensagem(status));
        return 1;
    }

    if (arquivo_existe(arquivo) && !confirmar_sobrescrita(arquivo)) {
        fprintf(stderr, "Erro: arquivo resultante já existe.\n");
        return 1;
    }

    /* 1. identificador -> 67 módulos de '0'/'1' */
    char modulos[EAN8_MODULOS + 1];
    ean8_codificar(id, modulos);

    /* 2. dimensões: largura = 67 módulos * pixels por módulo + 2 margens */
    int largura_img = EAN8_MODULOS * area + 2 * margem;
    int altura_img  = altura + 2 * margem;

    Imagem *img = imagem_criar(largura_img, altura_img);
    if (img == NULL) {
        fprintf(stderr, "Erro: memória insuficiente.\n");
        return 1;
    }

    /* 3. pinta cada módulo '1' como um retângulo preto (area x altura) */
    for (int m = 0; m < EAN8_MODULOS; m++) {
        if (modulos[m] != '1') continue;
        int x0 = margem + m * area;
        for (int y = margem; y < margem + altura; y++)
            for (int x = x0; x < x0 + area; x++)
                imagem_set(img, x, y, 1);
    }

    int erro = imagem_salvar_pbm(img, arquivo);
    imagem_liberar(img);

    if (erro) {
        fprintf(stderr, "Erro: não foi possível gravar \"%s\".\n", arquivo);
        return 1;
    }
    printf("Imagem \"%s\" gerada (%dx%d pixels).\n", arquivo, largura_img, altura_img);
    return 0;
}
