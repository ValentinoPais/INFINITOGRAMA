// Guarda los archivos del Infinitograma para que abra rápido y funcione sin conexión.
// Muestra lo guardado al instante y lo actualiza por detrás para la próxima vez.
const CACHE='infinitograma-v15';
const FILES=['./','index.html','clues.json','worlds/01.txt','manifest.webmanifest','icon.svg','icon-192.png','icon-512.png','icon-180.png'];
self.addEventListener('install',e=>{e.waitUntil(caches.open(CACHE).then(c=>c.addAll(FILES)).then(()=>self.skipWaiting()))});
self.addEventListener('activate',e=>{e.waitUntil(caches.keys().then(ks=>Promise.all(ks.filter(k=>k!==CACHE).map(k=>caches.delete(k)))).then(()=>self.clients.claim()))});
self.addEventListener('fetch',e=>{
  const r=e.request;if(r.method!=='GET')return;
  e.respondWith(caches.open(CACHE).then(async c=>{
    const hit=await c.match(r,{ignoreSearch:true});
    const net=fetch(r).then(res=>{if(res.ok&&(new URL(r.url).origin===location.origin||r.url.includes('fonts.g')))c.put(r,res.clone());return res}).catch(()=>hit);
    return hit||net;
  }));
});
