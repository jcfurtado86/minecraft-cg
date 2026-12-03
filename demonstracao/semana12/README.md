# Semana 12: geração procedural

Este documento reúne o que a semana 12 trouxe para o jogo e o roteiro das
demonstrações da aula. O comportamento normal do projeto não muda quando
nenhuma macro é definida: cada defeito mostrado em aula é um modo de
compilação temporário do próprio `mine.c`, para evitar manter uma cópia
divergente do projeto.

Execute os comandos e os executáveis a partir da pasta `minecraft-cg`, onde
está `atlas.ppm` (por exemplo, `.\demonstracao\semana12\mine-espetos.exe`).
Os executáveis desta semana ficam nesta pasta, `demonstracao/semana12`.

## 1. O que mudou no jogo

O terreno deixou de ser a tabela `mapa[16][16]` escrita à mão. Agora o mundo
não tem borda: é calculado a partir de uma **semente**, sempre que uma região
é necessária, e dividido em pedaços de 16 × 16 colunas que surgem e somem
conforme o personagem anda.

- Colinas, vales e picos com neve no topo.
- Lagos onde o terreno fica abaixo do nível do mar, com areia nas margens.
- Árvores no formato do Minecraft e flores espalhadas pela grama.
- A casinha de vidro, a fogueira, os itens soltos e as duas nuvens continuam
  perto do ponto inicial, numa clareira sem árvores.
- A linha de informações mostra também o pedaço em que o personagem está e a
  semente do mundo.

### Conteúdos e onde aparecem no código

| Conteúdo | Funções |
|---|---|
| Função de espalhamento (hash) no lugar do `rand` | `espalha` |
| Ruído de valor 2D com curva de suavização | `ruidoValor`, `suave` |
| Oitavas (lacunaridade e persistência) | `ruidoOitavas` |
| Mapa de altura | `alturaDoTerreno` |
| Colunas com grama, terra, pedra, água e areia | `colunaEm` |
| Árvores e flores pelo espalhamento | `vegetacaoEm`, `arvoreEm` |
| Pedaços, tabela e conversão mundo → pedaço | `Pedaco`, `pedacos`, `pedacoDe`, `localDe`, `pedacoEm` |
| Geração e descarte de pedaços | `geraPedaco`, `atualizaPedacos` |
| Alterações do jogador guardadas à parte | `registraAlteracao` |
| Desenho de cada pedaço em display lists | `gravaListas`, `desenhaAgrupadoDoPedaco` |

No `mine.c`, tudo isso fica na seção MUNDO, nas subseções GERAÇÃO PROCEDURAL
e PEDAÇOS DO MUNDO.

## 2. O terreno

```
semente → espalha → ruidoValor → ruidoOitavas → alturaDoTerreno → colunaEm
```

1. `espalha(x, z, canal)` é uma função de espalhamento (hash): devolve um
   número "com cara de aleatório" em [0, 1) que depende só da posição e da
   semente, em qualquer ordem. O `rand` do C não serve, porque o valor dele
   depende de quantas vezes já foi chamado. O `canal` separa o terreno da
   vegetação.
2. `ruidoValor(x, z)` dá a cada vértice inteiro da grade um valor do
   espalhamento e interpola os 4 vértices em volta (bilinear, como na
   rasterização da semana 2), com a curva de suavização
   `suave(t) = 3t² − 2t³`, que o céu já usava.
3. `ruidoOitavas(x, z)` soma `OITAVAS` camadas, cada uma com o dobro da
   frequência (`LACUNARIDADE`) e metade da amplitude (`PERSISTENCIA`), e
   divide pela soma das amplitudes.
4. `alturaDoTerreno(x, z) = ALTURA_BASE + AMPLITUDE × ruído(x · FREQUENCIA, z · FREQUENCIA)`,
   com o ruído levado para [−1, 1].

| Parâmetro | Valor | Efeito ao aumentar |
|---|---|---|
| `FREQUENCIA` | 0,03 | colinas mais estreitas e próximas |
| `AMPLITUDE` | 16 | mais diferença entre vales e picos |
| `OITAVAS` | 4 | mais detalhe fino, mais cálculo por coluna |
| `PERSISTENCIA` | 0,5 | detalhes mais fortes em relação à forma geral |
| `NIVEL_AGUA` | 7 | mais área coberta por água |

