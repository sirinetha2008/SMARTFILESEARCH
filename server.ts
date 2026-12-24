import 'dotenv/config';
import express, { type Request, type Response } from 'express';
import http from 'http';
import fs from 'fs';
import path from 'path';
import { spawn, type ChildProcess } from 'child_process';
import { fileURLToPath } from 'url';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);

const PORT = Number(process.env.PORT || 3000);
const CPP_HOST = '127.0.0.1';
const CPP_PORT = Number(process.env.SMARTINDEX_PORT || 8080);
const BACKEND_DIR = path.resolve(__dirname, 'backend');
const DATA_DIR = path.resolve(BACKEND_DIR, 'data');
const CPP_BIN = path.resolve(BACKEND_DIR, 'smartindex_server');

let cppProcess: ChildProcess | null = null;
let isShuttingDown = false;

function waitForCppServer(timeoutMs = 10000): Promise<boolean> {
  const deadline = Date.now() + timeoutMs;
  return new Promise((resolve) => {
    const attempt = () => {
      const req = http.get(
        { hostname: CPP_HOST, port: CPP_PORT, path: '/api/health', timeout: 1000 },
        (res) => {
          res.resume();
          resolve(res.statusCode === 200);
        }
      );
      req.on('error', () => {
        if (Date.now() > deadline) {
          resolve(false);
        } else {
          setTimeout(attempt, 200);
        }
      });
      req.on('timeout', () => {
        req.destroy();
        if (Date.now() > deadline) {
          resolve(false);
        } else {
          setTimeout(attempt, 200);
        }
      });
    };
    attempt();
  });
}

async function compileCppIfNeeded(): Promise<boolean> {
  if (fs.existsSync(CPP_BIN)) return true;
  console.log('[SmartIndex] Compiling C++17 backend binary...');
  return new Promise((resolve) => {
    const proc = spawn('make', ['-C', BACKEND_DIR, '-j4', 'server'], {
      stdio: 'inherit',
    });
    proc.on('close', (code) => {
      resolve(code === 0 && fs.existsSync(CPP_BIN));
    });
    proc.on('error', () => resolve(false));
  });
}

async function ensureCppBackendRunning(): Promise<void> {
  const alreadyUp = await waitForCppServer(800);
  if (alreadyUp) {
    console.log(`[SmartIndex] Connected to running C++17 backend on ${CPP_HOST}:${CPP_PORT}`);
    return;
  }

  const built = await compileCppIfNeeded();
  if (!built) {
    console.error('[SmartIndex] ERROR: Could not build backend/smartindex_server.');
    return;
  }

  fs.mkdirSync(DATA_DIR, { recursive: true });
  console.log(`[SmartIndex] Starting C++17 backend (${CPP_BIN}) on port ${CPP_PORT}...`);
  cppProcess = spawn(CPP_BIN, ['--port', String(CPP_PORT), '--data', DATA_DIR], {
    cwd: BACKEND_DIR,
    stdio: ['ignore', 'pipe', 'pipe'],
  });

  cppProcess.stdout?.on('data', (chunk) => {
    process.stdout.write(`[C++17] ${chunk.toString()}`);
  });
  cppProcess.stderr?.on('data', (chunk) => {
    process.stderr.write(`[C++17] ${chunk.toString()}`);
  });
  cppProcess.on('exit', (code) => {
    cppProcess = null;
    if (!isShuttingDown) {
      console.error(`[SmartIndex] C++17 backend exited with code ${code}`);
    }
  });

  const ready = await waitForCppServer(10000);
  if (!ready) {
    console.error('[SmartIndex] C++17 backend did not respond in time.');
  }
}

function cleanupChild() {
  isShuttingDown = true;
  if (cppProcess && !cppProcess.killed) {
    cppProcess.kill('SIGTERM');
    cppProcess = null;
  }
}

process.on('SIGINT', () => {
  cleanupChild();
  process.exit(0);
});
process.on('SIGTERM', () => {
  cleanupChild();
  process.exit(0);
});
process.on('exit', cleanupChild);

