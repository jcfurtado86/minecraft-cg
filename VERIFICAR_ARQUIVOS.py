#!/usr/bin/env python3
# Conferência reprodutível dos arquivos da Semana 11; NÃO prova desempenho gráfico.
from pathlib import Path
import wave,sys
base=Path(__file__).resolve().parent
needed=['mine.c','semana11_fx.c','semana11_fx.h','Makefile','atlas.ppm','sol.ppm','lua.ppm','assets/ui/ui_logo.ppm','SEMANA11_ALTERACOES.patch']
missing=[x for x in needed if not (base/x).is_file()]
print('Arquivos necessários:', 'OK' if not missing else f'FALTANDO {missing}')
wavs=sorted((base/'sons').glob('*.wav'))
print('WAV encontrados:',len(wavs))
expected=set()
for m in ['grama','pedra','madeira','areia','neve','vidro']:
 for a in ['passo','quebrar','colocar']:
  prefix=a if m=='grama' and a!='passo' else a+'_'+m
  expected.update(prefix+v+'.wav' for v in ('','_2','_3'))
for a in ['pular','coletar','atingir','respingo']:expected.update(a+v+'.wav' for v in ('','_2','_3'))
expected.update(a+'.wav' for a in ['agua','fogo','dia','noite','dano_steve','morte_steve'])
errors=sorted(expected.symmetric_difference({x.name for x in wavs}))
for x in wavs:
 try:
  with wave.open(str(x),'rb') as w:
   if (w.getnchannels(),w.getsampwidth(),w.getframerate()) != (1,2,44100):errors.append(x.name)
 except Exception:errors.append(x.name)
print('WAV PCM mono 16-bit 44100 Hz:', 'OK' if len(wavs)==72 and not errors else 'FALHA '+str(errors))
s=(base/'mine.c').read_text(encoding='utf-8')
checks=['#include "semana11_fx.h"','s11_init();','s11_draw(1);','s11_draw_transparente(q->indice);','desenhaBillboard(','s11_land(','s11_jump(','s11_break(','s11_place(','s11_hit(','s11_update(','s11_collect(','s11_dano_jogador(']
bad=[x for x in checks if x not in s]
print('Pontos de integração:', 'OK' if not bad else 'FALTANDO '+str(bad))
print('miniaudio.h:', 'presente' if (base/'miniaudio.h').is_file() else 'precisa ser obtido pelo script de instalação')
sys.exit(1 if missing or len(wavs)!=72 or errors or bad else 0)