`FREQUENCIA` e `OITAVAS` podem ser trocados na compilação, sem mexer no
código: `-DFREQUENCIA=0.06` (colinas mais juntas) ou `-DFREQUENCIA=0.015`
(mais espaçadas). Sem a macro, valem os valores da tabela. No PowerShell,
ponha o valor com casa decimal entre aspas, senão ele corta no ponto e o
gcc recebe `-DFREQUENCIA=0`:

```powershell
gcc mine.c '-DFREQUENCIA=0.06' -o mine-freq.exe -lglew32 -lfreeglut -lopengl32 -lglu32 -lm
```

### Das alturas aos blocos

`colunaEm(x, z)` empilha blocos de `y = 0` até o topo. Para cada andar, uma
sequência de `if` escolhe o tipo comparando `y` com a altura `h`:

| Condição | Bloco |
|---|---|
| `y > h` e `y <= NIVEL_AGUA` | água (lagos e mar) |
| `h <= NIVEL_AGUA + FAIXA_AREIA` e `y >= h - 2` | areia (margens e fundo) |
| `y == h` e `h >= NIVEL_NEVE` | neve |
| `y == h` | grama |
| `y >= h - 3` | terra |
| o resto | pedra |

`vegetacaoEm(x, z)` usa o espalhamento no canal da vegetação: em cada coluna
de grama há uma chance pequena (`PROB_ARVORE`) de árvore e uma um pouco maior
(`PROB_FLOR`) de flor, que é a `PLANTA` em planos cruzados da semana 8. Perto
do início fica uma clareira (`RAIO_CLAREIRA`), para nada tapar a câmera.

## 3. Os pedaços do mundo

Uma matriz infinita não existe. O mundo é dividido em **pedaços** de 16 × 16
colunas (`Pedaco`), cada um com a sua matriz `blocos[x][y][z]` e 32 andares
de altura. Só os pedaços a até `RAIO_PEDACOS` (2) do pedaço do personagem
ficam na memória: 5 × 5 = 25, na tabela `pedacos`. A cada quadro,
`atualizaPedacos` descarta os que saíram do raio e gera os que entraram
(`geraPedaco`). A neblina esconde a borda do mundo gerado.

A conversão mundo → pedaço divide por 16 **arredondando para baixo**
(`pedacoDe`) e fica com o resto entre 0 e 15 (`localDe`). Em C, `-1 / 16`
dá 0, então as colunas negativas são tratadas à parte:

| coluna | −17 | −16 | −1 | 0 | 15 | 16 |
|---|---|---|---|---|---|---|
| pedaço | −2 | −1 | −1 | 0 | 0 | 1 |
| local | 15 | 0 | 15 | 0 | 15 | 0 |

`dentroDoMundo`, `blocoNoMundo` e `colocaBloco` mantêm o nome de antes e só
passam a fazer essa conversão, então faces ocultas, colisão, mira e edição
continuaram iguais. Ao gerar um pedaço:

1. as 16 × 16 colunas são calculadas com coordenadas de **mundo** (com as
   locais, todos os pedaços sairiam iguais);
2. a vegetação olha também 2 colunas além da borda, e `colocaBloco` grava só
   o que cai dentro do pedaço: a copa de uma árvore do vizinho aparece
   inteira, sem emenda;
3. a casinha de vidro, a fogueira e as nuvens perto do início são
   recolocadas;
4. as **alterações do jogador** (`registraAlteracao`, chamada ao quebrar e ao
   colocar blocos) que caem no pedaço são reaplicadas. O resto não precisa
   ser guardado, porque volta igual pela semente.

Um pedaço que ainda não foi gerado conta como sólido para a colisão, para
ninguém cair por um buraco que ainda não existe.

### Desenho em display lists

O desenho de cada pedaço é gravado em **display lists** (`gravaListas`),
agrupado por tipo de bloco, e só é regravado quando o pedaço ou um vizinho
muda. Desenhar 25 pedaços bloco a bloco, como antes, deixaria o jogo em
poucos quadros por segundo. `-DUSA_LISTAS=0` volta a esse desenho direto,
para comparar o FPS (ver a seção 7).

## 4. Semente e teclas

O primeiro argumento do programa é a **semente** do mundo (sem ele,
`SEMENTE_PADRAO`, 35). A mesma semente gera sempre o mesmo mundo; outra
semente gera outro, sem mudar nada no código. A semente aparece no terminal e
na linha de informações do jogo.

```powershell
.\mine.exe 42
```

