/* Generador del crucigrama infinito (mundo de N×N casillas que da la vuelta en los bordes).
   1) Trama: recocido simulado sobre las negras. Toda corrida mide 1 o entre 3 y 9, ninguna casilla queda
      suelta, pocas de 3 letras y una proporción de negras cercana a la pedida.
   2) Palabras: llenado por el casillero más trabado primero; si uno se queda sin palabras posibles, se borran
      las que lo cruzan y se sigue. Ninguna palabra se repite en todo el mundo.
   Uso: cgen semilla vocab.txt salida.txt [negras] */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#include <time.h>

#define N 104
#define NC (N*N)
#define MAXL 9
#define AL 27

static uint64_t rs = 88172645463325252ULL;
static inline uint64_t xr(void){ rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return rs; }
static inline double ur(void){ return (xr() >> 11) * (1.0 / 9007199254740992.0); }
static inline int ri(int n){ return (int)(ur() * n); }

/* ---------- trama ---------- */
static unsigned char B[NC]; static char G0[NC];
static int hl[NC], vl[NC];
static double TB = 0.30;
static int MINW = 4;
static double CLB = 1.5;   /* preferencia por palabras que ya tienen pista */   /* largo mínimo de palabra: no hay de 3 */
static double W5 = 0.0;   /* para que no la mitad de las palabras sean de 5 letras */
static double W2 = 30, W3 = 2.5, W4 = 0.25, W9 = 0.6, W8 = 0.2, WLONG = 30, WO = 30, WU = 0.0, WBLK = 0.5, WD = 0.3, WSQ = 0.6, WISO = 0.0;

static double runPen(int L){
  if (L <= 1) return 0;
  if (L < MINW) return W2;
  if (L == 3) return W3;
  if (L == 4) return W4;
  if (L == 5) return W5;
  if (L <= 7) return 0;
  if (L == 8) return W8;
  if (L == 9) return W9;
  return WLONG + (L - 9) * 3;
}
static double cellE(int c){
  if (B[c]) return 0;
  int h = hl[c], v = vl[c];
  double e = runPen(h) / h + runPen(v) / v;
  if (h < MINW && v < MINW) e += WO;                 /* letra suelta */
  else if (h == 1 || v == 1) e += WU;          /* sin cruce */
  return e;
}
static void rowRuns(int y){
  int s = -1;
  for (int x = 0; x < N; x++) if (B[y*N+x]) { s = x; break; }
  if (s < 0) { for (int x = 0; x < N; x++) hl[y*N+x] = N; return; }
  hl[y*N+s] = 0;
  int i = 1;
  while (i < N) {
    int c = (s + i) % N;
    if (B[y*N+c]) { hl[y*N+c] = 0; i++; continue; }
    int st = i;
    while (i < N && !B[y*N+(s+i)%N]) i++;
    for (int j = st; j < i; j++) hl[y*N+(s+j)%N] = i - st;
  }
}
static void colRuns(int x){
  int s = -1;
  for (int y = 0; y < N; y++) if (B[y*N+x]) { s = y; break; }
  if (s < 0) { for (int y = 0; y < N; y++) vl[y*N+x] = N; return; }
  vl[s*N+x] = 0;
  int i = 1;
  while (i < N) {
    int c = (s + i) % N;
    if (B[c*N+x]) { vl[c*N+x] = 0; i++; continue; }
    int st = i;
    while (i < N && !B[((s+i)%N)*N+x]) i++;
    for (int j = st; j < i; j++) vl[((s+j)%N)*N+x] = i - st;
  }
}
#define ID(x,y) (((((y)%N)+N)%N)*N+((((x)%N)+N)%N))
static double blkE(int x, int y){ /* cuadrados de 2×2 negros que tocan (x,y) */
  double e = 0;
  for (int dy = -1; dy <= 0; dy++) for (int dx = -1; dx <= 0; dx++)
    if (B[ID(x+dx,y+dy)] && B[ID(x+dx+1,y+dy)] && B[ID(x+dx,y+dy+1)] && B[ID(x+dx+1,y+dy+1)]) e += WBLK;
  /* cuadrados de 3×3 todos blancos que tocan (x,y): zonas muy cerradas, difíciles de llenar */
  for (int dy = -2; dy <= 0; dy++) for (int dx = -2; dx <= 0; dx++) {
    int w = 1; for (int j = 0; j < 3 && w; j++) for (int i = 0; i < 3; i++) if (B[ID(x+dx+i,y+dy+j)]) { w = 0; break; }
    if (w) e += WSQ;
  }
  return e;
}
static double isoE(int x, int y){ /* negras sin ninguna negra al lado, en (x,y) y sus 4 vecinas */
  if (WISO == 0) return 0;
  double e = 0; const int D[5][2] = {{0,0},{1,0},{-1,0},{0,1},{0,-1}};
  for (int k = 0; k < 5; k++) { int a = x + D[k][0], b = y + D[k][1];
    if (B[ID(a,b)] && !B[ID(a+1,b)] && !B[ID(a-1,b)] && !B[ID(a,b+1)] && !B[ID(a,b-1)]) e += WISO; }
  return e;
}
static double lineE(int x, int y){
  double e = 0;
  for (int i = 0; i < N; i++) e += cellE(y*N+i);
  for (int i = 0; i < N; i++) if (i != y) e += cellE(i*N+x);
  return e;
}
static int nblack = 0;
static double densE(int nb){ double d = nb - TB * NC; return WD * fabs(d); }

