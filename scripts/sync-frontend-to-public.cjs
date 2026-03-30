'use strict';

const fs = require('fs');
const path = require('path');

const root = path.join(__dirname, '..');
const dist = path.join(root, 'frontend', 'dist');
const pub = path.join(root, 'backend', 'public');

if (!fs.existsSync(dist)) {
  console.error('[sync] Chybí frontend/dist — nejdřív musí proběhnout vite build.');
  process.exit(1);
}

fs.rmSync(pub, { recursive: true, force: true });
fs.mkdirSync(pub, { recursive: true });
fs.cpSync(dist, pub, { recursive: true });
console.log('[sync] frontend/dist -> backend/public');
