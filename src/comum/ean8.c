/* ean8.c - Implementação das regras do padrão EAN-8 */
#include <ctype.h>
#include <string.h>
#include "ean8.h"

#define TAM_DIGITO 7

/* Tabelas da especificação, indexadas pelo valor do dígito (0-9). */
static const char *L_CODE[10] = {
    "0001101", "0011001", "0010011", "0111101", "0100011",
    "0110001", "0101111", "0111011", "0110111", "0001011"
};
static const char *R_CODE[10] = {
    "1110010", "1100110", "1101100", "1000010", "1011100",
    "1001110", "1010000", "1000100", "1001000", "1110100"
};

static const char *MARCADOR_BORDA  = "101";   /* início e fim */
static const char *MARCADOR_CENTRO = "01010";

int ean8_calcular_verificador(const char *id) {
    int soma = 0;
    for (int i = 0; i < 7; i++) {
        int digito = id[i] - '0';
        /* A spec conta índices a partir de 1 (ímpar = peso 3).*/
        soma += (i % 2 == 0) ? 3 * digito : digito;
    }
    return (10 - soma % 10) % 10;
}

Ean8Status ean8_validar(const char *id) {
    size_t n = strlen(id);

    for (size_t i = 0; i < n; i++)
        if (!isdigit((unsigned char)id[i]))
            return EAN8_NAO_NUMERICO;

    if (n != EAN8_DIGITOS)
        return EAN8_TAMANHO_INVALIDO;

    if (ean8_calcular_verificador(id) != id[7] - '0')
        return EAN8_VERIFICADOR_INVALIDO;

    return EAN8_OK;
}

void ean8_codificar(const char *id, char *modulos) {
    char *p = modulos;

    memcpy(p, MARCADOR_BORDA, 3);   p += 3;
    for (int i = 0; i < 4; i++) {   /* 4 primeiros: L-code */
        memcpy(p, L_CODE[id[i] - '0'], TAM_DIGITO);
        p += TAM_DIGITO;
    }
    memcpy(p, MARCADOR_CENTRO, 5);  p += 5;
    for (int i = 4; i < 8; i++) {   /* 4 últimos: R-code */
        memcpy(p, R_CODE[id[i] - '0'], TAM_DIGITO);
        p += TAM_DIGITO;
    }
    memcpy(p, MARCADOR_BORDA, 3);   p += 3;
    *p = '\0';
}

/* Procura qual dígito (0-9) tem o padrão 'bits' na tabela. -1 se não achar. */
static int achar_digito(const char *bits, const char *tabela[10]) {
    for (int d = 0; d < 10; d++)
        if (strncmp(bits, tabela[d], TAM_DIGITO) == 0)
            return d;
    return -1;
}
