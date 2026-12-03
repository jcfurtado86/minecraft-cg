#!/usr/bin/env python3
"""Exercita o corpo real do evento C com inimigos e áudio simulados."""
from pathlib import Path
import tempfile, subprocess, re
p=Path(__file__).resolve().parent.parent
s=(p/'mine.c').read_text(); fx=(p/'semana11_fx.c').read_text()
def function(s,name):
 m=re.search(r'void '+name+r'\([^)]*\)\s*\{',s); assert m
 i=m.end(); depth=1
 while depth:
  depth+=(s[i]=='{')-(s[i]=='}');i+=1
 return s[m.start():i]
code=r'''#include <assert.h>
#include <math.h>
#include <string.h>
#include <stdio.h>
#define DANO_CONTATO 2
#define INVULNERAVEL_TEMPO 1.f
#define LARGURA_INIMIGO .6f
#define LARGURA_JOGADOR .6f
#define ALTURA_INIMIGO 1.8f
#define ALTURA_JOGADOR 1.8f
typedef struct{float x,y,z;}Inimigo;
Inimigo inimigos[2]; int numInimigos=1,vidaJogador=20,tituloSujo=0;
float invulnerabilidade=0,jogadorX=0,jogadorY=0,jogadorZ=0;
int calls=0,respawns=0;const char*last;
void tocar(const char*f){calls++;last=f;}
void surgeEDesaparece(float dt){(void)dt;}
void atualizaInimigo(Inimigo*e,float dt){(void)e;(void)dt;}
void reapareceJogador(void){assert(strcmp(last,"sons/morte_steve.wav")==0);respawns++;vidaJogador=20;numInimigos=0;invulnerabilidade=2;}
'''+function(fx,'s11_dano_jogador')+'\n'+function(s,'atualizaInimigos')+r'''
int main(void){
 inimigos[0].x=5;atualizaInimigos(.01);assert(calls==0&&vidaJogador==20);
 inimigos[0].x=0;atualizaInimigos(.01);assert(calls==1&&vidaJogador==18&&!strcmp(last,"sons/dano_steve.wav"));
 atualizaInimigos(.1);assert(calls==1&&vidaJogador==18);
 vidaJogador=2;invulnerabilidade=0;numInimigos=2;atualizaInimigos(.01);assert(calls==2&&respawns==1&&vidaJogador==20&&!strcmp(last,"sons/morte_steve.wav"));
 atualizaInimigos(.01);assert(calls==2);puts("Dano não fatal: OOF; invulnerabilidade: sem repetição; dano fatal: Mario falling uma vez antes do respawn. Áudio simulado.");}
'''
with tempfile.TemporaryDirectory() as t:
 f=Path(t)/'test.c';f.write_text(code);b=Path(t)/'test';subprocess.run(['gcc','-std=c11',str(f),'-lm','-o',str(b)],check=True);subprocess.run([str(b)],check=True)
