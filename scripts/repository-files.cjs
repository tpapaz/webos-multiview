const fs = require('node:fs');
const path = require('node:path');

const root = path.resolve(__dirname, '..');

// Return repository-relative paths in the same form on Windows and Linux.
function filesUnder(directory) {
    const files = [];
    for (const entry of fs.readdirSync(path.join(root, directory), {withFileTypes: true})) {
        const name = path.posix.join(directory, entry.name);
        if (entry.isDirectory()) files.push(...filesUnder(name));
        else if (entry.isFile()) files.push(name);
    }
    return files;
}

module.exports = {root, filesUnder};
