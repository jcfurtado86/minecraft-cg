from pathlib import Path
import re, subprocess
p=Path(__file__).resolve().parent.parent
import tempfile
_tmp=tempfile.TemporaryDirectory(prefix="s11_test_")
t=Path(_tmp.name); (t/'GL').mkdir(parents=True,exist_ok=True)
s='\n'.join((p/f).read_text() for f in ['mine.c','semana11_fx.c'])
const=sorted(set(re.findall(r'\b(?:GL|GLUT|GLEW)_[A-Z0-9_]+\b',s))-{'GL_SILENCE_DEPRECATION'})
head=['#pragma once','#include <stddef.h>','typedef unsigned int GLenum, GLuint; typedef int GLint; typedef float GLfloat; typedef char GLchar;']
for i,c in enumerate(const,1):
 if c.startswith('GLUT_BITMAP_'): head.append(f'#define {c} ((void*){i})')
 else: head.append(f'#define {c} {0 if c in ("GL_FALSE","GLEW_OK") else 1 if c=="GL_TRUE" else i}')
fun=sorted(set(re.findall(r'\b(?:gl|glu|glut|glew)[A-Z]\w*\s*\(',s)))
for ff in fun:
 f=ff.split('(')[0].strip(); typ='void'
 if f in ('glGetString','glewGetErrorString'):typ='const unsigned char *'
 elif f in ('glCreateShader','glCreateProgram','glutGet','glutBitmapWidth','glewInit','glGetUniformLocation','glutCreateWindow'): typ='int'
 if f=="glColor4f": head.append("void glColor4f(float,float,float,float);");continue
 if f=="glTranslatef": head.append("void glTranslatef(float,float,float);");continue
 head.append(f'{typ} {f}();')
head.append('extern int glewExperimental;')
(t/'GL/gl.h').write_text('\n'.join(head)+'\n')
for x in ['glew.h','freeglut.h','glu.h']:(t/'GL'/x).write_text('#include "gl.h"\n')
cmd=['gcc','-std=c11','-DS11_SEM_AUDIO','-I'+str(t),'-fsyntax-only',str(p/'mine.c'),str(p/'semana11_fx.c')]
subprocess.run(cmd,check=True)
print('Sintaxe C do mine.c e do módulo: OK (declarações GL simuladas, sem miniaudio real).')
# Test logic plus actual draw calls through a mock GL backend, record draw order and render modes.
code=r'''
#include <assert.h>
#include <stdio.h>
#define S11_SEM_AUDIO
#include "semana11_fx.c"
static int draws, depth, blend, mode, opaque;
static float tx,ty,tz,seen[800],alpha;
void glGetFloatv(int id,float*m){(void)id;for(int i=0;i<16;i++)m[i]=0; m[0]=m[5]=m[10]=m[15]=1;}
void glPushAttrib(int x){(void)x;}void glPopAttrib(void){}
void glDisable(int x){if(x==GL_BLEND)blend=0;}
void glEnable(int x){if(x==GL_BLEND)blend=1;}
void glDepthMask(int x){depth=x;}
void glBlendFunc(int a,int b){(void)a;mode=b;}
void glColor4f(float r,float g,float b,float a){(void)r;(void)g;(void)b;alpha=a;}
void glPushMatrix(void){}void glPopMatrix(void){}
void glTranslatef(float x,float y,float z){tx=x;ty=y;tz=z;}
void desenhaBillboard(float w,float b,float t,int tex,float s,float v,float l){(void)w;(void)b;(void)t;(void)tex;(void)s;(void)v;(void)l; seen[draws++]=tz; if(opaque){assert(!blend);assert(depth==GL_TRUE);assert(alpha==1.f);}else assert(depth==GL_FALSE);}
static void update(float dt){s11_update(dt,0,0,0,0,0,0,0,0,-1,1,1,.5f,20.f,10,1,10,NAN,NAN,NAN);}
int main(void){
 s11_init();s11_land(0,1,0,3);assert(s11_count()==14);for(int i=0;i<14;i++)assert(p[i].tipo==S11_POEIRA);puts("Poeira: 14 particulas, cor do solo.");
 memset(p,0,sizeof p);s11_break(4,0,0,0);assert(s11_count()==19);float vy=p[0].vy;update(.05f);assert(fabsf(p[0].vy-(vy-1.f))<.0001f);assert(p[0].alpha==1.f);opaque=1;s11_draw(1);assert(draws==19);puts("Fragmentos: gravidade 20 e passagem opaca.");
 memset(p,0,sizeof p);for(int i=0;i<3;i++){p[i].vivo=1;p[i].tipo=S11_FUMACA;p[i].alpha=.5f;p[i].tamanho=.1f;}p[0].z=-2;p[1].z=-8;p[2].z=-4;opaque=0;draws=0;s11_draw(0);assert(draws==3&&seen[0]==-8&&seen[1]==-4&&seen[2]==-2);puts("Fumaca: ordem longe->perto.");
 memset(p,0,sizeof p);emitir(S11_FAISCA,0,0,0,1,1,.57,.12);float g=p[0].g;update(.1f);assert(p[0].g<g);puts("Faisca: transicao de amarelo a vermelho.");
 memset(p,0,sizeof p);for(int i=0;i<100;i++)s11_break(1,0,0,0);assert(s11_count()==768);for(int i=0;i<60;i++)update(.1f);assert(s11_count()<768);puts("Vetor: limite 768 e reciclagem.");s11_shutdown();return 0;
}
'''
(t/'test.c').write_text(code)
subprocess.run(['gcc','-std=c11','-I'+str(t),'-I'+str(p),str(t/'test.c'),'-lm','-o',str(t/'test')],check=True)
subprocess.run([str(t/'test')],check=True)
