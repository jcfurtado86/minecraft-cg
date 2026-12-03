# Extensão da Semana 11
O `mine.c` desta pasta **já foi integrado** à implementação das semanas anteriores. O áudio usa o cabeçalho oficial `miniaudio.h` (obtido na primeira execução do script). Os efeitos visuais rodam em `semana11_fx.c` e a geometria original permanece na base.

Para executar, rode `bash INSTALAR_E_EXECUTAR_LINUX.sh` (Linux) ou `INSTALAR_E_EXECUTAR_WINDOWS.bat` (MinGW com FreeGLUT/GLEW). O fallback `make run-noaudio` serve apenas para teste visual sem som. As instruções abaixo se aplicam ao pacote de código independente e ao pacote completo.

O arquivo `SEMANA11_ALTERACOES.patch` registra as mudanças feitas ao código principal para facilitar manutenção por outros grupos. Os 72 sons WAV são entregues em `sons/`.

O banco atualizado utiliza três variações por efeito curto original e um arquivo por evento de dano ou morte. A água conserva o loop de 12 segundos; o fogo usa o novo loop de aproximadamente 9,15 segundos, ambos com atenuação por distância e volume ajustado. Respingo é audível na entrada na água. O painel de audição está no pacote completo.

## Revisão técnica de partículas
- Pulo: o som é acionado no ponto de aplicação da velocidade inicial.
- Poeira: emissão na transição ar/chão, usando a velocidade de impacto antes de ser zerada, quando inferior a -2 blocos/s.
- `desenhaBillboard` é extraída de `desenhaItem` da Semana 8 e compartilhada com as partículas. O billboard acompanha o yaw, como na versão-base.
- Fragmentos opacos escrevem profundidade antes dos objetos transparentes. Fumaça, respingos, poeira, água, vidro e fogo compartilham uma fila ordenada do mais distante ao mais próximo pela profundidade dos centros. As faíscas usam mistura aditiva e interpolação amarelo/vermelho. A ordenação por centros é uma aproximação para superfícies que se cruzam.
- Fragmentos e respingos usam `GRAVIDADE` da base (20 blocos/s²).
- Os 70 WAV anteriores permanecem idênticos; dois novos foram adicionados.
- A biblioteca é obtida pelo script `OBTER_MINIAUDIO.sh`, fixada em 0.11.21, com validação básica e gravação atômica. O cabeçalho externo não está incluído; a primeira compilação com áudio exige internet.
- O patch registra as mudanças do `mine.c` a partir da base anexada.

## Validação visual adicional
O jogo integrado abriu e foi testado em OpenGL real no modo silencioso. A fila global ordena partículas, vidro, água e fogo pela profundidade dos centros; as capturas reais estão em 05_IMAGENS_E_DIAGRAMAS. `make test-visual` e `make test-logic` reproduzem os testes. A miniaudio oficial permanece uma dependência externa; execução com áudio real e permissões dos oito efeitos fornecidos ainda precisam ser verificadas.

## Complemento: dano e morte do jogador
O contato que reduz a vida dispara `dano_steve.wav` (Steve OOF) quando não fatal, ou `morte_steve.wav` (Mario falling) antes do reaparecimento quando fatal. A invulnerabilidade original impede repetições a cada quadro. O ataque a inimigos continua independente. Os dois WAV são arquivos únicos; não há variantes. A demo HTML apresenta vida e dano por proximidade do inimigo. Teste de reprodução nativa com miniaudio continua pendente.
