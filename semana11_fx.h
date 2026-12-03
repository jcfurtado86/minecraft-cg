#ifndef SEMANA11_FX_H
#define SEMANA11_FX_H
/* Minecraft-CG — Semana 11: sistema audiovisual modular.
   Integrar ao laço de jogo e aos eventos, nao ao desenho da interface. */
int  s11_init(void);
void s11_shutdown(void);
void s11_audio_pause(void);
void s11_update(float dt, float x, float y, float z,
                float cx, float cy, float cz,
                float dx, float dy, float dz, int blocoPes,
                int noChao, float noiteMix, float gravidade,
                float fx, float fy, float fz,
                float ax, float ay, float az);
#define S11_CAPACIDADE 768
void s11_draw(int opacos);
int s11_posicao_transparente(int i,float *x,float *y,float *z);
void s11_draw_transparente(int i);
/* Billboard compartilhado com os itens da Semana 8. */
void desenhaBillboard(float meiaLargura, float base, float topo,
                      int texturizado, float s0, float t0, float lado);
void s11_break(int tipo, float x, float y, float z);
void s11_place(int tipo, float x, float y, float z);
void s11_jump(float x, float y, float z);
void s11_collect(float x, float y, float z);
void s11_hit(float x, float y, float z);
void s11_dano_jogador(int fatal);
void s11_splash(float x, float y, float z);
void s11_land(float x, float y, float z, int blocoPes);
int  s11_count(void);
#endif
