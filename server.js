const http = require('http');
const { spawn, execSync } = require('child_process');
const fs = require('fs');
const path = require('path');
const os = require('os');

const isWin = os.platform() === 'win32';
const cppSrc = 'Task2.cpp';
const exeOut = isWin ? 'Task2.exe' : './Task2';
const compCmd = `g++ -o ${isWin ? 'Task2.exe' : 'Task2'} ${cppSrc} -std=c++17`;

console.log('\n========================================');
console.log('  DSA Assignment 2 - Q2 Text Editor');
console.log('  Stack/String + Node.js Server');
console.log('========================================');
console.log('\n[1] Compiling C++ Task2...');

try {
    execSync(compCmd, { stdio: 'inherit' });
    console.log('[✓] Compiled successfully!\n');
} catch (e) {
    console.error('[✗] Compilation failed! Make sure g++ is installed.');
    process.exit(1);
}

let cpp = null;
let buffer = '';
let collectors = [];

function startCpp() {
    if (cpp) { try { cpp.kill(); } catch(e) {} }
    buffer = '';
    collectors = [];

    cpp = spawn(exeOut, [], {
        stdio: ['pipe', 'pipe', 'pipe'],
        cwd: __dirname
    });

    cpp.stdout.on('data', data => {
        buffer += data.toString();
        const lines = buffer.split('\n');
        buffer = lines.pop();
        for (const line of lines) {
            if (collectors.length > 0) {
                const cb = collectors.shift();
                cb(line.trim());
            }
        }
    });

    cpp.stderr.on('data', d => console.error('[C++]', d.toString()));
    cpp.on('close', code => {
        console.log('[C++ exited]', code);
        cpp = null;
    });
}

function sendCmd(inputs) {
    return new Promise((resolve) => {
        const results = [];
        let i = 0;

        function next() {
            if (i >= inputs.length) {
                setTimeout(() => resolve(results.join('\n')), 300);
                return;
            }
            const input = inputs[i++];
            collectors.push((line) => {
                results.push(line);
                next();
            });
            cpp.stdin.write(input + '\n');
        }
        next();
    });
}

startCpp();

const server = http.createServer(async (req, res) => {
    res.setHeader('Access-Control-Allow-Origin', '*');
    res.setHeader('Access-Control-Allow-Methods', 'GET, POST, OPTIONS');
    res.setHeader('Access-Control-Allow-Headers', 'Content-Type');

    if (req.method === 'OPTIONS') { res.writeHead(200); res.end(); return; }

    if (req.method === 'GET' && req.url === '/') {
        const html = fs.readFileSync(path.join(__dirname, 'index.html'), 'utf8');
        res.writeHead(200, { 'Content-Type': 'text/html' });
        res.end(html);
        return;
    }

    if (req.url.startsWith('/api')) {
        res.setHeader('Content-Type', 'application/json');
        let body = '';
        req.on('data', c => body += c);
        req.on('end', async () => {
            try {
                const d = body ? JSON.parse(body) : {};
                let result = '';

                if (!cpp) startCpp();

                if (req.url === '/api/newfile') {
                    result = await sendCmd(['1']);
                }
                else if (req.url === '/api/typetext') {
                    result = await sendCmd(['2', d.text || '']);
                }
                else if (req.url === '/api/display') {
                    result = await sendCmd(['3']);
                }
                else if (req.url === '/api/save') {
                    result = await sendCmd(['4', d.filename || 'file.txt']);
                }
                else if (req.url === '/api/saveas') {
                    result = await sendCmd(['5', d.filename || 'file.txt']);
                }
                else if (req.url === '/api/open') {
                    result = await sendCmd(['6', d.filename || 'file.txt']);
                }
                else if (req.url === '/api/close') {
                    result = await sendCmd(['7']);
                }
                else if (req.url === '/api/delete') {
                    result = await sendCmd(['8']);
                }
                else if (req.url === '/api/find') {
                    result = await sendCmd(['9', d.word || '']);
                }
                else if (req.url === '/api/replace') {
                    result = await sendCmd(['10', d.oldword || '', d.newword || '']);
                }
                else if (req.url === '/api/color') {
                    result = await sendCmd(['11', d.choice || '1']);
                }
                else if (req.url === '/api/font') {
                    result = await sendCmd(['12', d.choice || '1']);
                }
                else if (req.url === '/api/size') {
                    result = await sendCmd(['13', d.size || '12']);
                }
                else if (req.url === '/api/selectall') {
                    result = await sendCmd(['14']);
                }
                else if (req.url === '/api/wordwrap') {
                    result = await sendCmd(['15']);
                }
                else if (req.url === '/api/restart') {
                    startCpp();
                    result = 'Editor Restarted';
                }
                else {
                    res.writeHead(404); res.end('{}'); return;
                }

                res.writeHead(200);
                res.end(JSON.stringify({ status: 'ok', msg: result }));
            } catch (e) {
                res.writeHead(500);
                res.end(JSON.stringify({ status: 'error', msg: e.message }));
            }
        });
        return;
    }

    res.writeHead(404); res.end('Not found');
});

const PORT = 3001;
server.listen(PORT, () => {
    console.log(`[2] Server running at: http://localhost:${PORT}`);
    console.log('\n  Open your browser and go to:');
    console.log(`  >>> http://localhost:${PORT} <<<`);
    console.log('\n  Press Ctrl+C to stop.\n');
    try {
        const open = isWin ? 'start' : (os.platform() === 'darwin' ? 'open' : 'xdg-open');
        execSync(`${open} http://localhost:${PORT}`);
    } catch(e) {}
});