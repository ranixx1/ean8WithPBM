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
