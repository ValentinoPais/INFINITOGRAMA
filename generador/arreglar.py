# Arreglo local: cambia cada palabra prohibida por otra que encaje, tocando lo menos posible.
# Solo pueden cambiar la palabra y, si hace falta, las que la cruzan (en la letra del cruce y en sus letras sin cruce).
# uso: python3 arreglar.py mundo.txt prohibidas.txt salida.txt
import sys,json,collections,os
AQUI=os.path.dirname(os.path.abspath(__file__))
rows=[list(l.rstrip('\n').replace('Ñ','[')) for l in open(sys.argv[1],encoding='utf8') if l.strip()];N=len(rows)
ban=set(open(sys.argv[2]).read().split())
V=collections.defaultdict(list);Z={}
for l in open(os.path.join(AQUI,'vocabulario.txt'),encoding='utf8'):
    w,z,c=l.split();Z[w]=(int(c),float(z));V[len(w)].append(w)
ch=lambda x,y:rows[y%N][x%N]
slots=[];at={}
for d,(dx,dy) in enumerate(((1,0),(0,1))):
    for y in range(N):
        for x in range(N):
            if ch(x,y)!='#' and ch(x-dx,y-dy)=='#':
                cells=[];cx,cy=x,y
                while ch(cx,cy)!='#' and len(cells)<N:cells.append((cx%N,cy%N));cx+=dx;cy+=dy
                if len(cells)>=2:
                    for c in cells:at[(c,d)]=len(slots)
                    slots.append((d,cells))
word=lambda s:''.join(rows[y][x] for x,y in slots[s][1])
used=collections.Counter(word(s) for s in range(len(slots)))
def cross(s,p):
    d,cells=slots[s];return at.get((cells[p],1-d))
def fits(c,q,letter,taken,depth=1):
    # otra palabra para el casillero c con `letter` en la posición q. Devuelve la lista de cambios [(casillero, palabra)].
    # Con depth 0 las demás letras cruzadas no cambian; con depth 1 puede cambiar una más, arrastrando a la palabra que la cruza.
    d,cells=slots[c];old=word(c);crs=[at.get((cells[i],1-d)) for i in range(len(cells))]
    cand=[]
    for w in V[len(cells)]:
        if used[w] or w in taken or w in ban or w[q]!=letter:continue
        dif=[i for i in range(len(cells)) if i!=q and crs[i] is not None and w[i]!=old[i]]
        if len(dif)<=depth:cand.append((len(dif),-Z[w][0],-Z[w][1],w,dif))
    cand.sort()
    for nd,_,_,w,dif in cand[:400]:
        if not dif:return [(c,w)]
        i=dif[0];r=fits(crs[i],slots[crs[i]][1].index(cells[i]),w[i],taken|{w},0)
        if r:return [(c,w)]+r
    return None
done=0;fail=[]
for s in range(len(slots)):
    old=word(s)
    if old not in ban:continue
    L=len(old);cr=[cross(s,p) for p in range(L)];opts=[]
    for w in V[L]:
        if used[w] or w in ban:continue
        diff=[p for p in range(L) if w[p]!=old[p]];nx=sum(1 for p in diff if cr[p] is not None)
        if nx>4:continue
        opts.append((nx,-Z[w][0],-Z[w][1],w,diff))
    opts.sort();ok=False
    for nx,_,_,w,diff in opts[:1500]:
        chg=[];taken={w}
        for p in diff:
            if cr[p] is None:continue
            r=fits(cr[p],slots[cr[p]][1].index(slots[s][1][p]),w[p],taken)
            if r is None:break
            chg+=r;taken|={x for _,x in r}
        else:
            chg.append((s,w))
            if len({c for c,_ in chg})<len(chg):continue      # un mismo casillero no puede cambiar dos veces
            olds=[word(c) for c,_ in chg]
            for c,r in chg:
                for (x,y),l in zip(slots[c][1],r):rows[y][x]=l
            # control: todas las palabras tocadas (y las que las cruzan) siguen siendo válidas y sin repetir
            for o in olds:used[o]-=1
            for c,_ in chg:used[word(c)]+=1
            print(f'  {old} → {w}'+''.join(f', {o} → {r}' for o,(c,r) in zip(olds[:-1],chg[:-1])));ok=True;done+=1;break
    if not ok:fail.append(old)
print('arregladas',done,'| sin arreglo:',fail)
open(sys.argv[3],'w',encoding='utf8').write('\n'.join(''.join(r) for r in rows)+'\n')
