if ('serviceWorker' in navigator) {
    const sw = navigator.serviceWorker;
    const banner = document.getElementById('update');
    const notice = document.getElementById('notice');
    const apply = document.getElementById('apply');
    const later = document.getElementById('later');
    let controller = sw.controller;
    let pending, timer;

    function offer(worker) {
        if (timer || pending === worker) return;
        pending = worker;
        notice.textContent = 'Nuova versione disponibile!';
        banner.hidden = false;
    }

    later.onclick = () => { banner.hidden = true; };
    function retry() {
        clearTimeout(timer);
        timer = null;
        Module._prepareUpdate(0);
        apply.disabled = later.disabled = false;
        notice.textContent = 'Aggiornamento non riuscito. Riprova.';
    }

    apply.onclick = () => {
        if (!Module.gameReady) {
            notice.textContent = 'Gioco in avvio. Riprova fra poco.';
            return;
        }
        if (!Module._prepareUpdate(1)) {
            notice.textContent = 'Salvataggio non riuscito. Riprova.';
            return;
        }
        // Another tab may already have activated the downloaded release.
        if (pending === sw.controller) {
            location.reload();
            return;
        }
        apply.disabled = later.disabled = true;
        notice.textContent = 'Aggiornamento in corso…';
        timer = setTimeout(retry, 15000);
        try {
            pending.postMessage('APPLY_UPDATE');
        } catch {
            retry();
        }
    };

    sw.addEventListener('controllerchange', () => {
        if (timer) {
            clearTimeout(timer);
            location.reload();
        } else if (controller && sw.controller) {
            offer(sw.controller);
        }
        controller = sw.controller;
    });

    sw.register('./sw.js', {updateViaCache: 'none'}).then(reg => {
        function watch() {
            const worker = reg.installing;
            if (worker) worker.addEventListener('statechange', () => {
                if (worker.state === 'installed' && reg.active) offer(worker);
            });
            if (reg.waiting && reg.active) offer(reg.waiting);
        }
        reg.addEventListener('updatefound', watch);
        watch();
        function check() {
            if (!document.hidden && navigator.onLine && !reg.installing)
                reg.update().catch(() => {}); // Offline play needs no network.
        }
        document.addEventListener('visibilitychange', check);
        window.addEventListener('online', check);
        check();
    }).catch(error => console.warn('Modalità offline non disponibile', error));
}
