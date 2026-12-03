/* Semana 11 — audio digital e particulas. Arquivo independente do mine.c.
   Biblioteca miniaudio: https://github.com/mackron/miniaudio (MIT / public domain).
   Efeitos WAV mono 44,1 kHz / 16-bit; banco procedural e referencias fornecidas; ver FONTES_DOS_SONS.md. */
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <stdint.h>
#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#include <OpenGL/gl.h>
#else
#include <GL/gl.h>
#endif
#if defined(S11_SEM_AUDIO)
#include "semana11_audio_silencioso.h"
#else
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
#endif
#include "semana11_fx.h"

#define S11_N S11_CAPACIDADE
#define S11_PI 3.14159265358979323846f
#define S11_FRAGMENTO 0
#define S11_FUMACA 1
#define S11_FAISCA 2
#define S11_RESPINGO 3
#define S11_POEIRA 4

typedef struct {
 float x,y,z,vx,vy,vz,vida,total,tamanho,r,g,b,alpha;
 int tipo, vivo;
} S11Particula;
static S11Particula p[S11_N];
static ma_engine motor;
static ma_sound fogo, agua, dia, noite;
static int audioOK=0, loopsOK=0;
static float antigoX=0, antigoZ=0, passos=0;
static int primeira=1, ultimaAgua=0;
static float accFogo=0;
static float dirX=0,dirY=0,dirZ=-1;
static uint32_t s11_rng=0xA11CE11u;
static uint32_t audio_rng=0x71A0D11u;
static int ultimaVariante=-1;
static float s11rand(void) { s11_rng ^= s11_rng << 13; s11_rng ^= s11_rng >> 17; s11_rng ^= s11_rng << 5; return (float)(s11_rng & 0xFFFFFFu)/16777216.0f; }
static float entre(float a,float b){return a+(b-a)*s11rand();}
static void tocar(const char *arq) {
 if(audioOK) {
  ma_result r=ma_engine_play_sound(&motor,arq,NULL);
  if(r!=MA_SUCCESS) fprintf(stderr,"[Semana11] WAV indisponivel: %s\n",arq);
 }
}
/* Variacoes de foley; RNG independente, sem afetar a simulacao de particulas. */
static void tocarVar(const char *prefixo) {
 char caminho[96]; int v;
 audio_rng=1664525u*audio_rng+1013904223u;
 v=(int)((audio_rng>>16)%3u);
 if(v==ultimaVariante) v=(v+1)%3;
 ultimaVariante=v;
 if(v==0) snprintf(caminho,sizeof caminho,"sons/%s.wav",prefixo);
 else snprintf(caminho,sizeof caminho,"sons/%s_%d.wav",prefixo,v+1);
 tocar(caminho);
}
static const char *materialSom(int tipo) {
 switch(tipo){case 3:return "pedra";case 4:return "madeira";
 case 6:return "areia";case 9:return "neve";case 17:return "vidro";
 default:return "grama";} /* terra, folhas e plantas: familia de solo/vegetacao */
}
static void tocarMaterial(const char *acao,int tipo) {
 char prefixo[48]; const char *m=materialSom(tipo);
 if(strcmp(acao,"passo")!=0 && strcmp(m,"grama")==0) snprintf(prefixo,sizeof prefixo,"%s",acao);
 else snprintf(prefixo,sizeof prefixo,"%s_%s",acao,m);
 tocarVar(prefixo);
}
void s11_audio_pause(void) {
 if(!audioOK)return;
 if(loopsOK&1)ma_sound_set_volume(&fogo,0);
 if(loopsOK&2)ma_sound_set_volume(&agua,0);
 if(loopsOK&4)ma_sound_set_volume(&dia,0);
 if(loopsOK&8)ma_sound_set_volume(&noite,0);
 primeira=1; passos=0;
}
static int iniciaLoop(ma_sound *som,const char*arq,int posicional) {
 if (ma_sound_init_from_file(&motor,arq,0,NULL,NULL,som)!=MA_SUCCESS) return 0;
 ma_sound_set_looping(som,MA_TRUE);
 ma_sound_set_volume(som,0.0f);
 ma_sound_set_spatialization_enabled(som,posicional?MA_TRUE:MA_FALSE);
 if(posicional){
  ma_sound_set_min_distance(som,2.5f);
  ma_sound_set_max_distance(som,25.0f);
  ma_sound_set_rolloff(som,0.85f);
 }
 ma_sound_start(som);
 return 1;
}
int s11_init(void) {
#ifdef S11_SEM_AUDIO
 fprintf(stderr,"[Semana11] Modo de teste SEM AUDIO: particulas visuais ativas.\n");
#endif
 s11_rng=0xA11CE11u; audio_rng=0x71A0D11u; ultimaVariante=-1;
 audioOK=0; loopsOK=0;
 primeira=1; passos=0; ultimaAgua=0; accFogo=0;
 memset(p,0,sizeof(p));
 if(ma_engine_init(NULL,&motor)!=MA_SUCCESS){
  fprintf(stderr,"[Semana11] Sem dispositivo de audio; particulas continuam ativas.\n");
  return 0;
 }
 audioOK=1;
 if(iniciaLoop(&fogo,"sons/fogo.wav",1)) loopsOK |= 1;
 if(iniciaLoop(&agua,"sons/agua.wav",1)) loopsOK |= 2;
 if(iniciaLoop(&dia,"sons/dia.wav",0)) loopsOK |= 4;
 if(iniciaLoop(&noite,"sons/noite.wav",0)) loopsOK |= 8;
 return 1;
}
void s11_shutdown(void) {
 if(!audioOK) return;
 if(loopsOK&1) ma_sound_uninit(&fogo);
 if(loopsOK&2) ma_sound_uninit(&agua);
 if(loopsOK&4) ma_sound_uninit(&dia);
 if(loopsOK&8) ma_sound_uninit(&noite);
 ma_engine_uninit(&motor); audioOK=0; loopsOK=0;
}
static S11Particula* nova(void) {
 int i; for(i=0;i<S11_N;i++) if(!p[i].vivo){p[i].vivo=1;return &p[i];}return NULL;
}
static void emitir(int tipo,float x,float y,float z,int n,float r,float g,float b) {
 int i;
 for(i=0;i<n;i++){
  S11Particula*q=nova(); if(!q) break;
  q->tipo=tipo;
  q->x=x+entre(-0.24f,0.24f);q->y=y+entre(-0.1f,0.2f);q->z=z+entre(-0.24f,0.24f);
  q->r=r;q->g=g;q->b=b;q->alpha=1.0f;
  q->total=q->vida=entre(.45f,1.25f);q->tamanho=entre(.045f,.16f);
  q->vx=entre(-1.5f,1.5f);q->vy=entre(1.0f,3.0f);q->vz=entre(-1.5f,1.5f);
  if(tipo==S11_FUMACA){q->total=q->vida=entre(1.3f,2.8f);q->tamanho=entre(.15f,.28f);q->vx*=.12f;q->vz*=.12f;q->vy=entre(.25f,.65f);q->alpha=.54f;}
  if(tipo==S11_FAISCA){q->total=q->vida=entre(.2f,.62f);q->tamanho=.04f;q->vx*=.28f;q->vz*=.28f;q->vy=entre(.9f,2.0f);q->g=.88f;q->b=.04f;}
  if(tipo==S11_RESPINGO){q->total=q->vida=entre(.35f,.85f);q->tamanho=.045f;q->vy=entre(1.7f,3.5f);q->alpha=.8f;}
  if(tipo==S11_POEIRA){q->total=q->vida=entre(.3f,.7f);q->tamanho=.075f;q->vy=entre(.15f,.5f);q->alpha=.8f;q->vx*=.75f;q->vz*=.75f;}
 }
}
static void corBloco(int t,float*r,float*g,float*b){
 switch(t){case 1:*r=.38f;*g=.68f;*b=.27f;break;
 case 3:*r=.56f;*g=.57f;*b=.60f;break;
 case 4:*r=.53f;*g=.35f;*b=.21f;break;
 case 6:*r=.85f;*g=.75f;*b=.46f;break;
 case 5:*r=.20f;*g=.53f;*b=.18f;break;
 case 9:*r=.88f;*g=.94f;*b=.98f;break;
 case 17:*r=.62f;*g=.84f;*b=.91f;break;
 default:*r=.53f;*g=.37f;*b=.25f;}
}
void s11_break(int tipo,float x,float y,float z){
 float r,g,b; corBloco(tipo,&r,&g,&b);
 tocarMaterial("quebrar",tipo);emitir(S11_FRAGMENTO,x+.5f,y+.5f,z+.5f,19,r,g,b);
}
void s11_place(int tipo,float x,float y,float z){
 (void)x;(void)y;(void)z;tocarMaterial("colocar",tipo);
}
void s11_jump(float x,float y,float z){(void)x;(void)y;(void)z;tocarVar("pular");}
void s11_collect(float x,float y,float z){(void)x;(void)y;(void)z;tocarVar("coletar");}
void s11_hit(float x,float y,float z){tocarVar("atingir");emitir(S11_FRAGMENTO,x,y,z,9,.53f,.82f,.48f);}
/* Dano recebido pelo jogador: no golpe fatal, somente o som de morte. */
void s11_dano_jogador(int fatal){tocar(fatal ? "sons/morte_steve.wav" : "sons/dano_steve.wav");}
void s11_splash(float x,float y,float z){tocarVar("respingo");emitir(S11_RESPINGO,x,y,z,24,.35f,.75f,1.f);}
void s11_land(float x,float y,float z,int t){float r,g,b;if(t!=7)tocarMaterial("passo",t);corBloco(t,&r,&g,&b);emitir(S11_POEIRA,x,y+.08f,z,14,r,g,b);}
void s11_update(float dt,float x,float y,float z,float cx,float cy,float cz,
                float dx,float dy,float dz,
                int blocoPes,int noChao,float noiteMix,float gravidade,
                float fx,float fy,float fz,float ax,float ay,float az){
 int i;float plano;
 if(dt<0)dt=0;
 if(dt>.1f)dt=.1f;
 dirX=dx;dirY=dy;dirZ=dz;
 if(audioOK){
  ma_engine_listener_set_position(&motor,0,cx,cy,cz);
  ma_engine_listener_set_direction(&motor,0,dx,dy,dz);
  if(loopsOK&1){ma_sound_set_position(&fogo,fx,fy,fz);ma_sound_set_volume(&fogo,.40f);}
  if(loopsOK&2){
   /* A matriz informa NAN quando nao existe fonte de agua. */
   if(isfinite(ax)&&isfinite(ay)&&isfinite(az)){
    ma_sound_set_position(&agua,ax,ay,az);ma_sound_set_volume(&agua,.64f);
   }else ma_sound_set_volume(&agua,0.0f);
  }
  if(loopsOK&4)ma_sound_set_volume(&dia,.20f*(1.0f-noiteMix));
  if(loopsOK&8)ma_sound_set_volume(&noite,.20f*noiteMix);
 }
 plano=sqrtf((x-antigoX)*(x-antigoX)+(z-antigoZ)*(z-antigoZ));
 if(primeira){plano=0;primeira=0;}
 if(noChao&&blocoPes!=0&&plano>.002f&&plano<1.7f){
  passos+=plano;
  while(passos>=.8f){
   if(blocoPes==7)tocarVar("respingo"); else tocarMaterial("passo",blocoPes);
   passos-=.8f;
  }
 }
 if(!noChao)passos=0;
 antigoX=x;antigoZ=z;
 if(blocoPes==7 && !ultimaAgua){s11_splash(x,y+.08f,z);ultimaAgua=1;}
 if(blocoPes!=7)ultimaAgua=0;
 accFogo+=dt;
 while(accFogo>.12f){accFogo-=.12f;
  emitir(S11_FUMACA,fx,fy+.45f,fz,1,.44f,.45f,.47f);
  if(s11rand()>.48f)emitir(S11_FAISCA,fx,fy+.4f,fz,1,1.f,.57f,.12f);
 }
 for(i=0;i<S11_N;i++)if(p[i].vivo){
  S11Particula*q=&p[i];q->vida-=dt;
  if(q->vida<=0){q->vivo=0;continue;}
  if(q->tipo==S11_FRAGMENTO||q->tipo==S11_RESPINGO)q->vy-=gravidade*dt;
  if(q->tipo==S11_POEIRA)q->vy-=.9f*dt;
  q->x+=q->vx*dt;q->y+=q->vy*dt;q->z+=q->vz*dt;
  if(q->tipo==S11_FUMACA)q->tamanho+=.13f*dt;
  float restante=q->vida/q->total;
  if(q->tipo==S11_FRAGMENTO) q->alpha=1.0f;
  else if(q->tipo==S11_FUMACA) q->alpha=.54f*restante;
  else if(q->tipo==S11_FAISCA){q->r=1.f; q->g=.12f+.76f*restante; q->b=.04f; q->alpha=restante;}
  else q->alpha=.8f*restante;
 }
}
int s11_count(void){int i,n=0;for(i=0;i<S11_N;i++)n+=p[i].vivo;return n;}
/* Maior distancia ao longo do eixo de visao primeiro. */
typedef struct { int indice; float profundidade; } S11Ordem;
static int comparaProfundidade(const void *a,const void *b){
 const S11Ordem *x=a,*y=b;
 return (x->profundidade < y->profundidade) - (x->profundidade > y->profundidade);
}
static void desenhaParticula(S11Particula *q){
 float c=q->tamanho;
 glColor4f(q->r,q->g,q->b,q->alpha);
 glPushMatrix();glTranslatef(q->x,q->y,q->z);
 desenhaBillboard(c,-c,c,0,0,0,0);
 glPopMatrix();
}
void s11_draw(int opacos){
 float m[16]; int i,n=0;
 S11Ordem ordem[S11_N];
 glGetFloatv(GL_MODELVIEW_MATRIX,m);
 glPushAttrib(GL_ENABLE_BIT|GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT|GL_CURRENT_BIT|GL_TEXTURE_BIT);
 glDisable(GL_LIGHTING);glDisable(GL_TEXTURE_2D);glDisable(GL_CULL_FACE);
 glDisable(GL_ALPHA_TEST);glEnable(GL_DEPTH_TEST);
 if(opacos){
  glDisable(GL_BLEND);glDepthMask(GL_TRUE);
  for(i=0;i<S11_N;i++)if(p[i].vivo && p[i].tipo==S11_FRAGMENTO)desenhaParticula(&p[i]);
 }else{
  glEnable(GL_BLEND);glDepthMask(GL_FALSE);
  for(i=0;i<S11_N;i++)if(p[i].vivo && p[i].tipo!=S11_FRAGMENTO && p[i].tipo!=S11_FAISCA){
   ordem[n].indice=i;
   ordem[n++].profundidade=-(m[2]*p[i].x+m[6]*p[i].y+m[10]*p[i].z+m[14]);
  }
  qsort(ordem,n,sizeof ordem[0],comparaProfundidade);
  glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
  for(i=0;i<n;i++)desenhaParticula(&p[ordem[i].indice]);
  glBlendFunc(GL_SRC_ALPHA,GL_ONE);
  for(i=0;i<S11_N;i++)if(p[i].vivo && p[i].tipo==S11_FAISCA)desenhaParticula(&p[i]);
 }
 glPopAttrib();
}

/* A fila da cena solicita posições e desenha cada partícula no ponto correto
   em relação ao vidro e à água; o estado gráfico é restaurado a cada entrada. */
int s11_posicao_transparente(int i,float *x,float *y,float *z){
 if(i<0||i>=S11_N||!p[i].vivo||p[i].tipo==S11_FRAGMENTO)return 0;
 *x=p[i].x;*y=p[i].y;*z=p[i].z;return 1;
}
void s11_draw_transparente(int i){
 float x,y,z;
 if(!s11_posicao_transparente(i,&x,&y,&z))return;
 glPushAttrib(GL_ENABLE_BIT|GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT|GL_CURRENT_BIT|GL_TEXTURE_BIT);
 glDisable(GL_LIGHTING);glDisable(GL_TEXTURE_2D);glDisable(GL_CULL_FACE);glDisable(GL_ALPHA_TEST);
 glEnable(GL_DEPTH_TEST);glEnable(GL_BLEND);glDepthMask(GL_FALSE);
 glBlendFunc(GL_SRC_ALPHA,p[i].tipo==S11_FAISCA?GL_ONE:GL_ONE_MINUS_SRC_ALPHA);
 desenhaParticula(&p[i]);glPopAttrib();
}
