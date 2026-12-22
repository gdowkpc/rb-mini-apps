import { readFileSync, writeFileSync } from 'node:fs';
import { resolve } from 'node:path';
import { pathToFileURL } from 'node:url';

function field(value, max) {
  const text = String(value ?? '').trim().toUpperCase();
  if (text.length > max || !/^[A-Z0-9 .,+/()'-]*$/.test(text))
    throw new Error('Unsupported display text or length: ' + text);
  return text || '--';
}

function mhz(value) {
  const text = String(value ?? '').trim();
  if (!/^[1-9]\d{2}(\.\d{1,6})?$/.test(text)) throw new Error('Expected MHz: ' + text);
  return text + ' MHZ';
}

export function generate(data, demo = false) {
  const rows = data.results.filter(r => /^open$/i.test(r.Use) &&
    r['FM Analog'] === 'Yes' && r['Operational Status'] === 'On-air');
  if (!rows.length || rows.length > 64) throw new Error('Select 1 to 64 open, on-air FM entries');
  const lines = rows.map(r => {
    const values = [field(r.Callsign, 21), field(r['Nearest City'], 21),
      'OUT  ' + mhz(r.Frequency), 'IN   ' + mhz(r['Input Freq']),
      'PL   ' + field(r.PL, 16), 'TSQ  ' + field(r.TSQ, 16)];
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
