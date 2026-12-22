# Revisa un mundo antes de publicarlo. Uso:  python3 revisar.py ../worlds/01.txt [faltan.txt]
# Controla que toda corrida de 2 o más casillas sea una palabra del vocabulario de 4 a 9 letras, que ninguna
# se repita, que no queden letras sueltas ni palabras huérfanas (sin ningún cruce), y cuenta cuántas tienen pista.
# Si se le pasa un segundo archivo, escribe ahí las palabras que todavía no tienen pista.
import sys,json,collections,os
AQUI=os.path.dirname(os.path.abspath(__file__))
fn=sys.argv[1];rows=[l.rstrip('\n').replace('[','Ñ') for l in open(fn,encoding='utf8') if l.strip()]
N=len(rows);assert all(len(r)==N for r in rows),'no es cuadrado'
# en el vocabulario la Ñ va escrita como [ (así cada letra ocupa un solo byte para el generador)
WS=set(l.split()[0].replace('[','Ñ') for l in open(os.path.join(AQUI,'vocabulario.txt'),encoding='utf8') if l.strip())
CL=json.load(open(os.path.join(AQUI,'pistas_banco.json'),encoding='utf8'))
PROH=set(open(os.path.join(AQUI,'prohibidas.txt')).read().split())
ch=lambda x,y:rows[y%N][x%N]
def runl(x,y,dx,dy):
    a=b=0
    while a<N and ch(x-dx*(a+1),y-dy*(a+1))!='#':a+=1
    while b<N and ch(x+dx*(b+1),y+dy*(b+1))!='#':b+=1
    return a,a+b+1
words=[];bad=[];sueltas=0;sincruce=0;negras=0;huer=[]
for y in range(N):
  for x in range(N):
    if ch(x,y)=='#':negras+=1;continue
    largos=[]
    for dx,dy in ((1,0),(0,1)):
      a,L=runl(x,y,dx,dy);largos.append(L)
      if a==0 and L>=2:
        w=''.join(ch(x+dx*t,y+dy*t) for t in range(L));words.append(w)
        if L<4 or L>9 or w not in WS:bad.append(w)
        if all(runl(x+dx*t,y+dy*t,dy,dx)[1]==1 for t in range(L)):huer.append(w)
    if max(largos)<2:sueltas+=1
    elif min(largos)==1:sincruce+=1
c=collections.Counter(words);rep=[(w,n) for w,n in c.items() if n>1]
hist=collections.Counter(len(w) for w in words);falta=sorted(set(words)-set(CL))
print(f'{fn}: {len(words)} palabras ({len(c)} distintas)')
print(f'  fuera del vocabulario o de largo inválido: {len(bad)} {bad[:8]}')
print(f'  repetidas: {len(rep)} {rep[:8]}')
proh=sorted(set(w.replace('Ñ','[') for w in words)&PROH)
print(f'  prohibidas: {len(proh)} {proh[:8]}')
print(f'  letras sueltas: {sueltas} · palabras huérfanas: {len(huer)} {huer[:8]}')
print(f'  casillas negras: {negras/N/N:.1%} · letras que están en una sola palabra: {sincruce/(N*N-negras):.1%}')
print(f'  largos: {dict(sorted(hist.items()))}')
print(f'  con pista: {len(set(words)&set(CL))} · sin pista: {len(falta)}')
if len(sys.argv)>2:open(sys.argv[2],'w',encoding='utf8').write('\n'.join(falta)+'\n')
ok=not(bad or rep or sueltas or huer or proh)
print('  LISTO PARA PUBLICAR' if ok and not falta else '  NO PUBLICAR TODAVÍA' if not ok else '  El mundo está bien; faltan pistas')
sys.exit(0 if ok else 1)