```sh
./mine 42
```

Duas teclas existem para as demonstrações:

| Tecla | Ação |
|---|---|
| K | Ir 4 pedaços (64 blocos) à frente, na direção do olhar, de pé sobre o chão. Os pedaços de onde o personagem saiu são descartados |
| H | Voltar ao ponto inicial |

`K` e depois `H` é "afastar e voltar ao mesmo lugar" sem precisar andar.

## 5. Os executáveis de demonstração

| Executável | Macro | O que aparece |
|---|---|---|
| `mine-espetos` | `-DDEMO_PCG_RAND=1` | Altura de cada coluna sorteada com `rand`: espetos, e o terreno muda ao voltar (K, depois H) |
| `mine-oitava1`, `2`, `3` | `-DOITAVAS=1` (2, 3) | Uma oitava: colinas lisas; cada oitava a mais acrescenta detalhe |
| `mine-um-pedaco` | `-DRAIO_PEDACOS=0` | Um pedaço só: a ilha de 16 × 16 cercada de vazio |
| `mine-local` | `-DDEMO_PCG_LOCAL=1` | O ruído recebe a posição dentro do pedaço: o mesmo pedaço repetido, com degraus nas emendas |
| `mine-trunca` | `-DDEMO_PCG_TRUNCA=1` | Divisão que trunca rumo a zero: faixa duplicada perto da origem e mundo deslocado no lado negativo, sem travar |
| `mine-antigo` | (commit `dc4f704`) | O projeto antes da semana 12, para mostrar a evolução |

A versão correta é o `mine.exe` da pasta do projeto, compilado sem nenhuma
dessas macros.

### Windows MinGW

```powershell
gcc mine.c -DDEMO_PCG_RAND=1 -o demonstracao\semana12\mine-espetos.exe -lglew32 -lfreeglut -lopengl32 -lglu32 -lm
gcc mine.c -DOITAVAS=1 -o demonstracao\semana12\mine-oitava1.exe -lglew32 -lfreeglut -lopengl32 -lglu32 -lm
gcc mine.c -DOITAVAS=2 -o demonstracao\semana12\mine-oitava2.exe -lglew32 -lfreeglut -lopengl32 -lglu32 -lm
gcc mine.c -DOITAVAS=3 -o demonstracao\semana12\mine-oitava3.exe -lglew32 -lfreeglut -lopengl32 -lglu32 -lm
gcc mine.c -DRAIO_PEDACOS=0 -o demonstracao\semana12\mine-um-pedaco.exe -lglew32 -lfreeglut -lopengl32 -lglu32 -lm
gcc mine.c -DDEMO_PCG_LOCAL=1 -o demonstracao\semana12\mine-local.exe -lglew32 -lfreeglut -lopengl32 -lglu32 -lm
gcc mine.c -DDEMO_PCG_TRUNCA=1 -o demonstracao\semana12\mine-trunca.exe -lglew32 -lfreeglut -lopengl32 -lglu32 -lm
```

A versão anterior à semana 12 sai do commit `dc4f704` (o `cmd /c` grava o
arquivo sem converter para UTF-16, como faria o `>` do PowerShell):

```powershell
cmd /c "git show dc4f704:mine.c > demonstracao\semana12\mine-antigo.c"
gcc demonstracao\semana12\mine-antigo.c -I. -o demonstracao\semana12\mine-antigo.exe -lglew32 -lfreeglut -lopengl32 -lglu32 -lm
```

### Linux/macOS

As mesmas macros, com as bibliotecas da plataforma:

```sh
gcc mine.c -DDEMO_PCG_RAND=1 -o demonstracao/semana12/mine-espetos -lGLEW -lGL -lGLU -lglut -lm
gcc mine.c -DOITAVAS=1 -o demonstracao/semana12/mine-oitava1 -lGLEW -lGL -lGLU -lglut -lm
gcc mine.c -DOITAVAS=2 -o demonstracao/semana12/mine-oitava2 -lGLEW -lGL -lGLU -lglut -lm
gcc mine.c -DOITAVAS=3 -o demonstracao/semana12/mine-oitava3 -lGLEW -lGL -lGLU -lglut -lm
gcc mine.c -DRAIO_PEDACOS=0 -o demonstracao/semana12/mine-um-pedaco -lGLEW -lGL -lGLU -lglut -lm
gcc mine.c -DDEMO_PCG_LOCAL=1 -o demonstracao/semana12/mine-local -lGLEW -lGL -lGLU -lglut -lm
gcc mine.c -DDEMO_PCG_TRUNCA=1 -o demonstracao/semana12/mine-trunca -lGLEW -lGL -lGLU -lglut -lm
git show dc4f704:mine.c > demonstracao/semana12/mine-antigo.c
gcc demonstracao/semana12/mine-antigo.c -I. -o demonstracao/semana12/mine-antigo -lGLEW -lGL -lGLU -lglut -lm
```

