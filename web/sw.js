// The build supplies a revision for the entire game, including this worker.
const prefix = 'play:' + self.registration.scope + ':';
const version = prefix + '__REVISION__';
const files = __FILES__;
const urls = new Set(files.map(file => new URL(file, self.registration.scope).href));

self.addEventListener('install', event => {
    event.waitUntil((async () => {
        const cache = await caches.open(version);
        await cache.addAll([...urls].map(url => new Request(url, {cache: 'reload'})));
    })());
});

// Only the explicit update action replaces a worker with live clients.
self.addEventListener('message', event => {
    if (event.data === 'APPLY_UPDATE') event.waitUntil(self.skipWaiting());
});

self.addEventListener('activate', event => {
    event.waitUntil((async () => {
        for (const key of await caches.keys()) {
            if (key.startsWith(prefix) && key !== version) await caches.delete(key);
        }
        await self.clients.claim();
    })());
});

self.addEventListener('fetch', event => {
    const request = event.request;
    if (request.method !== 'GET') return;
    const url = new URL(request.url);
    url.search = '';
    if (url.href === self.registration.scope) url.pathname += 'index.html';
    if (!urls.has(url.href)) return;
    event.respondWith((async () => {
        const cache = await caches.open(version);
        return (await cache.match(url.href)) || fetch(request);
    })());
});
