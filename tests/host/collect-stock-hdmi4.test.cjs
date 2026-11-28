const assert = require('node:assert/strict');
const {test} = require('node:test');
const {Readable} = require('node:stream');
const {spawnSync} = require('node:child_process');
const {correlate, replay} = require('../../scripts/collect-stock-hdmi4.cjs');
const {classify} = require('../../scripts/hdmi2-scaler-evidence.cjs');

const parent = 'test-port4/A+=', child = 'test-child/A+=';
const select = (port, id) => 'luna://com.webos.service.extinputs.hdmi/switchExternalInput ' +
    JSON.stringify({portId: port, pipelineId: id});
const register = (uid, id, context = 'avc.proxy') => context + ' initialize ' +
    JSON.stringify({uid, tid: '17', msg: 'succeed registerPipeline. ' + id});
const acquire = (id, resource) => 'umediaserver[17]: ACQUIRE_REQUEST {} connectionId: ' + id +
    '. resources: ' + JSON.stringify([{resource, qty: 1}]);
const source = [
    select(2, 'test-port2'), select(4, parent), register('test-port2', 'other-child'),
    acquire('other-child', 'MAIN_SCALER'), register(parent, 'audio-child'), register(parent, child),
    acquire('audio-child', 'ADEC'), acquire(child, 'SUB_SCALER'), acquire(child, 'MAIN_SCALER')
];

async function run(lines) {
    const data = Buffer.from(lines.join('\r\n') + '\r\n');
    const report = await replay(Readable.from([data.subarray(0, 45), data.subarray(45)]));
    return {report, summary: correlate(report)};
}

test('an unfinished UTF-8 log row cannot certify a first scaler request', async () => {
    const complete = Buffer.from(source.join('\n') + '\n');
    const unfinished = Buffer.from([0xe2, 0x82]);
    const report = await replay(Readable.from([complete, unfinished]));
    assert.equal(report.lines, source.length);
    assert.equal(report.partialLine, true);
    assert.equal(correlate(report).reason, 'capture_incomplete');
});

test('the private proxy pair joins the selected HDMI backend to its first retained video scaler', async () => {
    const {report, summary} = await run(source);
    const registration = report.events.find(e => e.line === 6 && e.kind === 'proxy_registration');
    assert.equal(registration.uid, parent);
    assert.equal(registration.childId, child);
    assert.deepEqual(summary, {status: 'first_retained_request', port: 4, firstScaler: 'SUB_SCALER',
        switchLine: 2, registrationLine: 6, requestLine: 8});
    const cli = spawnSync(process.execPath, [require.resolve('../../scripts/collect-stock-hdmi4.cjs'), '--replay'],
        {input: source.join('\n') + '\n', encoding: 'utf8'});
    assert.equal(cli.status, 0, cli.stderr);
    assert.deepEqual(JSON.parse(cli.stdout), summary);
    assert.equal(cli.stderr, '');
    const hdmi2Only = await run([select(2, parent), register(parent, child), acquire(child, 'SUB_SCALER')]);
    assert.equal(hdmi2Only.summary.reason, 'hdmi4_binding_unproven');
    const maxUid = 'a'.repeat(38);
    const maxChild = 'test/' + 'c'.repeat(187);
    const mainFirst = await run([select(4, maxUid), register(maxUid, maxChild),
        acquire(maxChild, 'MAIN_SCALER'), acquire(maxChild, 'SUB_SCALER')]);
    assert.equal(mainFirst.summary.firstScaler, 'MAIN_SCALER');
    const retained = mainFirst.report.events.find(e => e.kind === 'proxy_registration');
    assert.equal(retained.uid, maxUid);
    assert.equal(retained.childId, maxChild);
});

