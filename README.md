# Código de barras EAN-8 em PBM

Dois programas em C:

- **`gerar`**: recebe um identificador de 8 dígitos e cria uma imagem PBM com o código de barras EAN-8.
- **`extrair`**: lê uma imagem PBM com um código de barras EAN-8 e imprime o identificador.

- Testar no navegador: acesse a versão interativa em ranixx1.github.io/ean8WithPBM (compilada para WebAssembly via GitHub Actions).

## Requisitos

- `gcc` e `make` (Linux, macOS ou WSL no Windows).

## Compilar

Na raiz do projeto:

```
make
```

Isso cria `bin/gerar` e `bin/extrair`. Para apagar o que foi compilado:

```
make clean
```

## Gerar um código de barras

```
bin/gerar IDENTIFICADOR [margem] [largura_area] [altura] [arquivo]
```

| Argumento      | Obrigatório | Padrão       | Significado                                   |
|----------------|-------------|--------------|-----------------------------------------------|
| `IDENTIFICADOR`| sim         | -            | 8 dígitos, o último é o dígito verificador    |
| `margem`       | não         | `4`          | espaçamento lateral/vertical, em pixels       |
| `largura_area` | não         | `3`          | pixels por área (módulo) do código            |
| `altura`       | não         | `50`         | altura das barras, em pixels                  |
| `arquivo`      | não         | `codigo.pbm` | nome do PBM gerado                            |

Os opcionais são posicionais: para informar a altura, é preciso informar também a margem e a largura da área antes dela. Os valores numéricos aceitos vão até 2000.

Exemplos:

```
bin/gerar 40170725                       # tudo padrão -> codigo.pbm (209x58 pixels)
bin/gerar 40170725 10 4 80               # margem 10, área de 4 px, altura 80
bin/gerar 40170725 10 4 80 produto.pbm   # e com nome de arquivo escolhido
```

Se o arquivo de saída já existir, o programa pergunta se pode sobrescrever (`s` para sim, qualquer outra resposta cancela).

### Erros possíveis

- `o identificador contém valores não numéricos`
- `o identificador deve ter exatamente 8 dígitos`
- `o dígito verificador é inválido`
- `arquivo resultante já existe` (quando você responde "n" à pergunta de sobrescrever)

### Como calcular o dígito verificador

Dados os 7 primeiros dígitos, a soma usa peso 3 nos dígitos de posição ímpar (1º, 3º, 5º, 7º) e peso 1 nos de posição par. O verificador é o quanto falta para o próximo múltiplo de 10 (se a soma já for múltiplo de 10, o verificador é 0).

Exemplo com `4017072`: `3*4 + 0 + 3*1 + 7 + 3*0 + 7 + 3*2 = 35`, então o verificador é `5` e o identificador completo é `40170725`.

## Extrair o identificador

```
bin/extrair arquivo.pbm
```

Exemplo:

```
$ bin/extrair codigo.pbm
40170725
```

O identificador vai para a saída padrão. Mensagens quando algo dá errado:

- `arquivo inválido`: o arquivo não existe ou não é um PBM (P1) válido.
- `Código de barras não encontrado`: o PBM é válido, mas não há um EAN-8 nele.
- `o dígito verificador é inválido`: as barras foram lidas, mas o verificador não bate (erro de leitura).

O `extrair` não precisa saber a margem nem a largura da área: ele calcula a largura da área a partir do tamanho do código na imagem.

## Ver a imagem

PBM não abre em visualizadores comuns. Opções:

- ImageMagick: `display codigo.pbm`, ou converter com `convert codigo.pbm codigo.png`
- GIMP ou Inkscape abrem PBM direto
- VS Code: extensão para PBM/PGM/PPM

Há um exemplo já convertido em `exemplos/codigo_40170725.png`.

## Teste rápido

```
make
bin/gerar 40170725 && bin/extrair codigo.pbm     # deve imprimir 40170725
bin/gerar 40170724                               # deve acusar dígito verificador inválido
```

## Estrutura

```
include/ean8.h, src/comum/ean8.c   regras do padrão: tabelas, verificador, codificar/decodificar
include/pbm.h,  src/comum/pbm.c    struct Imagem, leitura e escrita de PBM (P1)
src/gerar.c                        main do gerador
src/extrair.c                      main do extrator
exemplos/                          imagem de exemplo
```

`gerar` e `extrair` são compilados separadamente e compartilham o código de `src/comum/`.

## Limitações

- Só o formato PBM.
- Os dígitos não são desenhados abaixo das barras.
- O `extrair` espera o código na horizontal e sem rotação.
- É necessário uma extensão para transformar o .pbm de binário para uma imagem.
