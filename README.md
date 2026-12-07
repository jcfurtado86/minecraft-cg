# minecraft-cg

![Demonstração: menu principal; o início com a casinha de vidro e a fogueira soltando fumaça; um ponto distante do mundo gerado, com montanhas nevadas; um lago com praia, onde o personagem quebra blocos, que soltam fragmentos, monta uma torre de pedra e pula; a noite no início, com zumbis sob a lâmpada e corações se esvaziando; e o menu de pausa](midia/demo-mundo-procedural.webp)

O vídeo não tem som; o áudio da semana 11 só se ouve rodando o jogo.

Um jogo no estilo Minecraft feito em C com OpenGL, como material da disciplina de Computação Gráfica. Quase tudo usa o pipeline fixo; só a água e a fogueira usam shaders GLSL.

O código do jogo está todo em um único arquivo, [`mine.c`](mine.c), comentado para ser lido do começo ao fim. O único outro código é o [`miniaudio.h`](miniaudio.h), biblioteca de áudio de terceiros (domínio público ou MIT-0), de um arquivo só.

## Seções do `mine.c`

| Seção | Conteúdo |
|---|---|
| Constantes e declarações antecipadas | Tipos de bloco, tamanho do mundo e dos pedaços, parâmetros do terreno, medidas do personagem; funções usadas antes de serem definidas |
| TEXTURAS E TRANSPARÊNCIA | Atlas, célula de cada face, faces ocultas, casinha de vidro, passadas de desenho, plantas e itens como imagem |
| ILUMINAÇÃO FIXA E DEMONSTRAÇÃO | Luz, materiais, sombreamento e a demonstração isolada (tecla I) |
| TEXTURAS PROCEDURAIS E SHADERS GLSL | Texturas geradas no código (tecla X) e os shaders da água e do fogo |
| MUNDO, GERAÇÃO PROCEDURAL e PEDAÇOS DO MUNDO | Desenho dos blocos, terreno por ruído a partir de uma semente, pedaços gerados e descartados em volta do personagem |
| COLISÃO | Posição do personagem, colisão com o mundo e física vertical |
| CÂMERA | Projeção, olhar, primeira e terceira pessoa, personagem, céu, sol, lua e luz do dia |
| SELEÇÃO DE BLOCOS e EDIÇÃO DO MUNDO | Raio da mira, contorno, quebrar e colocar blocos |
| ITENS e INIMIGOS | Itens soltos e recolhidos; zumbis, dano e combate |
| DIA E NOITE | Quando é noite, a partir do ângulo do sol |
| ÁUDIO E PARTÍCULAS | Sons dos eventos, passos, sons contínuos posicionais e partículas |
| ENTRADA | Teclado, mouse e atualização de cada quadro |
| MENU e MIRA E TÍTULO | Estados do jogo, menus, barra de itens, corações e informações em tela |
| QUADRO E PROGRAMA PRINCIPAL | Desenho do quadro, FPS e `main` |

## O que tem no jogo

- Um mundo sem borda, gerado a partir de uma semente: colinas, picos nevados, lagos, praias, árvores e flores.
- Perto do início, uma casinha de vidro, uma fogueira animada, duas nuvens e itens soltos para recolher.
- Um personagem no estilo do Minecraft, com gravidade e pulo, que quebra e coloca blocos.
- Ciclo de dia e noite com céu em domo, sol, lua, neblina e iluminação com materiais.
- Zumbis que surgem à noite, perseguem e causam dano.
- Sons de quebrar, colocar, pular, recolher, atacar e levar dano; passos conforme o material; fogo e água que soam da posição deles; ambiente de dia e de noite.
- Partículas: fragmentos de bloco, fumaça e faíscas da fogueira, respingos e poeira.
- Menu principal, pausa com instruções, mira, barra de nove blocos, dez corações de vida e informações em tela.

## Conteúdos por aula

