// Optional integration test. Run after make web with Playwright and Chromium.
const {chromium} = require('playwright');
const assert = require('node:assert/strict');
const fs = require('node:fs');
const http = require('node:http');
const path = require('node:path');
const dir = path.resolve(process.argv[2] || 'build/6.2/web');
const types = {js:'text/javascript', html:'text/html', wasm:'application/wasm',
               webmanifest:'application/manifest+json', png:'image/png'};
let version = 1;
const server = http.createServer((req, res) => {
    const name = req.url === '/play/' ? 'index.html' : req.url.slice(6);
    if (!req.url.startsWith('/play/') || !/^[\w.-]+$/.test(name) || !fs.existsSync(path.join(dir,name))) {
        res.writeHead(404).end();
        return;
    }
    let body = fs.readFileSync(path.join(dir,name));
    if (name === 'sw.js') body = body.toString().replace("prefix + '", "prefix + '"+version+"-");
    if (name === 'index.html') body = body.toString().replace('<html ', '<html data-build="'+version+'" ');
    res.writeHead(200, {'Content-Type':types[path.extname(name).slice(1)],'Cache-Control':'no-store'});
    res.end(body);
});

async function test(browser) {
    const context = await browser.newContext({viewport:{width:390,height:844},hasTouch:true});
    const page = await context.newPage();
    page.setDefaultTimeout(10000);
    page.on('pageerror', console.error);
    const ready = v => page.waitForFunction(v => document.documentElement.dataset.build === v &&
        window.Module?.gameReady && navigator.serviceWorker.controller, String(v));
    await page.goto('http://127.0.0.1:'+server.address().port+'/play/');
    await ready(1);
    assert(await page.locator('#update').isHidden());
    version++;
    await page.evaluate(() => window.dispatchEvent(new Event('online')));
    await page.waitForSelector('#apply');
    await page.locator('#later').tap();
    assert(await page.locator('#update').isHidden());
    await page.reload();
    await ready(1);
    await page.waitForSelector('#apply');
    // Simulate storage failure during a new game and during the update.
    await page.evaluate(() => {
        window.originalSet = Storage.prototype.setItem;
        Storage.prototype.setItem = () => { throw new Error('full'); };
    });
    await page.keyboard.down('z');
    await page.waitForTimeout(300);
    await page.keyboard.up('z');
    await page.locator('#apply').tap();
    await page.getByText('Salvataggio non riuscito. Riprova.').waitFor();
    await page.evaluate(() => { Storage.prototype.setItem = window.originalSet; });
    await page.locator('#apply').tap();
    await ready(2);
    const saved = await page.evaluate(() => localStorage.getItem('gblike.save'));
    assert(saved?.startsWith('PLAY'));
    assert(await page.locator('#update').isHidden());
    // A second tab may accept the update without restarting this one.
    const other = await context.newPage();
    await other.goto(page.url());
    await other.waitForFunction(() => window.Module?.gameReady);
    version++;
    await other.evaluate(() => window.dispatchEvent(new Event('online')));
    await other.locator('#apply').click();
    await other.waitForFunction(() => document.documentElement.dataset.build === '3' && window.Module?.gameReady);
    await page.bringToFront();
    await page.waitForSelector('#apply');
    assert.equal(await page.getAttribute('html','data-build'),'2');
    await page.locator('#apply').tap();
    await ready(3);
    await context.setOffline(true);
    await page.reload();
    await ready(3);
    assert.equal(await page.evaluate(() => localStorage.getItem('gblike.save')),saved);
    console.log('OK: first install, deferred update, failed save, retry, multi-tab activation and offline restart');
}

(async () => {
    await new Promise(resolve => server.listen(0,'127.0.0.1',resolve));
    let browser;
    try {
        browser = await chromium.launch({channel:process.env.PLAY_CHANNEL,args:['--enable-unsafe-swiftshader']});
        await test(browser);
    } finally {
        if (browser) await browser.close();
        server.close();
    }
})().catch(err => {console.error(err); process.exitCode = 1;});
