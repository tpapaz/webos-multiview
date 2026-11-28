const path = require('node:path');
const {performance} = require('node:perf_hooks');
const {StringDecoder} = require('node:string_decoder');
const {parseAcquire, identifier, scaler} = require('./hdmi2-scaler-evidence.cjs');
const {reserveCapture} = require('./hdmi-element-capture.cjs');

const targetPort = 4;
const file = '/var/log/messages';
const maximum = 4 * 1024 * 1024, windowMs = 39000;
// Parse the emitting context before its JSON. A quoted diagnostic from another
// component can contain the same words inside its message.
const proxyHeader = /^(?:[^{}"\r\n]*\s)?avc\.proxy\s+initialize\s+(.*)$/;
const backendSwitch = /^(?:[^{}"\r\n]*\s)?(?:luna:\/\/)?com\.webos\.service\.extinputs\.hdmi(?:\/|\s+)switchExternalInput\s+(\{.*\})\s*$/;
const outputHeader = /^(?:[^{}"\r\n]*\s)?(?:videooutputd?(?:\[\d+\])?:?|(?:luna:\/\/)?com\.webos\.service\.videooutput\/connect)\s+[^{}"\r\n]*\{/;
const mediaRequest = /^(?:[^{}"\r\n]*\s)?(?:umediaserver(?:\[\d+\])?:?|uMediaserver\.cpp)\s+[^{}"\r\n]*?\bACQUIRE_REQUEST\b\s+(.*)$/;

function fields(json) {
    try { return JSON.parse(json); } catch { return null; }
}

// Reports the first request in the supplied stream. The separate evidence
// checker requires independent opening, ownership and coverage observations.
function correlate(report) {
    const unknown = reason => ({status: 'unknown', reason});
    if (report.projectionOverflow || report.stopReason || report.partialLine) return unknown('capture_incomplete');
    const {events} = report;
    const switches = events.filter(e => e.kind === 'input_switch');
    const targets = switches.filter(e => e.port === targetPort && e.pipeline &&
        (e.backend || events.some(d => d.kind === 'hdmi_descriptor' && d.fromOutput && d.context === e.pipeline)));
    const binding = targets[0];
    if (!binding || targets.some(e => e.pipeline !== binding.pipeline) ||
        switches.some(e => e.port !== targetPort && e.pipeline === binding.pipeline))
        return unknown('hdmi4_binding_unproven');
    const registrations = events.filter(e => e.kind === 'proxy_registration');
    if (registrations.some(e => !e.childId || !e.uid)) return unknown('incomplete_proxy_registration');
    const children = registrations.filter(e => e.pipeline === binding.pipeline);
    if (!children.length || children.some(e => e.line <= targets.at(-1).line || e.uid.length >= 39 ||
        registrations.filter(other => other.childId === e.childId).length !== 1))
        return unknown('proxy_identity_unproven');
    const requests = events.filter(e => e.kind === 'media_acquire_request');
    if (requests.some(e => !e.requestJsonParsed)) return unknown('unreadable_acquire_request');
    const candidates = children.filter(e => requests.some(r => r.connection === e.connection && r.resources.some(scaler)));
    if (candidates.length !== 1) return unknown('video_child_unproven');
    const child = candidates[0];
    const owned = requests.filter(e => e.connection === child.connection);
    if (owned.some(e => e.line <= child.line)) return unknown('identity_order_conflict');
    const first = owned.find(e => e.resources.some(scaler));
    if (events.some(e => e.kind === 'acquire_response' && e.connection === child.connection &&
        e.line < first.line && e.resources.some(scaler))) return unknown('earlier_scaler_response');
    const scalers = first.resources.filter(scaler);
    if (scalers.length !== 1 || !['MAIN_SCALER', 'SUB_SCALER'].includes(scalers[0]))
        return unknown('ambiguous_first_scaler');
    return {status: 'first_retained_request', port: targetPort, firstScaler: scalers[0],
        switchLine: binding.line, registrationLine: child.line, requestLine: first.line};
}

function projector() {
    const aliases = new Map(), counts = {}, events = [], overflowKinds = new Set();
    let lines = 0, overflow = false;
    const id = value => {
        if (!value) return undefined;
        if (!aliases.has(value)) {
            if (aliases.size >= 1024) {overflow=true;return undefined;}
            aliases.set(value, aliases.size+1);
        }
        return aliases.get(value);
    };
    function emit(kind, fields) {
        counts[kind]=(counts[kind]||0)+1;
        if(counts[kind]>128){overflowKinds.add(kind);return;}
        events.push({line:lines,kind,...fields});
    }
    const ids = /[A-Za-z0-9_.:+=/-]{1,192}/.source;
    const ownerField = new RegExp('"ownerConnectionId"\\s*:\\s*"('+ids+')"');
    const connField = new RegExp('"connectionId"\\s*:\\s*"('+ids+')"');
    const pipelineField = new RegExp('"(?:broadcastid|broadcastId|pipelineId)"\\s*:\\s*"('+ids+')"','i');
    const contextField = new RegExp('"context"\\s*:\\s*"('+ids+')"');
    const uidField = new RegExp('"SESSION_ID"\\s*:\\s*"('+ids+')"');
    const registerField = new RegExp('connection_id=('+ids+'), type = ([A-Za-z0-9_-]{1,32}), service_name=('+ids+')');
    const proxyField = new RegExp('Create AVProxy\\(appId: [^,]*, windowId: [^,]*, pipelineId: ('+ids+'), pipelinetype: [^,)]{1,60}\\)');
    const resultField = new RegExp('connectionId: ('+ids+')\\. acquireComplete response: state=(true|false), resources = ');
    const logResource = /\b(?:MAIN_SCALER|SUB_SCALER|GP_SCALER|SECONDARY_SCALER|HDMI_INPUT|VHDMIRX|OVERLAY_VIDEO|SUB0|MAIN)\b/g;
    function add(line) {
        if (Buffer.byteLength(line) > 32768) throw Error('line_bound');
        line = line.replace(/\r$/, '');
        lines++;
        const media = /\buMediaserver\.cpp\b|\bumediaserver(?:\[\d+\])?\b/.test(line);
        const request = mediaRequest.exec(line);
        if (request) {
            const message = request[1].replace(/^\{[^{}]*\}\s+/, '').trimEnd();
            const parsed = parseAcquire({source: 'media-server', eventId: 'ACQUIRE_REQUEST', message});
            emit('media_acquire_request', {connection: id(parsed?.childId), resources: [...new Set(parsed?.names)],
                requestJsonParsed: Boolean(parsed)});
        } else if (/\bACQUIRE_REQUEST\b/.test(line) && /WAITING: acquire resources/.test(line)) {
            emit('client_acquire_hint',{session:id(uidField.exec(line)?.[1]),resources:[...new Set(line.match(logResource)||[])]});
        } else if (media && /\bACQUIRE_REQUEST\b/.test(line)) {
            emit('media_acquire_request', {requestJsonParsed: false});
        }
        const reg=registerField.exec(line);
        if(reg&&media) emit('media_registration',{connection:id(reg[1]),connectionType:reg[2]==='avconnector'?'avconnector':'other',service:id(reg[3]),session:id(uidField.exec(line)?.[1])});
        const proxyRow = proxyHeader.exec(line);
        if (proxyRow && line.includes('succeed registerPipeline')) {
            const payload = fields(proxyRow[1]);
            const childId = typeof payload?.msg === 'string'
                ? /^succeed registerPipeline\. (.+)$/.exec(payload.msg)?.[1] : undefined;
            const uid = payload?.uid;
            emit('proxy_registration', {uid: identifier(uid) ? uid : undefined,
                childId: identifier(childId) ? childId : undefined,
                pipeline: identifier(uid) ? id(uid) : undefined, connection: identifier(childId) ? id(childId) : undefined});
        }
        const proxy=proxyField.exec(line);
        if(proxy) emit('proxy_creation',{pipeline:id(proxy[1]),stockHdmiApp:/com\.webos\.app\.hdmi\b/.test(line),session:id(uidField.exec(line)?.[1])});
        if(/setOwnerPipeline|ownerConnectionId|SET_OWNER_PIPELINE|OWNER_(?:PIPELINE|ASSOCIATION)/i.test(line)) {
            emit('owner_hint',{child:id(connField.exec(line)?.[1]),owner:id(ownerField.exec(line)?.[1]),
                session:id(uidField.exec(line)?.[1]),replyPresent:/"returnValue"\s*:\s*(?:true|false)/.test(line),
                returnValue:/"returnValue"\s*:\s*true/.test(line)?true:/"returnValue"\s*:\s*false/.test(line)?false:undefined});
        }
        const eventPort=/"(?:portId|portid|port|sourcePort)"\s*:\s*([1-5])\b/i.exec(line);
        if(eventPort && /switchExternalInput|switch external input/i.test(line)) {
            const port = Number(eventPort[1]), pipelineId = pipelineField.exec(line)?.[1];
            const switchRow = backendSwitch.exec(line);
            const payload = switchRow && fields(switchRow[1]);
            emit('input_switch',{port, pipeline:id(pipelineId), session:id(uidField.exec(line)?.[1]),
                backend: Boolean(payload && payload.portId === port && payload.pipelineId === pipelineId)});
        }
        const result=resultField.exec(line);
        if(result) emit('acquire_response',{connection:id(result[1]),success:result[2]==='true',resources:[...new Set(line.match(logResource)||[])]});
        if(/"source"\s*:\s*"HDMI"/i.test(line) && eventPort && (contextField.test(line)||pipelineField.test(line))) {
            emit('hdmi_descriptor',{port:Number(eventPort[1]),fromOutput:outputHeader.test(line),
                context:id(contextField.exec(line)?.[1]),pipeline:id(pipelineField.exec(line)?.[1]),
                sink:/"sink"\s*:\s*"(?:MAIN|SUB0)"/.exec(line)?.[0]?.includes('SUB0')?'SUB0':/"sink"\s*:\s*"MAIN"/.test(line)?'MAIN':undefined});
        }
    }
    return {add,report:()=>({lines,counts,events,projectionOverflow:overflow||overflowKinds.size>0,overflowKinds:[...overflowKinds]})};
}

// Live capture can start in the middle of a line. Replay starts at byte zero.
function logLines(add) {
    const decoder = new StringDecoder('utf8');
    let tail = '', skipPrefix = false;
    return {
        skipInitialFragment() { skipPrefix = true; },
        write(chunk) {
            const rows = (tail + decoder.write(chunk)).split('\n');
            tail = rows.pop();
            if (Buffer.byteLength(tail) > 32768) throw Error('line_bound');
            for (const line of rows) {
                if (skipPrefix) skipPrefix = false;
                else add(line);
            }
        },
        end() { return Boolean(tail + decoder.end()); }
    };
}

async function collect(connection, signal) {
    const {client} = connection;
    const outer = performance.now()+49000, p = projector();
    let sftp, handle, bytes = 0, reads = 0, closed = false, ended = false, connecting = true, lost = false;
    let releaseConfirmed = false, closeNotified = () => {}, stopReason = null, ready = false, partialLine = false;
    const lines = logLines(p.add);
    client.on('error', () => { lost = true; if (connecting) closeNotified(Error('connection_failed')); });
    client.once('close', () => { closed = true; if (connecting) closeNotified(Error('connection_closed')); });
    const operation = (label, invoke) => new Promise((resolve,reject) => {
        const t = setTimeout(()=>reject(Error(label+'_timeout')), Math.max(1, Math.min(3000, outer-performance.now())));
        invoke((e,v) => {clearTimeout(t); e ? reject(Error(label+'_failed')) : resolve(v);});
    });
    const call = (m,...args) => operation(m,cb=>sftp[m](...args,cb));
    const regular = x=>x.isFile() && Number.isSafeInteger(x.size) && x.size>=0;
    const poll = async position => {
        const st = await call('fstat',handle);
        if (!regular(st) || st.size < position) throw Error('truncated');
        if (st.size - position + bytes > maximum) throw Error('size_cap');
        const buf = Buffer.alloc(32768);
        while (position < st.size) {
            if (++reads > 384 || lost || performance.now() >= outer-3000) throw Error('read_bound');
            const n = await call('read',handle,buf,0,Math.min(buf.length,st.size-position),position);
            if (!Number.isSafeInteger(n) || n <= 0 || n > Math.min(buf.length,st.size-position)) throw Error('short_read');
            position += n; bytes += n;
            lines.write(buf.subarray(0,n));
        }
        return position;
    };
    const cancel = () => { lost = true; client.destroy(); };
    signal.addEventListener('abort', cancel, {once: true});
    try {
        if (signal.aborted) throw Error('cancelled');
        await operation('connect',cb=>{closeNotified = cb; client.once('ready',()=>cb()); connection.start();});
        connecting = false;
        if (!connection.hostKeyVerified()) throw Error('host_pin');
        sftp = await operation('sftp',cb=>client.sftp(cb));
        sftp.on('error',()=>{lost = true;});
        sftp.once('close',()=>{ended = true;});
        const before = await call('lstat',file);
        if (!regular(before)) throw Error('not_regular');
        handle = await call('open',file,'r');
        const cursor = await call('fstat',handle);
        if (!regular(cursor) || cursor.mode!==before.mode || cursor.uid!==before.uid || cursor.gid!==before.gid ||
            cursor.size < before.size) throw Error('cursor_changed');
        if (cursor.size) {
            const anchor = Buffer.alloc(1);
            if (await call('read',handle,anchor,0,1,cursor.size-1) !== 1) throw Error('cursor_anchor');
            if (anchor[0] !== 10) lines.skipInitialFragment();
        }
        let offset = cursor.size;
        const stop = Math.min(performance.now()+windowMs,outer-4500);
        if (stop-performance.now()<34000) throw Error('setup_budget');
        ready=true;
        console.log('CAPTURE_READY');
        while (performance.now() < stop) {
            if (closed || ended || lost) throw Error('connection_lost');
            offset = await poll(offset);
            await new Promise(r=>setTimeout(r,400));
        }
        offset = await poll(offset);
        const atPath = await call('lstat',file);
        if (!regular(atPath) || atPath.mode!==cursor.mode || atPath.uid!==cursor.uid || atPath.gid!==cursor.gid ||
            atPath.size < offset) throw Error('path_changed');
        partialLine = lines.end();
    } catch (e) {
        stopReason = signal.aborted ? 'cancelled' : e.message;
    } finally {
        signal.removeEventListener('abort', cancel);
        if (handle !== undefined && !lost && !closed) {
            try { await operation('close', cb=>sftp.close(handle,cb)); releaseConfirmed = true; }
            catch { stopReason ||= 'file_close_unconfirmed'; }
        }
        try {
            if (sftp && !ended) sftp.end();
            if (!closed) client.end();
            const end = Math.min(outer,performance.now()+2000);
            while ((!closed || (sftp && !ended)) && performance.now()<end) await new Promise(r=>setTimeout(r,35));
        } catch { stopReason ||= 'shutdown_error'; }
        if (!closed || (sftp && !ended)) { client.destroy(); stopReason ||= 'closure_unconfirmed'; }
    }
    return {scope:'stock_home_assistant_switch_only',targetPort,ready,stopReason,bytes,reads,
        fileHandleClosed:releaseConfirmed,sftpClosed:ended,sshClosed:closed,partialLine,
        source:'single_open_log_handle',...p.report()};
}

async function replay(stream) {
    const p = projector();
    const lines = logLines(p.add);
    let bytes = 0;
    for await (const chunk of stream) {
        bytes += chunk.length;
        if (bytes > maximum) throw Error('size_cap');
        lines.write(chunk);
    }
    return {...p.report(), partialLine: lines.end()};
}

async function main(args) {
    if (args.length === 1 && args[0] === '--replay') {
        const summary = correlate(await replay(process.stdin));
        console.log(JSON.stringify(summary));
        if (summary.status === 'unknown') process.exitCode = 1;
        return;
    }
    if (args.length !== 3 || args[0] !== '--capture-owner-switch' || args[1] !== '--device' || !args[2])
        throw Error('scope');
    const {savedConnection} = require('./resource-client-connection.cjs');
    const connection = savedConnection({alias: args[2]});
    const name = 'c1-stock-hdmi4-' + new Date().toISOString().replace(/[:-]/g, '');
    const sink = reserveCapture(path.resolve(__dirname, '../build/phase-2', name));
    const controller = new AbortController();
    const cancel = () => controller.abort();
    process.once('SIGINT', cancel);
    process.once('SIGTERM', cancel);
    try {
        const report = await collect(connection, controller.signal);
        const summary = correlate(report);
        sink.complete({...report, summary});
        console.log(JSON.stringify({receipt: name + '/inventory.json', ...summary}));
        if (summary.status === 'unknown') process.exitCode = 1;
    } finally {
        process.removeListener('SIGINT', cancel);
        process.removeListener('SIGTERM', cancel);
    }
}

if (require.main === module) main(process.argv.slice(2)).catch(() => {
    console.error('HDMI 4 collection or replay could not complete.');
    process.exitCode = 1;
});

module.exports = {replay, correlate};