static void makePattern(long moves){
  for (int c = 0; c < NC; c++) { B[c] = ur() < TB; nblack += B[c]; }
  for (int y = 0; y < N; y++) rowRuns(y);
  for (int x = 0; x < N; x++) colRuns(x);
  double T0 = 3.0, T1 = 0.03;
  for (long m = 0; m < moves; m++) {
    double T = T0 * pow(T1 / T0, (double)m / moves);
    int x = ri(N), y = ri(N), c = y*N+x;
    double e0 = lineE(x, y) + blkE(x, y) + isoE(x, y) + densE(nblack);
    B[c] ^= 1; nblack += B[c] ? 1 : -1; rowRuns(y); colRuns(x);
    double e1 = lineE(x, y) + blkE(x, y) + isoE(x, y) + densE(nblack);
    double d = e1 - e0;
    if (d > 0 && ur() >= exp(-d / T)) { B[c] ^= 1; nblack += B[c] ? 1 : -1; rowRuns(y); colRuns(x); }
  }
}
static int patternBad(int *n3){
  int bad = 0; *n3 = 0;
  for (int c = 0; c < NC; c++) if (!B[c]) {
    int h = hl[c], v = vl[c];
    if ((h >= 2 && h < MINW) || (v >= 2 && v < MINW) || h > MAXL || v > MAXL || (h < MINW && v < MINW)) bad++;
  }
  for (int c = 0; c < NC; c++) if (!B[c]) {
    int x = c % N, y = c / N;
    if (hl[c] == 3 && B[ID(x-1,y)]) (*n3)++;
    if (vl[c] == 3 && B[ID(x,y-1)]) (*n3)++;
  }
  return bad;
}

/* ---------- vocabulario ---------- */
typedef struct { int n, nw; unsigned char *code; float *z; unsigned char *clue; uint64_t *full, *mask, *used, *ban; } Voc;
static Voc V[MAXL+1];
static inline uint64_t *MASK(int L, int p, int a){ return V[L].mask + ((size_t)(p*AL + a)) * V[L].nw; }
static int code(char ch){ return ch == '[' ? 26 : ch - 'A'; }
static char letter(int a){ return a == 26 ? '[' : 'A' + a; }

static void loadVocab(const char *fn){
  FILE *f = fopen(fn, "r"); if (!f) { perror(fn); exit(1); }
  static char w[64]; float z; int cl;
  int cap[MAXL+1] = {0};
  for (int L = 3; L <= MAXL; L++) { cap[L] = 16384; V[L].code = malloc(cap[L]*L); V[L].z = malloc(cap[L]*4); V[L].clue = malloc(cap[L]); }
  while (fscanf(f, "%63s %f %d", w, &z, &cl) == 3) {
    int L = strlen(w); if (L < 3 || L > MAXL) continue;
    Voc *v = &V[L]; if (v->n >= cap[L]) continue;
    for (int p = 0; p < L; p++) v->code[v->n*L+p] = code(w[p]);
    v->z[v->n] = z; v->clue[v->n] = cl; v->n++;
  }
  fclose(f);
  for (int L = 3; L <= MAXL; L++) {
    Voc *v = &V[L]; v->nw = (v->n + 63) / 64;
    v->full = calloc(v->nw, 8); v->used = calloc(v->nw, 8); v->ban = calloc(v->nw, 8); v->mask = calloc((size_t)L*AL*v->nw, 8);
    for (int i = 0; i < v->n; i++) {
      v->full[i>>6] |= 1ULL << (i & 63);
      for (int p = 0; p < L; p++) MASK(L, p, v->code[i*L+p])[i>>6] |= 1ULL << (i & 63);
    }
  }
}

