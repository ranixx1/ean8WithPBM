/* pbm.c - Imagem em preto e branco e leitura/escrita do formato PBM (P1) */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include "pbm.h"

#define DIMENSAO_MAXIMA 20000  /* evita malloc gigante com cabeçalho corrompido */
