import { readFileSync } from 'node:fs';
import { resolve } from 'node:path';
import { pathToFileURL } from 'node:url';
try {
  const [, , sdk, site, file] = process.argv;
  const source = readFileSync(file || new URL('./RepeaterBook-demo.c', import.meta.url), 'utf8');
  const assets = resolve(site);
  process.chdir(sdk);
  const { buildCode } = await import(pathToFileURL(resolve('tests/userbuild.mjs')));
  const app = await buildCode(source, assets);
  if (app.name !== 'REPEATERBOOK' || !app.size || app.size !== app.data.length)
    throw new Error('Unexpected module');
  console.log(app.name, app.size, 'bytes. SDK build check only.');
} catch (e) { console.error(e); process.exit(1); }
process.exit(0);