/* ---------- casilleros (slots) ---------- */
#define MAXS 6000
static int S = 0, SL[MAXS], SC[MAXS][MAXL], asg[MAXS], cnt[MAXS], conf[MAXS];
static uint64_t *dom[MAXS];
static int cs[NC][2], cp[NC][2];            /* casillero horizontal/vertical de cada casilla y la posición */
static int let[NC], ref[NC];
static int byL[MAXL+1][MAXS], nbyL[MAXL+1];

static void buildSlots(void){
  for (int c = 0; c < NC; c++) { cs[c][0] = cs[c][1] = -1; let[c] = -1; ref[c] = 0; }
  for (int y = 0; y < N; y++) for (int x = 0; x < N; x++) {
    int c = y*N+x; if (B[c]) continue;
    if (hl[c] >= MINW && B[ID(x-1,y)]) { int s = S++; SL[s] = hl[c]; for (int p = 0; p < SL[s]; p++) { int cc = ID(x+p,y); SC[s][p] = cc; cs[cc][0] = s; cp[cc][0] = p; } }
    if (vl[c] >= MINW && B[ID(x,y-1)]) { int s = S++; SL[s] = vl[c]; for (int p = 0; p < SL[s]; p++) { int cc = ID(x,y+p); SC[s][p] = cc; cs[cc][1] = s; cp[cc][1] = p; } }
  }
  for (int s = 0; s < S; s++) { asg[s] = -1; conf[s] = 0; dom[s] = malloc(V[SL[s]].nw * 8); byL[SL[s]][nbyL[SL[s]]++] = s; }
}
static inline int other(int s, int p, int *q){ int c = SC[s][p], d = cs[c][0] == s ? 1 : 0; *q = cp[c][d]; return cs[c][d]; }
static void recompute(int s){
  int L = SL[s]; Voc *v = &V[L]; uint64_t *d = dom[s];
  memcpy(d, v->full, v->nw * 8);
  for (int p = 0; p < L; p++) { int c = SC[s][p]; if (let[c] >= 0) { uint64_t *m = MASK(L, p, let[c]); for (int i = 0; i < v->nw; i++) d[i] &= m[i]; } }
  int k = 0; for (int i = 0; i < v->nw; i++) k += __builtin_popcountll(d[i] & ~v->used[i]);
  cnt[s] = k;
}
static int nun;
static void assign(int s, int w){
  int L = SL[s]; Voc *v = &V[L];
  asg[s] = w; nun--; v->used[w>>6] |= 1ULL << (w & 63);
  for (int p = 0; p < L; p++) {
    int c = SC[s][p], a = v->code[w*L+p];
    ref[c]++;
    if (let[c] < 0) { let[c] = a; int q, t = other(s, p, &q); if (t >= 0 && asg[t] < 0) recompute(t); }
  }
  for (int i = 0; i < nbyL[L]; i++) { int t = byL[L][i]; if (asg[t] < 0 && (dom[t][w>>6] >> (w & 63) & 1)) cnt[t]--; }
}
static void unassign(int s){
  int L = SL[s]; Voc *v = &V[L]; int w = asg[s];
  asg[s] = -1; nun++; v->used[w>>6] &= ~(1ULL << (w & 63));
  for (int i = 0; i < nbyL[L]; i++) { int t = byL[L][i]; if (t != s && asg[t] < 0 && (dom[t][w>>6] >> (w & 63) & 1)) cnt[t]++; }
  for (int p = 0; p < L; p++) {
    int c = SC[s][p];
    if (--ref[c] == 0) { let[c] = -1; int q, t = other(s, p, &q); if (t >= 0 && asg[t] < 0) recompute(t); }
  }
  recompute(s);
}
static int countWith(int t, int q, int a){
  int L = SL[t]; Voc *v = &V[L]; uint64_t *m = MASK(L, q, a), *d = dom[t]; int k = 0;
  for (int i = 0; i < v->nw; i++) k += __builtin_popcountll(d[i] & m[i] & ~v->used[i]);
  return k;
}
static int choose(int s){
  int L = SL[s]; Voc *v = &V[L]; uint64_t *d = dom[s];
  int best = -1; double bs = -1e18; int seen = 0, good = 0;
  for (int i = 0; i < v->nw && good < 40 && seen < 4000; i++) {
    uint64_t x = d[i] & ~v->used[i];
    while (x && good < 40 && seen < 4000) {
      int w = i*64 + __builtin_ctzll(x); x &= x - 1; seen++;
      double sc = 0; int ok = 1;
      for (int p = 0; p < L && ok; p++) {
        int c = SC[s][p]; if (let[c] >= 0) continue;
        int q, t = other(s, p, &q); if (t < 0 || asg[t] >= 0) continue;
        int k = countWith(t, q, v->code[w*L+p]);
        if (SL[t] == L && (dom[t][w>>6] >> (w & 63) & 1) && k > 0) k--;  /* la misma palabra no puede ir en el cruce */
        if (!k) ok = 0; else sc += log(k);
      }
      if (!ok) continue;
      good++;
      sc += v->clue[w] * CLB + v->z[w] * 0.6 + ur() * 2.0 - good * 0.03;
      if (sc > bs) { bs = sc; best = w; }
    }
  }
  return best;
}
static int cands(int s, int *out, int K){
  int L = SL[s]; Voc *v = &V[L]; uint64_t *d = dom[s];
  static double scv[64]; static int wv[64]; int n = 0, seen = 0;
  for (int i = 0; i < v->nw && n < 14 && seen < 3000; i++) {
    uint64_t x = d[i] & ~v->used[i];
    while (x && n < 14 && seen < 3000) {
      int w = i*64 + __builtin_ctzll(x); x &= x - 1; seen++;
      double sc = 0; int ok = 1;
      for (int p = 0; p < L && ok; p++) {
        int c = SC[s][p]; if (let[c] >= 0) continue;
        int q, t = other(s, p, &q); if (t < 0 || asg[t] >= 0) continue;
        int k = countWith(t, q, v->code[w*L+p]);
        if (SL[t] == L && (dom[t][w>>6] >> (w & 63) & 1) && k > 0) k--;
        if (!k) ok = 0; else sc += log(k);
      }
      if (!ok) continue;
      scv[n] = sc + v->clue[w] * CLB + v->z[w] * 0.6 + ur() * 2.0 - n * 0.05; wv[n] = w; n++;
    }
  }
  for (int i = 1; i < n; i++) { double a = scv[i]; int b = wv[i], j = i - 1; while (j >= 0 && scv[j] < a) { scv[j+1] = scv[j]; wv[j+1] = wv[j]; j--; } scv[j+1] = a; wv[j+1] = b; }
  if (n > K) n = K; for (int i = 0; i < n; i++) out[i] = wv[i];
  return n;
}
/* búsqueda hacia atrás dentro de una zona R de casilleros vacíos */
static int Rl[MAXS], nR, mark[MAXS], failc[MAXS], touched[MAXS], ntouch;
static long nodes, budget;
static void hit(int t){ if (!failc[t]) touched[ntouch++] = t; failc[t]++; }
static int dfs(void){
  int s = -1, bc = 1 << 30;
  for (int i = 0; i < nR; i++) { int t = Rl[i]; if (asg[t] < 0 && cnt[t] < bc) { bc = cnt[t]; s = t; } }
  if (s < 0) return 1;
  if (bc == 0) { hit(s); return 0; }
  if (++nodes > budget) return -1;
  int cd[6], nc = cands(s, cd, 6);
  if (!nc) { hit(s); return 0; }
  for (int k = 0; k < nc; k++) {
    assign(s, cd[k]);
    int ok = 1;
    for (int p = 0; p < SL[s] && ok; p++) { int q, t = other(s, p, &q); if (t >= 0 && asg[t] < 0 && cnt[t] == 0) { ok = 0; hit(t); } }
    if (ok) { int r = dfs(); if (r == 1) return 1; if (r < 0) { unassign(s); return -1; } }
    unassign(s);
  }
  return 0;
}
static void region(int c, int rad, int cap){
  static int q[MAXS], dist[MAXS]; int h = 0, tl = 0; nR = 0;
  q[tl++] = c; mark[c] = 1; dist[c] = 0;
  while (h < tl && nR < cap) {
    int s = q[h++]; Rl[nR++] = s;
    if (dist[s] >= rad) continue;
    for (int p = 0; p < SL[s]; p++) { int qq, t = other(s, p, &qq); if (t >= 0 && asg[t] < 0 && !mark[t]) { mark[t] = 1; dist[t] = dist[s] + 1; q[tl++] = t; } }
  }
  for (int i = 0; i < tl; i++) mark[q[i]] = 0;
}
static void erase(int s, int r){
  int L = SL[s];
  for (int p = 0; p < L; p++) {
    int q, t = other(s, p, &q); if (t < 0) continue;
    if (r > 1) erase(t, r - 1);
    if (asg[t] >= 0) unassign(t);
  }
}

