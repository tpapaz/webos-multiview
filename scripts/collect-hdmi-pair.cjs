// C1 only. Record paired RAM counters without selecting or opening either input.
const fs = require('node:fs');
const path = require('node:path');
const {createHash} = require('node:crypto');
const {once} = require('node:events');
const {setTimeout: delay} = require('node:timers/promises');
const {parsePairSample, decodePairActivity} = require('./hdmi-receiver-decoder.cjs');

function sampleCommand() {
    const awk = fs.readFileSync(path.join(__dirname, 'c1-hdmi-pair-activity.awk'), 'utf8').replace(/\r\n/g, '\n');
    if (createHash('sha256').update(awk).digest('hex') !==
        'bf34500f2c45e247163fbec855c8a96e241b823e20751e14e4987f9f2c4e71cf') throw Error('unverified filter');
    return 'set -- /proc/lg/hdmi20/port3/isr /proc/lg/hdmi20/port0/isr\n' +
        'for d in /proc/lg /proc/lg/hdmi20 /proc/lg/hdmi20/port3 /proc/lg/hdmi20/port0; do ' +
        'test -d "$d" && test ! -L "$d" || exit 2; done\n' +
        'for f in "$@"; do test -f "$f" && test ! -L "$f" && test -r "$f" || exit 3; done\n' +
        "exec timeout -t 4 awk '" + awk + "' \"$@\"";
}

async function sample(client, command, stop) {
    const signal = AbortSignal.any([stop, AbortSignal.timeout(4000)]);
    return new Promise((resolve, reject) => {
        signal.addEventListener('abort', () => reject(Error('stopped')), {once: true});
        client.exec(command, (err, channel) => {
            if (signal.aborted) return channel?.destroy();
            if (err) return reject(err);
            let text = '';
            const fail = () => reject(Error('invalid channel data'));
            channel.on('error', fail);
            channel.stderr.on('error', fail);
            channel.stderr.on('data', fail);
            channel.on('data', chunk => {
                if (text.length + chunk.length > 64) return fail();
                text += chunk.toString('latin1');
            });
            Promise.all([once(channel, 'end', {signal}), once(channel.stderr, 'end', {signal}),
                once(channel, 'close', {signal})]).then(([, , [code, exitSignal]]) => {
                if (code !== 0 || exitSignal || !text.endsWith('\n')) return fail();
                resolve(text);
            }, fail);
        });
    });
}

async function collect(connection, signal) {
    const command = sampleCommand();
    const {client} = connection;
    const start = performance.now();
    const failed = new AbortController();
    const stop = AbortSignal.any([signal, failed.signal, AbortSignal.timeout(16000)]);
    let closed = false, closing = false;
    const closure = new Promise(resolve => client.once('close', () => {
        closed = true;
        if (!closing) failed.abort();
        resolve();
    }));
    client.on('error', () => failed.abort());
    const samples = [];
    let complete = false;
    try {
        stop.throwIfAborted();
        await new Promise((resolve, reject) => {
            stop.addEventListener('abort', () => reject(Error('stopped')), {once: true});
            client.once('ready', resolve);
            connection.start();
        });
        if (!connection.hostKeyVerified()) throw Error('pin');
        for (let i = 0; i < 3; i++) {
            if (i) await delay(1000, null, {signal: stop});
            stop.throwIfAborted();
            const line = await sample(client, command, stop);
            const counts = parsePairSample(line);
            samples.push({atMs: Math.round(performance.now() - start), counts});
        }
        stop.throwIfAborted();
        closing = true;
        client.end();
        complete = true;
    } catch {
        if (!closed) client.destroy();
    }
    const grace = Math.max(0, Math.min(1000, 17000 - (performance.now() - start)));
    if (!closed) {
        let timer;
        await Promise.race([closure, new Promise(resolve => { timer = setTimeout(resolve, grace); })]);
        clearTimeout(timer);
        if (!closed) {
            client.destroy();
            return {status: 'incomplete', transportClosed: false};
        }
    }
    if (!complete || stop.aborted || performance.now() - start >= 17000)
        return {status: 'incomplete', transportClosed: closed};
    return {status: decodePairActivity(samples.map(s => s.counts)), transportClosed: true, samples};
}

async function main(args) {
    if (args.length !== 3 || args[0] !== '--both-sending' || args[1] !== '--device' || !args[2])
        throw Error('scope');
    const name = 'c1-pair-' + new Date().toISOString().replace(/[:-]/g, '');
    const sink = require('./hdmi-element-capture.cjs').reserveCapture(path.resolve(__dirname, '../build/phase-2', name));
    const connection = require('./resource-client-connection.cjs').savedConnection({alias: args[2]});
    const stop = new AbortController();
    const cancel = () => stop.abort();
    process.once('SIGINT', cancel);
    process.once('SIGTERM', cancel);
    try {
        const receipt = await collect(connection, stop.signal);
        sink.complete(receipt);
        console.log(JSON.stringify({status: receipt.status, receipt: name + '/inventory.json'}));
        if (receipt.status === 'incomplete') process.exitCode = 1;
    } finally {
        process.removeListener('SIGINT', cancel);
        process.removeListener('SIGTERM', cancel);
    }
}

if (require.main === module) main(process.argv.slice(2)).catch(() => {
    console.error('Paired HDMI observation refused or local save failed.');
    process.exitCode = 1;
});
module.exports = {collect};