## 6. Roteiro: o que fazer em cada um

Cada execução mostra um defeito antes da regra que o corrige, na ordem do
roteiro da aula. Use sempre a mesma semente (a padrão é 35) para a turma
comparar as telas. Em todos, clique em **JOGAR** e afaste a câmera com `-`
para ver o terreno de longe.

**Passo 1, `rand` no lugar do hash** (`mine-espetos`). O personagem começa
no topo do espeto mais alto por perto. Mostre os espetos: cada coluna foi
sorteada sozinha. Depois `K` e `H`: o lugar de onde ele saiu voltou
diferente, porque o `rand` depende da ordem das chamadas. A semente do
`rand` muda a cada execução, então reabrir o programa também dá outro
terreno.

**Passos 2 e 3, as oitavas** (`mine-oitava1`, `mine-oitava2`,
`mine-oitava3` e, por último, `mine.exe`). Com uma oitava, o terreno é
contínuo mas liso, "um lençol". Cada oitava a mais acrescenta detalhe. O
relevo muda entre os executáveis, então o ponto inicial pode cair num lugar
diferente.

**Colunas** (`mine.exe`). Vá até um lago e quebre a grama da margem: embaixo
estão a terra e a pedra. Os lagos ficam onde o ruído ficou abaixo de
`NIVEL_AGUA`.

**Semente** (`mine.exe 42`, fechar, `mine.exe 42` de novo, depois
`mine.exe 7`). Mesma semente, mesmo mundo; outra semente, outro mundo.

**Transição para o bloco 4** (`mine-um-pedaco`). Uma ilha de 16 × 16
colunas cercada de vazio: um mundo sem fim não cabe numa matriz só. Repare
também no FPS, bem maior que com 25 pedaços.

**Gerar e descartar** (`mine.exe`). Corra (`R` + `W`, pulando com `Espaço`
nos degraus) ou use `K`: o mundo surge à frente, e a neblina esconde a
borda que ainda não foi gerada. O pedaço atual aparece na linha de
informações.

**Defeito 1, coordenadas locais** (`mine-local`). Olhe em volta: o mesmo
pedaço se repete a cada 16 colunas, com degraus nas emendas. Regra: o ruído
usa sempre as coordenadas de mundo.

**Defeito 2, divisão que trunca** (`mine-trunca`). Ande ou use `K` rumo a
x negativo, passando pela origem; acompanhe o "Pedaco" na tela, que fica em
0 entre x = −15 e x = 15. As colunas de −15 a −1 repetem as de 1 a 15, e o
lado negativo inteiro fica deslocado, com folhas soltas e faixas faltando.
O índice local continua entre 0 e 15, então o jogo não fecha. Regra:
arredondar para baixo nas negativas.

**Voltar idêntico e as alterações do jogador** (`mine.exe`). Quebre alguns
blocos e coloque uma torre perto do início. `K` duas vezes (mais de 3
pedaços) e `H`: o terreno voltou igual, porque é recalculado pela semente,
e a torre e o buraco continuam lá, porque só as alterações ficam guardadas
(`registraAlteracao`).

**Evolução do projeto** (`mine-antigo` e `mine.exe`). Antes, uma ilha de
16 × 16 escrita à mão; agora, um mundo sem fim calculado a partir de um
número.

## 7. Desempenho (gancho para a semana seguinte)

O desenho de cada pedaço fica gravado em display lists. Para comparar com o
desenho bloco a bloco, compile com `-DUSA_LISTAS=0` e olhe o FPS:

```powershell
gcc mine.c -DUSA_LISTAS=0 -o demonstracao\semana12\mine-sem-listas.exe -lglew32 -lfreeglut -lopengl32 -lglu32 -lm
```

```sh
gcc mine.c -DUSA_LISTAS=0 -o demonstracao/semana12/mine-sem-listas -lGLEW -lGL -lGLU -lglut -lm
```