/* ---------- negras nuevas donde no cierra ----------
   Si un casillero falla muchas veces, se le pone una negra (siempre que las corridas sigan siendo válidas)
   y se rearman los casilleros conservando las palabras que no cambiaron. */
static int okCell(int a){ if (B[a]) return 1; int h = hl[a], v = vl[a];
  return !((h >= 2 && h < MINW) || (v >= 2 && v < MINW) || h > MAXL || v > MAXL || (h < MINW && v < MINW)); }
static int tryBlackAt(int c){
  int x = c % N, y = c / N, ok = 1; B[c] = 1; rowRuns(y); colRuns(x);
  for (int i = 0; i < N && ok; i++) ok = okCell(y*N+i) && okCell(i*N+x);
  if (!ok) { B[c] = 0; rowRuns(y); colRuns(x); } else nblack++;
  return ok;
}
static int keyW[NC][2], keyL[NC][2];
static void rebuild(void){
  for (int c = 0; c < NC; c++) keyW[c][0] = keyW[c][1] = -1;
  for (int s = 0; s < S; s++) if (asg[s] >= 0) { int st = SC[s][0], d = cs[st][0] == s ? 0 : 1; keyW[st][d] = asg[s]; keyL[st][d] = SL[s]; }
  for (int s = 0; s < S; s++) free(dom[s]);
  for (int L = 0; L <= MAXL; L++) { nbyL[L] = 0; if (L >= 3) memcpy(V[L].used, V[L].ban, V[L].nw * 8); }
  S = 0; buildSlots(); for (int s = 0; s < S; s++) recompute(s); nun = S;
  for (int s = 0; s < S; s++) { int st = SC[s][0], d = cs[st][0] == s ? 0 : 1; if (keyW[st][d] >= 0 && keyL[st][d] == SL[s]) assign(s, keyW[st][d]); }
}
static int addBlack(int f){
  int L = SL[f], ord[MAXL]; for (int i = 0; i < L; i++) ord[i] = i;
  for (int i = L - 1; i > 0; i--) { int j = ri(i + 1), t = ord[i]; ord[i] = ord[j]; ord[j] = t; }
  for (int pass = 0; pass < 2; pass++) for (int i = 0; i < L; i++) {
    int c = SC[f][ord[i]], q, t = other(f, ord[i], &q);
    if (pass == 0 && t >= 0 && asg[t] >= 0) continue;
    if (tryBlackAt(c)) { rebuild(); return 1; }
  }
  return 0;
}

