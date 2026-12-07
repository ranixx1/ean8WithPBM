/* ean8.h - Regras do padrão EAN-8 (compartilhado entre gerar e extrair) */
#ifndef EAN8_H
#define EAN8_H

#define EAN8_DIGITOS 8   /* 7 de informação + 1 verificador            */
#define EAN8_MODULOS 67  /* 3 + 28 + 5 + 28 + 3 áreas                  */

typedef enum {
    EAN8_OK = 0,
    EAN8_NAO_NUMERICO,
    EAN8_TAMANHO_INVALIDO,
    EAN8_VERIFICADOR_INVALIDO,
    EAN8_MARCADOR_INVALIDO,
    EAN8_DIGITO_DESCONHECIDO
} Ean8Status;

#endif
