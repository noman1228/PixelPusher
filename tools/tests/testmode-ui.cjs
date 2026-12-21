// Run with node tools/tests/testmode-ui.cjs. Uses the local UI verification jsdom.
const assert = require('node:assert/strict');
const fs = require('node:fs');
const path = require('node:path');
const {createRequire} = require('node:module');
const root = path.resolve(__dirname, '../..');
const localRequire = createRequire(path.join(root, '.pio/ui-verification/package.json'));
const {JSDOM} = localRequire('jsdom');
const html = fs.readFileSync(path.join(root, 'html/index.html'), 'utf8');
const source = fs.readFileSync(path.join(root, 'html/js/script.js'), 'utf8');
const dom = new JSDOM(html, {url: 'http://controller.local/', runScripts: 'outside-only', pretendToBeVisual: true});
const {window} = dom;
window.eval(fs.readFileSync(path.join(root, 'html/js/jquery-3.7.1.js'), 'utf8'));
const $ = window.jQuery;
const requests = [];
const timers = [];
let time = 100000;
window.Date.now = () => time;
window.setInterval = callback => timers.push(callback);
$.expr.pseudos.visible = element => !$(element).closest('.hidden').length;
$.ajax = options => {
    const deferred = $.Deferred();
    requests.push({options, deferred});
    return deferred.promise();
};
const state = {
    active: false, pattern: 'red', output: -1, pixel: 1, brightness: 64, interval: 250, segment: 5,
    outputs: [{id: 0, name: 'WS2811', pixels: 3}, {id: 2, name: 'RGBW', pixels: 5}], totalPixels: 8
};
function reply(overrides = {}) {
    const request = requests.shift();
    assert.ok(request, 'a request must be pending');
    Object.assign(state, overrides);
    request.deferred.resolve(JSON.parse(JSON.stringify(state)));
    return request.options;
}
function input(id, value) {
    $('#' + id).val(value).trigger('change');
}
function submit() {
    $('#testmode-form').triggerHandler('submit');
}
function poll() {
    time += 5000;
    timers[0]();
}
function fail(status, message, reason = 'error') {
    const request = requests.shift();
    assert.ok(request, 'a request must be pending');
    request.deferred.reject({status, responseJSON: message ? {error: message} : undefined}, reason);
}
window.eval(source.slice(source.indexOf('const TestModeUI = (function () {')) + '\nTestModeUI.initialize();');

assert.equal(requests.length, 1, 'load reads current controller state');
assert.equal(reply().type, 'GET');
assert.equal($('#testmode-output option').length, 3, 'every pixel output is selectable');
assert.equal($('#testmode-start').prop('disabled'), false);
assert.equal($('#testmode-banner').hasClass('hidden'), true);

input('testmode-pattern', 'pixel');
assert.equal($('#testmode-output').val(), '0', 'single LED test selects a real output');
input('testmode-output', 2);
input('testmode-pixel', 5);
assert.equal($('#testmode-pixel').attr('max'), '5');
assert.equal($('#testmode-form')[0].checkValidity(), true, 'last configured LED is valid');
submit();
assert.equal(requests.length, 1);
assert.equal(requests[0].options.type, 'POST');
assert.equal(requests[0].options.data.pixel, 5);
assert.equal(requests[0].options.data.output, 2);
reply({active: true, pattern: 'pixel', output: 2, pixel: 5});
assert.equal($('#testmode-banner').hasClass('hidden'), false);
assert.equal($('#testmode-start').text(), 'Apply Test');
assert.match($('#testmode-banner-detail').text(), /LED 5/);

input('testmode-pixel', 4);
poll();
reply();
assert.equal($('#testmode-pixel').val(), '4', 'polling preserves an unsaved draft');
input('testmode-pixel', 6);
assert.equal($('#testmode-form')[0].checkValidity(), false, 'LED past the output end is invalid');
submit();
assert.equal(requests.length, 0, 'invalid LED sends no command');
input('testmode-pixel', 0);
assert.equal($('#testmode-form')[0].checkValidity(), false, 'LED zero is invalid');
input('testmode-pixel', 1);
assert.equal($('#testmode-form')[0].checkValidity(), true, 'first LED is valid');
submit();
// Even a programmatic edit during the request must survive its reply.
input('testmode-pixel', 3);
reply({pixel: 1});
assert.equal($('#testmode-pixel').val(), '3', 'apply response preserves edits made after submission');

poll();
assert.equal(requests.length, 1);
$('.testmode-stop').first().trigger('click');
assert.equal(requests.length, 1, 'stop waits for the status request');
reply();
assert.equal(requests.length, 1, 'stop executes as soon as the pending request completes');
assert.equal(requests[0].options.data.active, false);
reply({active: false});
assert.equal($('#testmode-banner').hasClass('hidden'), true);
assert.equal($('#testmode-pixel').val(), '3', 'stop preserves the draft');

input('testmode-pattern', 'chase');
assert.equal($('#testmode-pixel').prop('disabled'), true);
assert.equal($('#testmode-segment').prop('disabled'), false);
input('testmode-interval', 50);
input('testmode-segment', 2);
submit();
assert.equal(requests[0].options.data.pattern, 'chase');
assert.equal(requests[0].options.data.segment, 2);
reply({active: true, pattern: 'chase', interval: 50, segment: 2});
poll();
fail(0, null, 'timeout');
assert.equal($('#testmode-banner').hasClass('hidden'), false, 'failed status does not imply test stopped');
assert.match($('#testmode-banner-detail').text(), /last confirmed test was active/);
assert.match($('#testmode-status').text(), /unknown/);
$('.testmode-stop').first().trigger('click');
assert.equal(requests[0].options.data.active, false, 'stop remains usable after a connection failure');
reply({active: false});
assert.equal($('#testmode-banner').hasClass('hidden'), true);

input('testmode-pattern', 'red');
assert.equal($('#testmode-interval').prop('disabled'), true);
assert.equal($('#testmode-segment').prop('disabled'), true);
input('testmode-output', -1);
submit();
assert.equal(requests[0].options.data.output, -1, 'solid color can target all outputs');
fail(409, 'Outputs are being configured.');
assert.equal($('#testmode-error').text(), 'Outputs are being configured.');
assert.equal($('#testmode-banner').hasClass('hidden'), true, 'a failed start never claims success');
poll();
reply({outputs: [], totalPixels: 0});
assert.equal($('#testmode-start').prop('disabled'), true, 'no configured pixels prevents starting');
assert.match($('#testmode-output-help').text(), /No pixel outputs/);

dom.window.close();
console.log('Test Mode GUI regressions passed: output selection, LED bounds, drafts, serialization, Start/Apply/Stop, and faults.');