int main(int argc, char **argv){
  if (argc < 4) { fprintf(stderr, "uso: cgen semilla vocab salida [negras]\n"); return 1; }
  rs ^= (uint64_t)atoll(argv[1]) * 0x9E3779B97F4A7C15ULL; for (int i = 0; i < 20; i++) xr();
  if (argc > 4) TB = atof(argv[4]);
  if (argc > 5) MINW = atoi(argv[5]);
  if (getenv("WSQ")) WSQ = atof(getenv("WSQ"));
  if (getenv("WU")) WU = atof(getenv("WU"));
  if (getenv("WBLK")) WBLK = atof(getenv("WBLK"));
  if (getenv("W4")) W4 = atof(getenv("W4"));
  if (getenv("W5")) W5 = atof(getenv("W5"));
  if (getenv("CLB")) CLB = atof(getenv("CLB"));
  if (getenv("W8")) W8 = atof(getenv("W8"));
  if (getenv("W9")) W9 = atof(getenv("W9"));
  if (getenv("WISO")) WISO = atof(getenv("WISO"));
  loadVocab(argv[2]);
  clock_t t0 = clock();
  if (getenv("LOADW")) {
    /* reparar un mundo ya hecho: se cargan sus palabras, se sacan las prohibidas y se rellenan esos huecos */
    FILE *f = fopen(getenv("LOADW"), "r"); char line[1024]; int y = 0;
    while (y < N && fgets(line, sizeof line, f)) { int x = 0; for (unsigned char *p = (unsigned char *)line; *p && *p != '\n' && x < N; p++) {
        if (*p == 0xC3 && p[1] == 0x91) { G0[y*N+x] = '['; p++; } else G0[y*N+x] = *p; x++; } y++; }
    fclose(f);
    for (int c = 0; c < NC; c++) B[c] = G0[c] == '#';
    for (int y2 = 0; y2 < N; y2++) rowRuns(y2); for (int x = 0; x < N; x++) colRuns(x);
    nblack = 0; for (int c = 0; c < NC; c++) nblack += B[c];
    buildSlots(); for (int s = 0; s < S; s++) recompute(s); nun = S;
    static char banw[4096][16]; int nb = 0;
    if (getenv("BAN")) { FILE *bf = fopen(getenv("BAN"), "r"); while (nb < 4096 && fscanf(bf, "%15s", banw[nb]) == 1) nb++; fclose(bf); }
    int miss = 0;
    for (int s = 0; s < S; s++) {
      char w[16]; int L = SL[s]; for (int p = 0; p < L; p++) w[p] = G0[SC[s][p]]; w[L] = 0;
      int isb = 0; for (int i = 0; i < nb; i++) if (!strcmp(banw[i], w)) isb = 1;
      if (isb) continue;
      int idx = -1; for (int i = 0; i < V[L].n && idx < 0; i++) { int ok = 1; for (int p = 0; p < L && ok; p++) if (letter(V[L].code[i*L+p]) != w[p]) ok = 0; if (ok) idx = i; }
      if (idx < 0) { miss++; continue; }
      assign(s, idx);
    }
    for (int i = 0; i < nb; i++) { int L = strlen(banw[i]); if (L < 3 || L > MAXL) continue; for (int j = 0; j < V[L].n; j++) { int ok = 1; for (int p = 0; p < L && ok; p++) if (letter(V[L].code[j*L+p]) != banw[i][p]) ok = 0; if (ok) { V[L].used[j>>6] |= 1ULL << (j & 63); V[L].ban[j>>6] |= 1ULL << (j & 63); } } }
    for (int s = 0; s < S; s++) if (asg[s] < 0) recompute(s);
    fprintf(stderr, "cargado: %d casilleros, %d sin palabra (prohibidas %d, fuera del vocabulario %d)\n", S, nun, nb, miss);
    goto fill;
  }
  int n3 = 0, bad = 1;
  for (int tries = 0; tries < 6 && bad; tries++) {
    memset(B, 0, sizeof B); nblack = 0;
    makePattern(6000000);
    bad = patternBad(&n3);
    fprintf(stderr, "trama %d: malas %d, de3 %d, negras %.3f, %.1fs\n", tries, bad, n3, (double)nblack / NC, (double)(clock()-t0)/CLOCKS_PER_SEC);
    if (MINW <= 3 && n3 > V[3].n * 0.8) bad = 1;
  }
  if (bad) { fprintf(stderr, "no salió la trama\n"); return 2; }
  buildSlots();
  for (int s = 0; s < S; s++) recompute(s);
  nun = S;
  int hist[MAXL+1] = {0}; for (int s = 0; s < S; s++) hist[SL[s]]++;
  { int un = 0, wh = 0; for (int c = 0; c < NC; c++) if (!B[c]) { wh++; if (hl[c] == 1 || vl[c] == 1) un++; } fprintf(stderr, "sin cruce %.3f\n", (double)un / wh); }
  fprintf(stderr, "casilleros %d:", S); for (int L = 3; L <= MAXL; L++) fprintf(stderr, " %d:%d(%d)", L, hist[L], V[L].n); fprintf(stderr, "\n");
fill:;
  long steps = 0, confl = 0; int RAD = getenv("RAD") ? atoi(getenv("RAD")) : 2; long BUD = getenv("BUD") ? atol(getenv("BUD")) : 1500;
  long MAXS_ = getenv("MAXST") ? atol(getenv("MAXST")) : 200000; int ADDB = getenv("ADDB") ? atoi(getenv("ADDB")) : 8, added = 0;
  while (nun > 0) {
    if (++steps > MAXS_) { fprintf(stderr, "sin terminar: faltan %d\n", nun);
      int hz[MAXL+1] = {0}, h0[MAXL+1] = {0}, shown = 0;
      for (int t = 0; t < S; t++) if (asg[t] < 0) { hz[SL[t]]++; if (cnt[t] == 0) { h0[SL[t]]++; if (shown < 6) { shown++; fprintf(stderr, "  vacío L%d conf%d: ", SL[t], conf[t]); for (int p = 0; p < SL[t]; p++) { int c = SC[t][p]; fputc(let[c] >= 0 ? (let[c] == 26 ? '~' : 'A' + let[c]) : '.', stderr); } fprintf(stderr, "\n"); } } }
      for (int L = 4; L <= MAXL; L++) { int u = 0; for (int i = 0; i < V[L].nw; i++) u += __builtin_popcountll(V[L].used[i]); fprintf(stderr, "  L%d: sin llenar %d (sin opciones %d), usadas %d de %d\n", L, hz[L], h0[L], u, V[L].n); }
      return 3; }
    int s = -1, bc = 1 << 30, ties = 0;
    for (int t = 0; t < S; t++) if (asg[t] < 0) {
      if (cnt[t] < bc) { bc = cnt[t]; s = t; ties = 1; }
      else if (cnt[t] == bc && ri(++ties) == 0) s = t;
    }
    int r = 0; ntouch = 0;
    /* primero una zona grande; si no cierra, más chica; al final el casillero solo */
    { int rad0 = getenv("FALL") ? 0 : RAD; for (int rad = RAD; rad >= rad0 && r != 1; rad--) { region(s, rad, 40); nodes = 0; budget = BUD; r = dfs(); } }
    if (r != 1) {
      /* no cerró: se borra alrededor del casillero que más falló */
      confl++; int f = s, fm = 0;
      for (int i = 0; i < ntouch; i++) if (failc[touched[i]] > fm) { fm = failc[touched[i]]; f = touched[i]; }
      conf[f]++;
      if (conf[f] > ADDB && addBlack(f)) { added++; continue; }
      erase(f, conf[f] > 10 ? 3 : conf[f] > 4 ? 2 : 1);
      if (f != s && asg[s] < 0) { conf[s]++; if (conf[s] > 6) erase(s, 1); }
    }
    for (int i = 0; i < ntouch; i++) failc[touched[i]] = 0;
    if (steps % 500 == 0) fprintf(stderr, "paso %ld: faltan %d, choques %ld, negras nuevas %d, %.1fs\n", steps, nun, confl, added, (double)(clock()-t0)/CLOCKS_PER_SEC);
  }
  fprintf(stderr, "listo en %ld pasos, %ld choques, %d negras nuevas (negras %.3f), %.1fs\n", steps, confl, added, (double)nblack / NC, (double)(clock()-t0)/CLOCKS_PER_SEC);
  FILE *o = fopen(argv[3], "w");
  for (int y = 0; y < N; y++) { for (int x = 0; x < N; x++) { int c = y*N+x; fputc(B[c] ? '#' : (let[c] >= 0 ? letter(let[c]) : '?'), o); } fputc('\n', o); }
  fclose(o);
  return 0;
}
