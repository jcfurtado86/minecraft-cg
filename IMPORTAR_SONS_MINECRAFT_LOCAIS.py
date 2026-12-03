#!/usr/bin/env python3
"""Opcional: substitui WAVs por recursos de uma instalacao local do Minecraft Java.
Nao baixa nem redistribui assets proprietarios. Use apenas quando permitido.
Necessita FFmpeg. O HTML continua com a biblioteca autoral incorporada.
"""
import argparse, json, os, re, shutil, subprocess, tempfile
from pathlib import Path

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--assets',type=Path,default=None,help='Pasta assets do Minecraft Java')
    ap.add_argument('--index',type=Path,default=None,help='Arquivo JSON em assets/indexes')
    ap.add_argument('--aplicar',action='store_true',help='Confirma substituir WAVs locais; sem esta opcao apenas lista')
    a=ap.parse_args()
    assets=a.assets or (Path(os.environ.get('APPDATA',Path.home()))/'.minecraft'/'assets')
    indexes=sorted((assets/'indexes').glob('*.json'),key=lambda p:p.stat().st_mtime,reverse=True)
    idx=a.index or (indexes[0] if indexes else None)
    if idx is None: ap.error('Nenhum indice encontrado; informe --assets ou --index.')
    objects=json.loads(idx.read_text(encoding='utf-8'))['objects']
    available={k.removeprefix('minecraft/').removeprefix('sounds/'):assets/'objects'/v['hash'][:2]/v['hash'] for k,v in objects.items() if '/sounds/' in k and k.endswith('.ogg')}
    available={k:v for k,v in available.items() if v.is_file()}
    def candidates(patterns):
        for pattern in patterns:
            hits=[v for k,v in sorted(available.items()) if re.fullmatch(pattern,k,re.I)]
            if hits:return hits
        return []
    bank=Path(__file__).resolve().parent/'sons'
    families={'grama':'grass','pedra':'stone','madeira':'wood','areia':'sand','neve':'snow','vidro':'glass'}
    mapping={}
    for pt,en in families.items():
        for action in ['passo','quebrar','colocar']:
            cat='step' if action=='passo' else 'dig'
            variants=candidates([rf'{cat}/{en}\d*\.ogg',rf'block/{en}/(?:{cat}|break|place)\d*\.ogg'])
            prefix=action if pt=='grama' and action!='passo' else action+'_'+pt
            mapping[prefix]=variants
    mapping.update({
      'pular':candidates([r'step/grass\d*\.ogg']),
      'coletar':candidates([r'random/pop\d*\.ogg',r'entity/item/pickup\d*\.ogg']),
      'atingir':candidates([r'entity/player/attack/(?:strong|weak)\d*\.ogg',r'random/successful_hit\d*\.ogg',r'damage/hit\d*\.ogg']),
      'respingo':candidates([r'liquid/splash\d*\.ogg',r'entity/generic/splash\d*\.ogg']),
      'agua':candidates([r'liquid/water\d*\.ogg',r'block/water/(?:ambient|flow)\d*\.ogg']),
      'fogo':candidates([r'fire/fire\d*\.ogg',r'block/fire/ambient\d*\.ogg'])})
    if a.aplicar and not shutil.which('ffmpeg'):ap.error('FFmpeg nao encontrado.')
    print('Indice:',idx.name,'| recursos locais:',len(available))
    print('Dia/noite continuam autorais; arquivos ausentes tambem permanecem autorais.')
    changed=0
    for prefix,paths in mapping.items():
        if not paths: print(prefix,': sem recurso compativel');continue
        print(prefix,':',len(paths),'recursos encontrados')
        if not a.aplicar:continue
        for i in range(1 if prefix in ('agua','fogo') else 3):
            dst=bank/(prefix+('' if i==0 else '_'+str(i+1))+'.wav')
            with tempfile.TemporaryDirectory() as td:
                tmp=Path(td)/'audio.wav'
                subprocess.run(['ffmpeg','-nostdin','-v','error','-y','-i',str(paths[i%len(paths)]),'-ac','1','-ar','44100','-c:a','pcm_s16le',str(tmp)],check=True)
                shutil.copyfile(tmp,dst);changed+=1
    print('Substituidos:',changed,'| A biblioteca autoral do HTML nao foi alterada.')
    if not a.aplicar:print('Para executar a substituicao, repita com --aplicar.')
if __name__=='__main__':main()
