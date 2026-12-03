# Origem, continuação e bibliotecas
- Código-base: `minecraft-cg`, repositório https://github.com/jcfurtado86/minecraft-cg, snapshot enviado pelo aluno em 26/11/2026. Arquivo mine.c original: 4.578 linhas, modificado nesta pasta para integrar a Semana 11.
- A branch de HUD mencionada pelo grupo: https://github.com/audreyrdsc/minecraft-cg (feature/hud-menu-logo). A cópia anexada corresponde ao repositório principal com interface e funcionalidades anteriores já presentes. Não foi realizada mesclagem de uma branch diferente.
- Novos arquivos: `semana11_fx.c` e `.h` (módulo de áudio e partículas); `sons/*.wav` (72 efeitos/ambientes, incluindo referências fornecidas).
- Biblioteca externa: miniaudio (`miniaudio.h`), https://github.com/mackron/miniaudio. NÃO incluída no pacote por impossibilidade de acesso à internet no ambiente de integração. Versão fixada: 0.11.21 (obtida automaticamente antes de compilar); licença e créditos conforme projeto original.
- Imagens PPM e demais recursos originais conservados. As alterações do código estão no patch.

O banco combina efeitos procedurais e oito referências sonoras fornecidas pelo autor da entrega, convertidas para WAV. As referências não são apresentadas como autorais; seus direitos permanecem com os titulares. Consultar FONTES_DOS_SONS.md antes de redistribuir. O importador opcional usa somente uma instalação local, por iniciativa do usuário; seu resultado não deve ser redistribuído sem autorização.

## Validação visual adicional
O jogo integrado abriu e foi testado em OpenGL real no modo silencioso. A fila global ordena partículas, vidro, água e fogo pela profundidade dos centros; as capturas reais estão em 05_IMAGENS_E_DIAGRAMAS. `make test-visual` e `make test-logic` reproduzem os testes. A miniaudio oficial permanece uma dependência externa; execução com áudio real e permissões dos oito efeitos fornecidos ainda precisam ser verificadas.

## Complemento: dano e morte do jogador
O contato que reduz a vida dispara `dano_steve.wav` (Steve OOF) quando não fatal, ou `morte_steve.wav` (Mario falling) antes do reaparecimento quando fatal. A invulnerabilidade original impede repetições a cada quadro. O ataque a inimigos continua independente. Os dois WAV são arquivos únicos; não há variantes. A demo HTML apresenta vida e dano por proximidade do inimigo. Teste de reprodução nativa com miniaudio continua pendente.
