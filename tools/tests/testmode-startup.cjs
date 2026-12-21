// Complete GUI startup/navigation smoke test; uses the local jsdom verification dependency.
const assert = require('node:assert/strict');
const fs = require('node:fs');
const path = require('node:path');
const {createRequire} = require('node:module');
const root = path.resolve(__dirname, '../..');
const localRequire = createRequire(path.join(root, '.pio/ui-verification/package.json'));
const {JSDOM, VirtualConsole} = localRequire('jsdom');
const html = fs.readFileSync(path.join(root, 'html/index.html'), 'utf8');
const dependencies = ['jquery-3.7.1.js', 'bootstrap.js', 'jqColorPicker.js', 'jquery.cookie.js', 'dropzone.js', 'FileSaver.js'];
const initialState = {
    active: false, pattern: 'red', output: -1, pixel: 1, brightness: 64, interval: 250, segment: 5,
    outputs: [{id: 0, name: 'WS2811', pixels: 100}], totalPixels: 100
};

async function run(hash) {
    const errors = [];
    const virtualConsole = new VirtualConsole();
    virtualConsole.on('jsdomError', error => errors.push(error.message));
    const dom = new JSDOM(html, {
        url: 'http://controller.local/' + hash, runScripts: 'outside-only',
        pretendToBeVisual: true, virtualConsole
    });
    const {window} = dom;
    window.addEventListener('error', event => errors.push(event.message));
    window.addEventListener('unhandledrejection', event => errors.push(String(event.reason)));
    window.HTMLCanvasElement.prototype.getContext = () => ({});
    window.fetch = () => { throw new Error('Unexpected network fetch during startup'); };
    window.setInterval = () => 1;
    const requests = [];
    for (const script of dependencies) {
        window.eval(fs.readFileSync(path.join(root, 'html/js', script), 'utf8'));
    }
    const $ = window.jQuery;
    $.ajax = options => {
        const deferred = $.Deferred();
        requests.push({options, deferred});
        return deferred.promise();
    };
    window.eval(fs.readFileSync(path.join(root, 'html/js/script.js'), 'utf8'));
    // Let the real jQuery ready handler and prerequisite scripts initialize.
    for (let attempt = 0; attempt < 100 && !requests.some(item => item.options.url === 'api/testmode'); attempt++) {
        await new Promise(resolve => setTimeout(resolve, 10));
        if (errors.length) break;
    }
    assert.deepEqual(errors, [], 'complete script startup must have no exceptions');
    const pending = requests.find(item => item.options.url === 'api/testmode');
    assert.ok(pending, 'existing jQuery ready handler initializes TestModeUI');
    pending.deferred.resolve(JSON.parse(JSON.stringify(initialState)));
    assert.equal($('#testmode-start').prop('disabled'), false, 'initial status enables the controls');
    if (!hash) {
        assert.equal($('#home').hasClass('hidden'), false, 'Home starts visible');
        $('ul.navbar-nav a[href="#testmode"]')[0].click();
    }
    assert.equal($('#testmode').hasClass('hidden'), false, 'navbar/hash navigation displays Test Mode');
    assert.equal($('#home').hasClass('hidden'), true, 'navigation hides Home');
    assert.equal($('ul.navbar-nav a[href="#testmode"]').parent().hasClass('active'), true, 'Test Mode nav item is active');
    // A status refresh requested by clicking the tab can be resolved before Start.
    requests.filter(item => item !== pending && item.options.url === 'api/testmode').forEach(item => {
        item.deferred.resolve(JSON.parse(JSON.stringify(initialState)));
    });
    $('#testmode-form').trigger('submit');
    const start = requests.find(item => item.options.url === 'api/testmode' && item.options.type === 'POST');
    assert.ok(start, 'Start handler is installed by normal GUI startup');
    assert.equal(start.options.data.active, true);
    start.deferred.resolve({...initialState, active: true});
    assert.equal($('#testmode-banner').hasClass('hidden'), false);
    $('ul.navbar-nav a[href="#home"]')[0].click();
    assert.equal($('#testmode').hasClass('hidden'), true, 'normal navigation can leave Test Mode');
    assert.equal($('#testmode-banner').hasClass('hidden'), false, 'active banner survives navigation');
    $('#testmode-banner .testmode-stop')[0].click();
    const stop = requests.find(item => item.options.url === 'api/testmode' && item.options.type === 'POST' && !item.options.data.active);
    assert.ok(stop, 'global banner Stop works after leaving the test tab');
    stop.deferred.resolve({...initialState, active: false});
    assert.equal($('#testmode-banner').hasClass('hidden'), true);
    await new Promise(resolve => setTimeout(resolve, 20));
    assert.deepEqual(errors, [], 'navbar and Start/Stop interactions must have no exceptions');
    dom.window.close();
}

(async () => {
    await run('');
    await run('#testmode');
    console.log('Complete GUI startup smoke passed: real prerequisite scripts, ready initialization, navbar/hash navigation, and Start/Stop across tabs.');
})().catch(error => {
    console.error(error);
    process.exitCode = 1;
});