| Semana | Conteúdo | Onde aparece no código |
|---|---|---|
| 1 a 4 | Janela, laço principal, tempo de quadro; primitivas e cor por face; cubo 3D, profundidade, descarte de faces, instâncias; perspectiva e câmera com `gluLookAt` | `main`, `desenha`, `desenhaBloco`, `blocoEm`, `aplicaProjecao`, `posicionaCamera` |
| 5 | Teclado por estado, mouse com yaw e pitch, colisão por caixa alinhada aos eixos, primeira e terceira pessoa | `teclado`, `atualiza`, `posicaoLivre`, `moveJogador`, `movimentoMouse`, `desenhaJogador` |
| Texturas e transparência | Atlas em PPM, `GL_NEAREST`, alfa por cor-chave, recorte nas folhas, mistura no vidro e na água com os semitransparentes ordenados, faces ocultas | `carregaAtlas`, `celulaDaFace`, `facesVisiveis`, `desenhaOpacos`, `desenhaTransparentes` |
| Iluminação e shaders | Ambiente, difusa e especular; materiais; Gouraud e plano; luz pontual e direcional; água e fogo em GLSL | `inicializaIluminacao`, `aplicaMaterial`, `desenhaDemonstracao`, `inicializaShaders`, `desenhaAgua`, `desenhaFogo` |
| 8 | Dia e noite, domo celeste, sol e lua, neblina, billboards, plantas em planos cruzados | `atualizaCeuELuz`, `desenhaDomo`, `desenhaItem`, `desenhaPlanta` |
| 9 | Seleção por percurso em grade, quebrar e colocar, itens que caem, gravidade e pulo, inimigos | `percursoEmGrade`, `quebraBloco`, `colocaBlocoMirado`, `atualizaItens`, `atualizaInimigos` |
| 10 | Interface 2D: menus como estados do jogo, botões com o mouse, mira, barra com miniaturas 3D, corações | `iniciaInterface`, `desenhaInterface`, `desenhaBarraItens`, `desenhaCoracoes` |
| 11 | Áudio digital (miniaudio): sons de eventos com três variantes, passos por material, sons posicionais com atenuação pela distância, ouvinte na câmera; partículas em vetor fixo, desenhadas como billboards, na mesma fila ordenada do vidro e da fogueira | `s11_init`, `s11_update`, `tocarMaterial`, `fonteDeAgua`, `emitir`, `desenhaBillboard`, `desenhaTransparentes` |
| 12 | Geração procedural: semente, função de espalhamento no lugar do `rand`, ruído de valor com oitavas, mapa de altura, vegetação, pedaços de 16 × 16 colunas gerados e descartados, alterações do jogador guardadas à parte, display lists por pedaço | `espalha`, `ruidoValor`, `ruidoOitavas`, `alturaDoTerreno`, `geraPedaco`, `atualizaPedacos`, `registraAlteracao`, `gravaListas` |

## Dependências

- Compilador C (`gcc`)
- OpenGL, GLU, freeglut e GLEW

É preciso usar a **freeglut**: a roda do mouse usa `glutMouseWheelFunc`, extensão dela (testado com a 3.4). Os shaders da água e do fogo precisam de OpenGL 2.0 ou mais; sem eles, o jogo avisa no terminal e desenha a água sem ondas. O áudio não precisa de nada instalado: a miniaudio já está no `miniaudio.h`.

**Ubuntu / Debian**
```bash
sudo apt install build-essential freeglut3-dev libglew-dev
```

**Arch / Manjaro**
```bash
sudo pacman -S gcc freeglut glew glu
```

**Windows**: MinGW com freeglut e GLEW.

**macOS**: usa a GLUT e o OpenGL do sistema. Essa GLUT não tem a roda do mouse, então a barra de itens é escolhida só pelas teclas 1 a 9.

## Como compilar e rodar

**Linux**
```bash
gcc mine.c -o mine -lGLEW -lGL -lGLU -lglut -lm -lpthread -ldl
./mine
```

**Windows (MinGW)**; o `windres` embute o ícone de `assets/minecraft.ico`:
```bash
windres mine.rc -O coff -o mine.res.o
gcc mine.c mine.res.o -o mine.exe -lglew32 -lfreeglut -lopengl32 -lglu32 -lwinmm -lole32 -luuid -lm
mine.exe
```

**macOS**
```bash
clang mine.c -o mine -framework OpenGL -framework GLUT -framework ApplicationServices -lpthread -lm
./mine
```

Rode o jogo **de dentro da pasta do projeto**: ele lê da pasta atual o `atlas.ppm`, o `sol.ppm`, o `lua.ppm`, as imagens do menu em `assets/ui/` e os sons em `sons/`.

