import { readFileSync, writeFileSync } from 'node:fs';
import { resolve } from 'node:path';
import { pathToFileURL } from 'node:url';

function field(value, max) {
  const text = String(value ?? '').trim().toUpperCase();
  if (text.length > max || !/^[A-Z0-9 .,+/()'-]*$/.test(text))
    throw new Error('Unsupported display text or length: ' + text);
  return text || '--';
}

// The firmware uses 10 Hz units. Never round an input onto a different frequency.
function frequency(value) {
  const text = String(value ?? '').trim();
  if (!/^[1-9]\d{2}(\.\d{1,6})?$/.test(text)) throw new Error('Expected MHz: ' + text);
  const [whole, fraction = ''] = text.split('.');
  const units = Number(whole + fraction.padEnd(5, '0').slice(0, 5));
  const band = units >= 14400000 && units < 14800000 ? 2 :
    units >= 42000000 && units < 45000000 ? 70 : 0;
  const exact = fraction.length <= 5 || fraction[5] === '0';
  return { label: text + ' MHZ', units, band: exact ? band : 0 };
}

function shift(delta) {
  if (!delta) return 'SIMPLEX';
  return 'SHIFT ' + (delta > 0 ? '+' : '-') + (Math.abs(delta) / 100000).toFixed(5) + ' MHZ';
}

// Open UV-5R Mini radio/tones.h uses 1-based DCS slots, including 645.
const dcs = (
  '023 025 026 031 032 036 043 047 051 053 054 065 071 072 073 ' +
  '074 114 115 116 122 125 131 132 134 143 145 152 155 156 162 ' +
  '165 172 174 205 212 223 225 226 243 244 245 246 251 252 255 ' +
  '261 263 265 266 271 274 306 311 315 325 331 332 343 346 351 ' +
  '356 364 365 371 411 412 413 423 431 432 445 446 452 454 455 ' +
  '462 464 465 466 503 506 516 523 526 532 546 565 606 612 624 ' +
  '627 631 632 645 654 662 664 703 712 723 731 732 734 743 754'
).split(' ');

function tone(text) {
  if (/^(--|OFF|CSQ|NONE|0(?:\.0+)?)$/.test(text)) return 0;
  const code = /^D([0-7]{3})([NI]?)$/.exec(text);
  if (code) {
    const index = dcs.indexOf(code[1]);
    return index < 0 ? null : index + 1 + (code[2] === 'I' ? dcs.length : 0);
  }
  if (!/^\d{2,3}(?:\.\d0*)?$/.test(text)) return null;
  const tenths = Math.round(Number(text) * 10);
  // The radio confirms exact membership in its CTCSS table before tuning.
  return tenths >= 600 && tenths <= 3000 ? tenths : null;
}

export function generate(data, demo = false) {
  const rows = data.results.filter(r => /^open$/i.test(r.Use) &&
    r['FM Analog'] === 'Yes' && r['Operational Status'] === 'On-air');
  if (!rows.length || rows.length > 64) throw new Error('Select 1 to 64 open, on-air FM entries');
  const lines = rows.map(r => {
    const rx = frequency(r.Frequency), tx = frequency(r['Input Freq']);
    const pl = field(r.PL, 16), tsq = field(r.TSQ, 16);
    const encode = tone(pl), decode = tone(tsq);
    const error = !rx.band || rx.band !== tx.band ? 'CHECK FREQUENCIES' :
      encode === null || decode === null ? 'CHECK TONES' : '';
    const values = [field(r.Callsign, 21), field(r['Nearest City'], 21),
      'OUT  ' + rx.label, 'IN   ' + tx.label, 'PL   ' + pl, 'TSQ  ' + tsq,
      error ? 'VIEW ONLY' : shift(tx.units - rx.units),
      error, rx.units, tx.units, encode ?? 0, decode ?? 0];
    return '{ ' + values.map(v => JSON.stringify(v)).join(', ') + ' },';
  });
  return readFileSync(new URL('directory.c.in', import.meta.url), 'utf8')
    .replace('/*LISTINGS*/', lines.join('\n    '))
    .replace('/*LABEL*/', demo ? 'DEMO DATA ONLY' : 'OFFLINE COPY');
}

if (process.argv[1] && import.meta.url === pathToFileURL(resolve(process.argv[1])).href) {
  try {
    const [, , output, input] = process.argv;
    if (!output) throw new Error('node generate.mjs NEW.c [export.json]');
    const demo = new URL('demo.json', import.meta.url);
    const source = generate(JSON.parse(readFileSync(input || demo, 'utf8')),
      !input || pathToFileURL(resolve(input)).href === demo.href);
    writeFileSync(output, source, { flag: 'wx' });
  } catch (e) { console.error(e.message); process.exit(1); }
  process.exit(0);
}
