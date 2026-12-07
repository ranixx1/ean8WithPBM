#include <emscripten.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ean8.h"
#include "pbm.h"

#define VALOR_MAXIMO 2000

static char g_resposta[256];

static int achar_caixa(const Imagem *img, int *esq, int *dir, int *topo, int *base) {
    int achou = 0;
    *esq = img->largura;
    *dir = -1;
    *topo = img->altura;
    *base = -1;

    for (int y = 0; y < img->altura; y++) {
        for (int x = 0; x < img->largura; x++) {
            if (imagem_get(img, x, y)) {
                achou = 1;
                if (x < *esq)  *esq = x;
                if (x > *dir)  *dir = x;
                if (y < *topo) *topo = y;
                if (y > *base) *base = y;
            }
        }
    }
    return achou ? 0 : -1;
}

/* Retorna:
 *  0 -> sucesso (arquivo PBM salvo em caminho_saida)
 *  1 -> erro de validação ou parâmetros (mensagem em web_ultima_mensagem)
 *  2 -> erro de memória ou escrita de arquivo
 */
EMSCRIPTEN_KEEPALIVE
int web_gerar(const char *id, int margem, int area, int altura, const char *caminho_saida) {
    g_resposta[0] = '\0';

    if (id == NULL || caminho_saida == NULL) {
        snprintf(g_resposta, sizeof g_resposta, "Parâmetros inválidos.");
        return 1;
    }
    if (margem < 0 || margem > VALOR_MAXIMO ||
        area < 1 || area > VALOR_MAXIMO ||
        altura < 1 || altura > VALOR_MAXIMO) {
        snprintf(g_resposta, sizeof g_resposta,
                 "Margem (0..%d), largura da área (1..%d) e altura (1..%d) fora do limite.",
                 VALOR_MAXIMO, VALOR_MAXIMO, VALOR_MAXIMO);
        return 1;
    }

    Ean8Status status = ean8_validar(id);
    if (status != EAN8_OK) {
        snprintf(g_resposta, sizeof g_resposta, "%s", ean8_mensagem(status));
        return 1;
    }

    char modulos[EAN8_MODULOS + 1];
    ean8_codificar(id, modulos);

    int largura_img = EAN8_MODULOS * area + 2 * margem;
    int altura_img  = altura + 2 * margem;

    Imagem *img = imagem_criar(largura_img, altura_img);
    if (img == NULL) {
        snprintf(g_resposta, sizeof g_resposta, "Memória insuficiente.");
        return 2;
    }

    for (int m = 0; m < EAN8_MODULOS; m++) {
        if (modulos[m] != '1') continue;
        int x0 = margem + m * area;
        for (int y = margem; y < margem + altura; y++) {
            for (int x = x0; x < x0 + area; x++) {
                imagem_set(img, x, y, 1);
            }
        }
    }

    int erro = imagem_salvar_pbm(img, caminho_saida);
    imagem_liberar(img);

    if (erro) {
        snprintf(g_resposta, sizeof g_resposta, "Não foi possível gravar \"%s\".", caminho_saida);
        return 2;
    }

    snprintf(g_resposta, sizeof g_resposta, "OK (%dx%d px)", largura_img, altura_img);
    return 0;
}

/* Retorna string com o código EAN-8 decodificado (ex: "12345670")
 * ou prefixada com "ERRO: ..." caso falhe. */
EMSCRIPTEN_KEEPALIVE
const char *web_extrair(const char *caminho_entrada) {
    Imagem *img = imagem_ler_pbm(caminho_entrada);
    if (img == NULL) {
        snprintf(g_resposta, sizeof g_resposta, "ERRO: Arquivo PBM inválido ou ilegível.");
        return g_resposta;
    }

    int esq, dir, topo, base;
    if (achar_caixa(img, &esq, &dir, &topo, &base) != 0) {
        imagem_liberar(img);
        snprintf(g_resposta, sizeof g_resposta, "ERRO: Código de barras não encontrado.");
        return g_resposta;
    }

    int largura_codigo = dir - esq + 1;
    if (largura_codigo % EAN8_MODULOS != 0) {
        imagem_liberar(img);
        snprintf(g_resposta, sizeof g_resposta, "ERRO: Código de barras não encontrado.");
        return g_resposta;
    }
    int area = largura_codigo / EAN8_MODULOS;

    int y = (topo + base) / 2;
    char modulos[EAN8_MODULOS + 1];
    int uniforme = 1;

    for (int m = 0; m < EAN8_MODULOS; m++) {
        int x0 = esq + m * area;
        unsigned char cor = imagem_get(img, x0, y);
        for (int x = x0; x < x0 + area; x++) {
            if (imagem_get(img, x, y) != cor) {
                uniforme = 0;
            }
        }
        modulos[m] = cor ? '1' : '0';
    }
    modulos[EAN8_MODULOS] = '\0';

    char id[EAN8_DIGITOS + 1];
    Ean8Status status = uniforme ? ean8_decodificar(modulos, id) : EAN8_MARCADOR_INVALIDO;
    imagem_liberar(img);

    if (status == EAN8_OK) {
        snprintf(g_resposta, sizeof g_resposta, "%s", id);
    } else if (status == EAN8_VERIFICADOR_INVALIDO) {
        snprintf(g_resposta, sizeof g_resposta, "ERRO: %s", ean8_mensagem(status));
    } else {
        snprintf(g_resposta, sizeof g_resposta, "ERRO: Código de barras não encontrado.");
    }

    return g_resposta;
}

EMSCRIPTEN_KEEPALIVE
const char *web_ultima_mensagem(void) {
    return g_resposta;
}