- **Semente**: o primeiro argumento escolhe o mundo (`./mine 42`); sem ele, a semente é 35.
- **Sem áudio**: `-DS11_SEM_AUDIO` compila sem a miniaudio; as partículas continuam.
- **Terreno**: `-DFREQUENCIA=0.06`, `-DOITAVAS=1`, `-DRAIO_PEDACOS=3` mudam o relevo e quantos pedaços ficam em volta; `-DUSA_LISTAS=0` desliga as display lists, para comparar o FPS.

## Controles

| Entrada | Ação |
|---|---|
| W / A / S / D | Andar (R, segurando, corre) |
| Espaço | Pular |
| Mouse ou ← / → | Olhar |
| Botão esquerdo | Quebrar o bloco sob a mira, ou atacar um zumbi |
| Botão direito | Colocar o bloco escolhido na barra |
| 1 a 9 ou roda | Escolher o espaço da barra |
| + / - | Aproximar / afastar |
| Tab | Liberar / capturar o cursor |
| F5 ou V | Primeira / terceira pessoa |
| P | Perspectiva / ortográfica |
| N / T | Pular para a noite ou o dia / ciclo rápido |
| O | Sol / lâmpada pontual |
| X | Atlas / texturas procedurais |
| I | Demonstração de iluminação (nela, 1 a 3 escolhem as componentes da luz, F / G o sombreamento e E a emissão) |
| K / H | Ir 4 pedaços à frente / voltar ao início |
| ESC | Pausa, ou voltar das instruções |
| Q (em um menu) | Sair |

## Como o mundo é montado

O mundo é dividido em **pedaços** de 16 × 16 colunas e 32 blocos de altura. Só os pedaços em volta do personagem existem na memória: ao andar, os que saem do raio são descartados e os que entram são gerados.

A altura de cada coluna vem de uma função determinística da posição e da semente: um **ruído de valor** com várias oitavas, que dá colinas e vales suaves. Abaixo do nível do mar entra água, e nas margens, areia; nos picos, neve. Árvores e flores são sorteadas pela mesma função de espalhamento, por isso um pedaço descartado volta idêntico. O que o jogador quebra ou coloca fica guardado à parte e é reaplicado quando o pedaço é gerado de novo.

Todo acesso ao mundo passa por `blocoNoMundo` e `colocaBloco`, que convertem a posição para o pedaço certo. Cada pedaço é desenhado por display lists, regravadas só quando ele muda.

Os blocos usam o atlas `atlas.ppm`: 64 × 64 pixels em células de 16 × 16. O magenta vira transparente (folhas), e o vidro e a água ficam semitransparentes. O leitor de PPM não aceita comentários no cabeçalho; para editar uma textura, salve como PNG e converta com `magick atlas.png atlas.ppm`.

## Demonstrações de erros (semanas 10 e 12)

Cada defeito mostrado em aula é uma macro de compilação; sem nenhuma, o jogo é o correto. Compile com a macro, por exemplo `gcc mine.c -DDEMO_PCG_RAND=1 -o mine-espetos ...`, e rode da pasta do projeto.

| Macro | O que mostra |
|---|---|
| `DEMO_UI_MATRIX_ONLY` | Só a projeção guardada: a mira acompanha a câmera |
| `DEMO_UI_FIXED_BAR` | Barra em posição fixa: sai do centro ao redimensionar |
| `DEMO_UI_RAW_MOUSE_Y` | Mouse sem inverter a altura: clique e destaque espelhados |
| `DEMO_UI_PAUSE_CLOCK` | Pausa sem reiniciar o relógio: o personagem avança de uma vez ao voltar |
| `DEMO_PCG_RAND` | Alturas com `rand()`: espetos, e o terreno muda ao voltar |
| `DEMO_PCG_LOCAL` | Ruído com a posição dentro do pedaço: o mesmo pedaço repetido |
| `DEMO_PCG_TRUNCA` | Divisão que trunca rumo a zero: faixa duplicada perto da origem |

## Sons

Os 72 sons em `sons/` (WAV mono, 44,1 kHz) vieram do PR da semana 11. A maior parte foi sintetizada pelo grupo. Oito foram adaptados de terceiros e continuam com os direitos dos seus titulares: fogo, quebrar madeira, colocar bloco, pular, atingir e coletar, a partir de vídeos do YouTube; o dano ("Steve OOF", do Minecraft) e a morte ("Mario falling"), a partir de arquivos fornecidos pelo grupo.
