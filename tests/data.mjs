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
  assert.match(render({PL:'D023N', TSQ:'D754I'}), /14694000, 14634000, 1, 210 \}/);
  assert.match(render({PL:'D023I', TSQ:'88.5'}), /14694000, 14634000, 106, 885 \}/);
  assert.match(render({PL:'CSQ', TSQ:'OFF'}), /14694000, 14634000, 0, 0 \}/);
  assert.match(render({Frequency:'145.006250', 'Input Freq':'146.60625'}), /14500625, 14660625/);
  assert.match(render({'Input Freq':'146.94000'}), /"SIMPLEX"/);
  assert.match(render({'Input Freq':'145.33750'}), /SHIFT -1\.60250 MHZ/);
  for (const PL of ['Restricted', 'D089', 'D000', 'D023X', '88.55', '1'])
    assert.match(render({PL}), /"CHECK TONES"/);
  for (const input of ['146.340001','444.50000','150.125'])
    assert.match(render({'Input Freq':input}), /"CHECK FREQUENCIES"/);
  assert.doesNotMatch(generate({results:[first,{...first,Use:'Closed',Callsign:'OMIT'}]}), /OMIT/);
  console.log('Data and generator checks passed');
} catch (e) { console.error(e); process.exit(1); }
process.exit(0);
