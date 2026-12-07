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

/* Calcula o dígito verificador a partir dos 7 primeiros dígitos de 'id'. */
int ean8_calcular_verificador(const char *id);

/* Valida um identificador de 8 caracteres (numérico, tamanho, verificador). */
Ean8Status ean8_validar(const char *id);

/* Converte o identificador (já validado) em 67 caracteres '0'/'1'.
 * 'modulos' deve ter espaço para EAN8_MODULOS + 1 chars. */
void ean8_codificar(const char *id, char *modulos);

/* Faz o caminho inverso: 67 módulos -> identificador de 8 dígitos.
 * 'id' deve ter espaço para EAN8_DIGITOS + 1 chars. */
Ean8Status ean8_decodificar(const char *modulos, char *id);

/* Texto de erro ou OK para exibir ao usuário. */
const char *ean8_mensagem(Ean8Status status);

#endif
