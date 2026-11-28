const fs = require('node:fs');
const path = require('node:path');
const acorn = require('acorn');
const {root, filesUnder} = require('./repository-files.cjs');
const read = name => fs.readFileSync(path.join(root, name), 'utf8');
const appFiles = filesUnder('apps');
for (const name of appFiles.filter(name => name.endsWith('.js'))) {
    acorn.parse(read(name), {ecmaVersion: 5});
}
for (const name of [...appFiles, ...filesUnder('native'), ...filesUnder('schemas')].filter(name => name.endsWith('.json'))) {
    JSON.parse(read(name));
}
console.log('ES5 syntax and JSON checks passed');
for (const name of [...filesUnder('scripts'), ...filesUnder('tests/host')].filter(name => name.endsWith('.cjs'))) {
    acorn.parse(read(name), {ecmaVersion: 2022});
}
console.log('Host script syntax checks passed');
