// Guarda los archivos del Infinitograma en el celu o la compu para que funcione sin conexión.
// Con conexión siempre se usa lo último que está publicado; lo guardado es el respaldo para cuando no hay internet
// o la red tarda demasiado. Al subir cambios no hace falta tocar nada acá.
const CACHE='infinitograma';
const FILES=['./','clues.json','worlds/01.txt','manifest.webmanifest','icon.svg','icon-192.png','icon-512.png','icon-180.png','fonts/fredoka.woff2','fonts/outfit.woff2'];
self.addEventListener('install',e=>{e.waitUntil(caches.open(CACHE).then(c=>c.addAll(FILES.map(f=>new Request(f,{cache:'reload'})))).then(()=>self.skipWaiting()))});
// las versiones viejas guardaban todo con otro nombre (infinitograma-v16…): se borran. Solo las de este juego:
// en GitHub Pages todos los proyectos de la misma cuenta comparten este espacio
self.addEventListener('activate',e=>{e.waitUntil(caches.keys().then(ks=>Promise.all(ks.filter(k=>k!==CACHE&&k.startsWith('infinitograma-')).map(k=>caches.delete(k)))).then(()=>self.clients.claim()))});
self.addEventListener('fetch',e=>{
  const r=e.request,u=new URL(r.url);
  if(r.method!=='GET'||u.origin!==location.origin)return;
  // la página se guarda siempre con la misma dirección, tenga o no ?semilla=…
  const key=u.origin+(u.pathname.endsWith('/index.html')?u.pathname.slice(0,-10):u.pathname);
  e.respondWith((async()=>{
    const c=await caches.open(CACHE),hit=await c.match(key);
    // lo que casi nunca cambia (tipografías e íconos) sale directo de lo guardado
    if(hit&&/\.(woff2|png|svg)$/.test(u.pathname))return hit;
    const ctl=new AbortController(),t=setTimeout(()=>ctl.abort(),hit?3500:20000);
    try{
      const res=await fetch(key,{cache:'no-cache',signal:ctl.signal});
      if(res.ok)c.put(key,res.clone());
      return res;
    }catch(err){if(hit)return hit;throw err}
    finally{clearTimeout(t)}
  })());
});