test('the stock switch and HDMI output can independently identify the same pipeline', async () => {
    const lines = [...source];
    lines[1] = 'switchExternalInput ' + JSON.stringify({portId: 4, pipelineId: parent});
    assert.equal((await run(lines)).summary.status, 'unknown');
    const descriptor = JSON.stringify({source: 'HDMI', sourcePort: 3, context: parent, sink: 'MAIN'});
    assert.equal((await run([...lines, 'unrelated ' + descriptor])).summary.status, 'unknown');
    lines.push('videooutput ' + descriptor);
    assert.equal((await run(lines)).summary.firstScaler, 'SUB_SCALER');
});

test('a complete synthetic trace corroborates the private pair against independent opening and owner records', async () => {
    const serverLine = 'umediaserver[17]: connection_id=' + child + ', type = avconnector, service_name=test-service';
    const {report, summary} = await run([...source.slice(0, 5), serverLine, ...source.slice(5)]);
    const proxy = report.events.find(e => e.kind === 'proxy_registration' && e.line === summary.registrationLine);
    const server = report.events.find(e => e.kind === 'media_registration' && e.connection === proxy.connection);
    assert(server.line < proxy.line);
    const registration = {kind: 'register', pipelineId: proxy.uid, childId: proxy.childId, connectionType: server.connectionType};
    const owner = {kind: 'associate', ownerPipelineId: parent, childId: child, accepted: true};
    const request = line => ({kind: 'acquire', source: 'media-server', eventId: 'ACQUIRE_REQUEST',
        message: line.slice(line.indexOf('connectionId:'))});
    const events = [
        {kind: 'open', logicalId: 'test-logical', disposition: 'fresh'},
        {kind: 'bind', logicalId: 'test-logical', serviceId: parent, port: 4},
        {kind: 'element_open', serviceId: parent, pipelineId: parent, firstParentId: parent, disposition: 'fresh'},
        request(source[3]), registration, owner, ...source.slice(6).map(request)
    ];
    const record = {version: 1, targetPort: 4, coverage: {continuous: true, startedBeforeOpen: true, requestStreamComplete: true}, events};
    assert.deepEqual(classify(record), {status: 'first_request_observed', port: 4, firstScaler: summary.firstScaler,
        associationOrder: 'before_request'});
    assert.equal(classify({...record, targetPort: 2}).reason, 'hdmi2_binding_unproven');
    assert.equal(classify({...record, events: events.filter(e => e !== owner)}).reason, 'owner_association_unproven');
    assert.equal(classify({...record, coverage: {...record.coverage, requestStreamComplete: false}}).reason,
        'capture_incomplete');
});

test('missing, mislabelled, truncated, reused or ambiguous identities leave attribution unknown', async () => {
    const log = (row, ...more) => [select(4, parent), row, ...more, acquire(child, 'MAIN_SCALER')];
    const longId = 'p'.repeat(39);
    for (const rows of [
        log(register(parent, child).replace('"uid"', '"SESSION_ID"')),
        log(register(parent, child, 'avc.audio')),
        log(register(parent + 'X', child)),
        log(register(parent, child), register('different-parent', child)),
        log(register(parent, child), register(parent, 'sibling'), acquire('sibling', 'SUB_SCALER')),
        log(register(parent, child), select(1, parent)),
        log(register(parent, child), 'connectionId: ' + child +
            '. acquireComplete response: state=true, resources = MAIN_SCALER'),
        [select(4, longId + 'X'), register(longId, child), acquire(child, 'SUB_SCALER')],
        [select(4, longId), register(longId, child), acquire(child, 'SUB_SCALER')],
        [select(4, parent), acquire(child, 'SUB_SCALER'), register(parent, child), acquire(child, 'MAIN_SCALER')],
        log(register(parent, child), 'umediaserver[17]: ACQUIRE_REQUEST {} incomplete')
    ]) assert.equal((await run(rows)).summary.status, 'unknown');
    const {report} = await run(source);
    for (const gap of [{partialLine: true}, {stopReason: 'truncated'}, {projectionOverflow: true}])
        assert.equal(correlate({...report, ...gap}).reason, 'capture_incomplete');
});
