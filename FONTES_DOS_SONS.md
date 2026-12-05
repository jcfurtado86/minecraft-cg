# Fontes sonoras — revisão de oito efeitos

Os arquivos abaixo foram fornecidos para a adaptação acadêmica. Direitos e licenças não foram verificados; a indicação da fonte não constitui autorização de redistribuição. Confirmar permissão antes de compartilhar fora do uso autorizado.

| Efeito | Referência |
|---|---|
| Fogo | https://www.youtube.com/watch?v=YDBXQaEYFHw |
| Quebrar madeira | https://www.youtube.com/watch?v=A3Go-gqgDzo |
| Colocar bloco | https://www.youtube.com/watch?v=vKPZN2MbGog |
| Pular (referência Roblox) | https://www.youtube.com/watch?v=-A6xWn7evMI |
| Atingir inimigo | https://www.youtube.com/watch?v=OLJbtULNOaM |
| Coletar item | https://www.youtube.com/watch?v=Nwk5NF9eSPk |
| Morte do jogador | Mario-Fall-Waa-Sound-Effect-HD_008_128k.m4a (arquivo fornecido) |
| Dano recebido pelo jogador | Minecraft-Steve-OOF-Sound-Effect_008_128k.m4a (arquivo fornecido) |

Conversão para PCM mono 16 bits / 44,1 kHz. Efeitos curtos: remoção de silêncio, ajuste de nível e três variantes discretas de velocidade/ganho derivadas do mesmo áudio, exceto a coleta, cujos três arquivos reproduzem a mesma referência sem alteração de velocidade, e os dois sons novos, que têm um arquivo cada. Fogo: corte de silêncio e transição cruzada para loop. Todas as famílias de colocação usam a referência de pedra fornecida. Outros efeitos, incluindo água e respingos, foram preservados integralmente.

O gerador procedural é mantido apenas como ferramenta alternativa: não executá-lo para a revisão atual, pois sobrescreve os WAV.

As permissões das oito referências fornecidas não foram confirmadas. Manter apenas em contexto autorizado; não publicar ou redistribuir sem permissão.

Ajuste posterior do fogo: compressão de dinâmica e aumento do nível médio, preservando a referência e o loop. Naquela revisão, demais WAV e código ficaram inalterados. Reprodução nativa ainda deve ser testada.

## Complemento: dano e morte do jogador
O contato que reduz a vida dispara `dano_steve.wav` (Steve OOF) quando não fatal, ou `morte_steve.wav` (Mario falling) antes do reaparecimento quando fatal. A invulnerabilidade original impede repetições a cada quadro. O ataque a inimigos continua independente. Os dois WAV são arquivos únicos; não há variantes. A demo HTML apresenta vida e dano por proximidade do inimigo. Teste de reprodução nativa com miniaudio continua pendente.
