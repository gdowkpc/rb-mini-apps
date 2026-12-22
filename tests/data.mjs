import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { generate } from '../generate.mjs';
try {
  const load = file => readFileSync(new URL('../' + file, import.meta.url), 'utf8');
  const data = JSON.parse(load('demo.json'));
  assert.equal(generate(data, true), load('RepeaterBook-demo.c'));
  const first = data.results[0];
  const render = patch => generate({results:[{...first, ...patch}]});
  for (const patch of [{Use:'PRIVATE'}, {'FM Analog':'No'}, {'Operational Status':'Off-air'},
    {Callsign:'"bad"'}, {'Input Freq':null}, {PL:'12345678901234567'}])
    assert.throws(() => render(patch));
  assert.throws(() => generate({results:Array(65).fill(first)}));
  assert.match(render({Use:'Open'}), /OFFLINE COPY/);
  assert.doesNotMatch(generate({results:[first,{...first,Use:'Closed',Callsign:'OMIT'}]}), /OMIT/);
  console.log('Data and generator checks passed');
} catch (e) { console.error(e); process.exit(1); }
process.exit(0);