async function startServer() {
  await ensureCppBackendRunning();

  const app = express();
  app.disable('x-powered-by');
  app.use(express.json({ limit: '2mb' }));

  // Real project source export (tar.gz containing C++ backend, docs, and frontend sources)
  app.get('/api/project/export', (_req: Request, res: Response) => {
    const items = ['backend', 'docs', 'src', 'README.md', 'package.json', 'index.html', 'tsconfig.json', 'vite.config.ts']
      .filter((item) => fs.existsSync(path.resolve(__dirname, item)));

    if (items.length === 0) {
      res.status(404).json({ success: false, message: 'Project files not found.' });
      return;
    }

    res.setHeader('Content-Type', 'application/gzip');
    res.setHeader('Content-Disposition', 'attachment; filename="SmartIndex-Group10-CPP17.tar.gz"');
    res.setHeader('X-Content-Type-Options', 'nosniff');

    const tar = spawn('tar', [
      '-czf',
      '-',
      '--exclude=backend/smartindex_server',
      '--exclude=backend/test_hashing',
      '--exclude=backend/test_avl',
      '--exclude=backend/test_bst',
      '--exclude=backend/test_history',
      '--exclude=backend/test_integration',
      '--exclude=backend/data/*.tmp',
      ...items,
    ], { cwd: __dirname });

    tar.stdout.pipe(res);
    tar.stderr.on('data', (err) => {
      console.error('[Export tar]', err.toString());
    });
    tar.on('error', () => {
      if (!res.headersSent) {
        res.status(500).json({ success: false, message: 'Failed to stream project archive.' });
      }
    });
  });

  // Expose live C++ unit test results runner endpoint
  app.get('/api/project/tests', (_req: Request, res: Response) => {
    const testBins = [
      { member: 'Member 1', module: 'Hashing & Exact Search', file: 'test_hashing' },
      { member: 'Member 2', module: 'AVL Tree & Smart Search', file: 'test_avl' },
      { member: 'Member 3', module: 'BST & Ordered Management', file: 'test_bst' },
      { member: 'Member 4', module: 'Linked List, History & Storage', file: 'test_history' },
      { member: 'Member 5', module: 'Full Integration & Persistence', file: 'test_integration' },
    ];

    const runOne = (binName: string): Promise<{ passed: boolean; output: string; durationMs: number }> => {
      const binPath = path.resolve(BACKEND_DIR, binName);
      if (!fs.existsSync(binPath)) {
        return Promise.resolve({ passed: false, output: 'Binary not compiled', durationMs: 0 });
      }
      const t0 = performance.now();
      return new Promise((resolve) => {
        const proc = spawn(binPath, [], { cwd: BACKEND_DIR });
        let out = '';
        proc.stdout.on('data', (d) => (out += d.toString()));
        proc.stderr.on('data', (d) => (out += d.toString()));
        proc.on('close', (code) => {
          resolve({
            passed: code === 0,
            output: out.trim(),
            durationMs: Number((performance.now() - t0).toFixed(2)),
          });
        });
        proc.on('error', () => resolve({ passed: false, output: 'Execution failed', durationMs: 0 }));
      });
    };

    Promise.all(testBins.map(async (t) => ({ ...t, ...(await runOne(t.file)) })))
      .then((results) => {
        res.json({
          success: true,
          message: 'Executed all C++17 unit test binaries.',
          data: {
            allPassed: results.every((r) => r.passed),
            results,
          },
        });
      })
      .catch(() => {
        res.status(500).json({ success: false, message: 'Failed to run C++ test suite.' });
      });
  });

  // Transparent HTTP reverse proxy for all remaining /api/* requests -> C++17 native server
  app.use('/api', (req: Request, res: Response) => {
    const bodyStr =
      req.method === 'POST' || req.method === 'PUT' || req.method === 'PATCH'
        ? JSON.stringify(req.body ?? {})
        : '';

    const headers: http.OutgoingHttpHeaders = {
      'Content-Type': 'application/json',
    };
    if (bodyStr) {
      headers['Content-Length'] = Buffer.byteLength(bodyStr);
    }

    const proxyReq = http.request(
      {
        hostname: CPP_HOST,
        port: CPP_PORT,
        path: '/api' + req.url,
        method: req.method,
        headers,
        timeout: 10000,
      },
      (proxyRes) => {
        res.status(proxyRes.statusCode || 500);
        res.setHeader('Content-Type', 'application/json; charset=utf-8');
        res.setHeader('X-Powered-By-Engine', 'SmartIndex-CPP17');
        res.setHeader('X-Content-Type-Options', 'nosniff');
        proxyRes.pipe(res);
      }
    );

    proxyReq.on('error', () => {
      if (!res.headersSent) {
        res.status(503).json({
          success: false,
          message: 'SmartIndex C++17 backend is starting or unavailable. Please retry in a moment.',
        });
      }
    });

    proxyReq.on('timeout', () => {
      proxyReq.destroy();
      if (!res.headersSent) {
        res.status(504).json({ success: false, message: 'C++17 backend request timed out.' });
      }
    });

    if (bodyStr) proxyReq.write(bodyStr);
    proxyReq.end();
  });

  // Serve Vite dev middleware in development, static dist/ in production
  const isProd = process.env.NODE_ENV === 'production';
  if (!isProd) {
    const { createServer: createViteServer } = await import('vite');
    const vite = await createViteServer({
      server: { middlewareMode: true },
      appType: 'spa',
    });
    app.use(vite.middlewares);
  } else {
    const distDir = path.resolve(__dirname, 'dist');
    app.use(express.static(distDir));
    app.use((req: Request, res: Response) => {
      if (req.path.startsWith('/api')) {
        res.status(404).json({ success: false, message: 'Not found' });
        return;
      }
      res.sendFile(path.resolve(distDir, 'index.html'));
    });
  }

  app.listen(PORT, '0.0.0.0', () => {
    console.log(`[SmartIndex] Web server ready at http://0.0.0.0:${PORT} -> proxying /api/* to C++17 on ${CPP_HOST}:${CPP_PORT}`);
  });
}

startServer();
