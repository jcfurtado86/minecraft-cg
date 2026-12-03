from pathlib import Path
import numpy as np
from scipy import signal
import wave, sys
S=44100
R=np.random.default_rng(111129)
out=Path(sys.argv[1]); out.mkdir(exist_ok=True)
def time(d): return np.arange(round(S*d))/S
def noise(d,lo,hi):
 n=len(time(d)); a=R.normal(size=n); a=signal.sosfilt(signal.butter(2,[lo,hi],btype='bandpass',fs=S,output='sos'),a); return a/(np.std(a)+1e-8)
def env(t,attack,decay): return (1-np.exp(-t/attack))*np.exp(-t/decay)
def tail(a,ms=9):
 n=min(int(S*ms/1000),len(a)//2); f=np.sin(np.linspace(0,np.pi/2,n))**2; a[:n]*=f;a[-n:]*=f[::-1]; return a
def add(a,b,t):
 i=int(t*S); i=max(0,i); k=min(len(b),len(a)-i)
 if k>0:a[i:i+k]+=b[:k]
def impact(material,action):
 d={'passo':.24,'quebrar':.40,'colocar':.23}[action]; d*=R.uniform(.86,1.1); t=time(d); a=np.zeros_like(t); isbreak=action=='quebrar'; step=action=='passo'
 profiles={'grama':(250,6100,115,.039),'pedra':(420,5000,190,.033),'madeira':(180,2700,145,.055),'areia':(700,7000,95,.045),'neve':(330,5200,100,.065),'vidro':(1100,10500,390,.035)}
 lo,hi,f,decay=profiles[material]; n=4 if isbreak else 2 if step else 1
 for j in range(n):
  delay=j*R.uniform(.016,.041) if isbreak else j*.032
  u=time(min(d,.23)); scale=R.uniform(.7,1.1)*(1-j*.13); f0=f*R.uniform(.85,1.15)
  thump=(np.sin(2*np.pi*(f0*u-45*u*u))+.29*np.sin(2*np.pi*f0*2.17*u))*env(u,.0015,.024 if step else .034)
  grit=noise(len(u)/S,lo,hi)*env(u,.0018,decay)
  if material=='grama': grit=.72*grit+.35*noise(len(u)/S,1400,7800)*env(u,.004,.042)
  if material=='madeira': thump+=.22*np.sin(2*np.pi*310*R.uniform(.85,1.1)*u)*env(u,.001,.025)
  if material=='pedra': grit+=.42*noise(len(u)/S,1700,8200)*env(u,.0008,.009)
  if material=='vidro': thump=.35*thump+sum(.14*np.sin(2*np.pi*fq*R.uniform(.97,1.03)*u)*env(u,.001,.055 if isbreak else .027) for fq in (1250,2230,3730,5150))
  if material=='areia' or material=='neve': thump*=.38; grit*=.85
  add(a,scale*(.31*thump+.32*grit),delay)
 return tail(a)
def pop(d,kind):
 t=time(d)
 if kind=='coletar':
  f=R.uniform(780,880); phase=2*np.pi*(f*t+240*t*t); a=(np.sin(phase)+.27*np.sin(2*phase)+.08*np.sin(3*phase))*env(t,.002,.057)
 elif kind=='atingir': a=.6*noise(d,120,2200)*env(t,.001,.045)+.7*np.sin(2*np.pi*(110*t-65*t*t))*env(t,.001,.04)+.17*noise(d,2100,6500)*env(t,.001,.012)
 elif kind=='pular': a=.65*noise(d,180,2300)*env(t,.007,.045)+.25*np.sin(2*np.pi*(105*t-20*t*t))*env(t,.003,.025)
 else:
  a=.46*noise(d,400,4800)*env(t,.004,.12)+.32*noise(d,110,650)*env(t,.003,.075)
  for j in range(12):
   u=time(R.uniform(.035,.075)); f=R.uniform(450,1500); add(a,.22*np.sin(2*np.pi*(f*u-1200*u*u))*env(u,.0015,.018),R.uniform(.007,d*.65))
 return tail(a)
def seamless(a):
 # overlap-add an extra 0.35 s at the seam, then remove overlap
 n=int(.35*S); w=np.linspace(0,1,n); a[:n]=a[:n]*w+a[-n:]*(1-w); return a[:-n]
def ambience(kind):
 d=12.35; t=time(d); a=np.zeros_like(t)
 if kind=='agua':
  # broad turbulent flow, low gurgles and irregular droplets, no tonal oscillator loop
  a=.16*noise(d,100,650)*(1+.23*np.sin(2*np.pi*.43*t))+.105*noise(d,650,3100)+.025*noise(d,2800,8500)
  for j in range(115):
   u=time(R.uniform(.045,.16)); f=R.uniform(190,1400); phase=2*np.pi*(f*u+R.uniform(-1000,700)*u*u); b=(.07*np.sin(phase)+.05*noise(len(u)/S,600,5100))*env(u,.003,R.uniform(.016,.048)); add(a,b,R.uniform(0,d-.2))
 elif kind=='fogo':
  a=.055*noise(d,80,460)+.055*noise(d,450,1800)
  for j in range(95):
   u=time(R.uniform(.016,.12)); b=(.4*noise(len(u)/S,250,6500)+.18*np.sin(2*np.pi*R.uniform(90,250)*u))*env(u,.0006,R.uniform(.006,.028)); add(a,b*R.uniform(.35,1.05),R.uniform(0,d-.15))
 elif kind=='dia':
  a=.035*noise(d,110,900)+.013*noise(d,1100,3500)
  for j in range(9):
   start=R.uniform(.25,d-.65)
   for k in range(R.integers(2,4)):
    u=time(.12); f=R.uniform(1850,3250); b=.10*np.sin(2*np.pi*(f*u+2500*u*u))*np.sin(np.pi*u/.12)**2; add(a,b,start+.14*k)
 else:
  a=.03*noise(d,90,700)+.012*noise(d,850,2200)
  for j in range(20):
   st=R.uniform(0,d-.45); f=R.uniform(3300,4600)
   for k in range(3):
    u=time(.045); add(a,.055*np.sin(2*np.pi*f*u)*np.sin(np.pi*u/.045)**2,st+k*.06)
 return seamless(a)
def save(name,a,peak):
 a=a-np.mean(a); a=a/(max(np.max(np.abs(a)),1e-6))*peak
 with wave.open(str(out/(name+'.wav')),'wb') as w:
  w.setparams((1,2,S,len(a),'NONE','not compressed'));w.writeframes(np.round(a*32767).astype('<i2').tobytes())
for m in ['grama','pedra','madeira','areia','neve','vidro']:
 for ac in ['passo','quebrar','colocar']:
  prefix=ac if m=='grama' and ac!='passo' else ac+'_'+m
  for v in range(3): save(prefix+('' if v==0 else '_'+str(v+1)),impact(m,ac),{'passo':.43,'quebrar':.82,'colocar':.65}[ac]*R.uniform(.86,1))
for ac,d,pk in [('pular',.18,.48),('coletar',.20,.63),('atingir',.24,.70),('respingo',.42,.70)]:
 for v in range(3):save(ac+('' if v==0 else '_'+str(v+1)),pop(d,ac),pk*R.uniform(.9,1))
for ac,pk in [('agua',.75),('fogo',.75),('dia',.48),('noite',.48)]:save(ac,ambience(ac),pk)

# Sons adicionais: fallback apenas quando o arquivo fornecido nao existe.
for ac,d in [("dano_steve",.24),("morte_steve",.60)]:
 if not (out/(ac+".wav")).exists():save(ac,pop(d,"atingir"),.65)
print(len(list(out.glob('*.wav'))),'WAV')
