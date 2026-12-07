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

