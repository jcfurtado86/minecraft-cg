/* Teste de integração com contexto GL real, sem áudio. Não altera o executável do jogo. */
#define main minecraft_main
#define glutMainLoop s11_teste_loop
#include "../mine.c"
#undef main
#undef glutMainLoop
#include <assert.h>

void s11_teste_loop(void) {
    fechaMenu(); redimensiona(1024,768);
    /* Descarta estados de erro anteriores à cena de teste. */
    while(glGetError()!=0){}
    desenha(); assert(glGetError()==0);
    printf("Cena original, HUD e fila transparente: desenho sem erro GL.\n");
    int x=-1,y=-1,z=-1;
    for(int a=1;a<LADO-1 && x<0;a++)for(int b=1;b<ALTURA_MUNDO-1 && x<0;b++)for(int c=1;c<LADO-1 && x<0;c++){
        if(mundo[a][b][c]==TRONCO && !blocoSolido(a,b+1,c)) {x=a;y=b;z=c;}
    }
    /* Escolhe um tronco real; se não exposto, ainda testa evento sobre a célula. */
    if(x<0)for(int a=1;a<LADO-1 && x<0;a++)for(int b=1;b<ALTURA_MUNDO-1 && x<0;b++)for(int c=1;c<LADO-1 && x<0;c++)if(mundo[a][b][c]==TRONCO){x=a;y=b;z=c;}
    assert(x>=0);
    alvo.acertou=1;alvo.x=x;alvo.y=y;alvo.z=z;
    int antes=s11_count(),itensAntes=numItens;
    quebraBloco();assert(mundo[x][y][z]==VAZIO);assert(s11_count()==antes+19);assert(numItens==itensAntes+1);
    printf("Quebra real: bloco removido, item criado, 19 fragmentos.\n");
    alvo.acertou=1;alvo.ax=x;alvo.ay=y;alvo.az=z;
    itemSelecionado=3;contagem[TRONCO]=1;
    colocaBlocoMirado();assert(mundo[x][y][z]==TRONCO);puts("Colocação real: bloco restaurado.");
    /* Dispara o caminho de coleta real por proximidade, sem atalhos no módulo. */
    numItens=0;criaItem(GRAMA,jogadorX,jogadorY+ALTURA_JOGADOR/2-LADO_ITEM/2,jogadorZ);
    itens[0].idade=ATRASO_COLETA+1;antes=contagem[GRAMA];atualizaItens(.001f);
    assert(numItens==0&&contagem[GRAMA]==antes+1);puts("Coleta real: item removido e inventário atualizado.");
    assert(criaInimigo(jogadorX+2,jogadorY,jogadorZ));
    if(numInimigos>0){int vida=inimigos[0].vida,n=numInimigos;antes=s11_count();atacaInimigo(0);assert(numInimigos<n||inimigos[0].vida<vida);assert(s11_count()==antes+9);puts("Combate real: dano e partículas associados.");numInimigos=0;}
    jogadorNoChao=1;velocidadeY=0;teclas[' ']=1;ultimoTempo=glutGet(GLUT_ELAPSED_TIME)-16;
    atualiza();teclas[' ']=0;assert(velocidadeY>0);puts("Pulo real: velocidade vertical positiva.");
    /* Simula o tempo em passos fixos, mas percorre a física original. */
    int pousou=0;
    for(int i=0;i<200;i++){ultimoTempo=glutGet(GLUT_ELAPSED_TIME)-16;antes=s11_count();s11_original_atualiza();if(jogadorNoChao){pousou=1;assert(s11_count()>=antes+14);break;}}
    assert(pousou);puts("Pouso real: colisão e emissão de 14 partículas de poeira.");
    float ax,ay,az;s11_fonte_agua(jogadorX,jogadorY,jogadorZ,&ax,&ay,&az);assert(isfinite(ax)&&isfinite(ay)&&isfinite(az));puts("Fonte de água: célula real localizada.");
    antes=s11_count();s11_update(0,jogadorX,jogadorY,jogadorZ,jogadorX,jogadorY+1,jogadorZ,0,0,-1,AGUA,0,0,GRAVIDADE,10.5f,(float)alturaDoTerreno(10,10)+1,10.5f,ax,ay,az);assert(s11_count()==antes+24);puts("Entrada na água: 24 respingos emitidos (estado de imersão injetado).");
    for(int i=0;i<15;i++)s11_update(.05f,jogadorX,jogadorY,jogadorZ,jogadorX,jogadorY+1,jogadorZ,0,0,-1,AGUA,0,0,GRAVIDADE,10.5f,(float)alturaDoTerreno(10,10)+1,10.5f,ax,ay,az);
    desenha();assert(glGetError()==0);puts("Cena com partículas e água: renderização GL sem erro.");
    S11Transparente t[4]={{2,0,0,0,0,0},{7,2,0,0,0,0},{1,1,0,0,0,0},{4,3,0,0,0,0}};
    qsort(t,4,sizeof t[0],ordemS11);assert(t[0].tipo==2&&t[1].tipo==3&&t[2].tipo==0&&t[3].tipo==1);puts("Fila global: água, vidro, fogo e partículas ordenados por profundidade.");
    puts("Teste nativo visual concluído (sem miniaudio).");
}
int main(int argc,char **argv){return minecraft_main(argc,argv);}
