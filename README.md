# RepeaterBook Mini Apps

Browse an offline repeater directory on a Baofeng UV-5R Mini running compatible [Open UV-5R Mini firmware](https://github.com/MegaTheLEGEND/Open-UV5R-Mini). Use **UP** and **DOWN** to browse, **MENU** to tune the displayed repeater, or **EXIT** to cancel.

**Prototype 0.2** compiled with the upstream SDK and passed simulated VFO, keypad and display tests. Physical radio testing is pending. Use the updated generator to rebuild older directories.

## Tune a repeater

MENU switches the selected side to the FM VFO and closes the directory. If you opened it from the firmware menu, press EXIT to return to the main screen. The app never keys PTT or writes a memory channel. Firmware may save the new VFO settings. Power, FM bandwidth and receive-only restrictions stay under firmware control. Start with the normal analog VFO if you use a separate digital mode app.

| Listing | Handheld setting |
| --- | --- |
| OUT | Receive frequency |
| IN | Transmit frequency. The signed shift is IN minus OUT. Equal frequencies clear the shift. |
| PL | Transmit tone |
| TSQ | Receive tone squelch |

An empty tone, OFF, CSQ, NONE or zero clears that tone. Use a standard CTCSS frequency in Hz or a DCS code such as D023, D023N or D023I (inverted). Unsupported tones are never rounded to a different tone. Both frequencies must be in the same supported range (144 to below 148 MHz or 420 to below 450 MHz) and exact to 10 Hz. Unsupported pairs or tones remain viewable. The app shows a warning and leaves the VFO alone. Regional transmit locks remain in effect.

### Bench check without transmitting

On a compatible test radio, record the original A and B settings. Browse and cancel first. Then select each fictional listing in turn and check the active VFO against this table. Leave PTT untouched. Confirm the other side and stored channels are unchanged.

| Entry | RX MHz | Shift MHz | TX tone | RX tone |
| --- | --- | --- | --- | --- |
| DEMO 1 | 146.940 | −0.600 | 100.0 Hz | Off |
| DEMO 2 | 444.500 | +5.000 | D023N | D023N |
| DEMO 3 | 147.120 | +0.600 | Off | Off |

## License and data rights

The [software license](LICENSE.md) combines MIT terms with the Commons Clause v1.0 and a required credit to RepeaterBook Mini Apps. You may use, modify and share the software subject to those conditions. The Commons Clause restricts selling it as defined in the license.

**RepeaterBook data is excluded.** Only fictional sample records are included here. The software license gives you no API access or permission to bundle or redistribute live or exported records, including in generated C files and binaries. Follow the [RepeaterBook data use terms](https://www.repeaterbook.com/wiki/doku.php?id=data_use) and your separate permissions.

The app uses the [Open UV-5R Mini](https://github.com/MegaTheLEGEND/Open-UV5R-Mini) SDK. Retain the [upstream notices](THIRD_PARTY_NOTICES.md) when distributing builds containing SDK code.

## Try the demo without a radio

1. Open [RepeaterBook-demo.c](RepeaterBook-demo.c) and copy its contents.
2. Paste the code into the upstream [Make an app editor](https://megathelegend.github.io/Open-UV5R-Mini/remote.html#make).
3. Choose **Build** to compile without installing. The three listings are fictional.

Factory firmware cannot run this app. Installing an app writes flash. Before considering a firmware change, record the original hardware version, firmware version and boot suffix. Check the [variant notes](https://github.com/MegaTheLEGEND/Open-UV5R-Mini#readme) and confirm a recovery plan for that exact radio.

## Generate a directory

With Node.js 24, run the following from the repository root. Use a new output filename each time.

```sh
node generate.mjs sample.c
node generate.mjs local.c export.json
```

The first command uses [demo.json](demo.json). Use the second command only with a local export you have permission to bundle offline. The generator preserves the order of open, on-air FM entries. It accepts 1–64 matching records and rejects unsupported characters, overlong fields and malformed frequency values. OUT and IN refer to the repeater. Two dashes indicate a missing value.

**Keep real exports and generated source private.** Each listing is embedded in the generated C file. Use fictional data in issues and pull requests.

## Run the tests

```sh
node tests/data.mjs
cc -std=c11 -Wall -Wextra -Werror -Itests tests/keys.c -o keys-test
./keys-test
```

On Windows, run the Node test and use a Visual Studio developer prompt for the C test.

```bat
cl /nologo /std:c11 /W4 /WX /Itests tests\keys.c
keys.exe
```

The C test simulates VFO changes, screen output and key presses, including a busy radio and a rejected tune. It cannot verify physical display timing or RF behavior.

For an optional SDK check, use an [upstream source checkout](https://github.com/MegaTheLEGEND/Open-UV5R-Mini/tree/66aade58744e7b35c5bf09799dd537afd798bcf5) and a site directory containing the upstream toolchain files [llvm.wasm.gz](https://megathelegend.github.io/Open-UV5R-Mini/toolchain/llvm.wasm.gz), [clang-include.json](https://megathelegend.github.io/Open-UV5R-Mini/toolchain/clang-include.json) and [libclang_rt.builtins.a](https://megathelegend.github.io/Open-UV5R-Mini/toolchain/libclang_rt.builtins.a) under `toolchain/`.

```sh
node check-sdk.mjs /path/to/Open-UV5R-Mini /path/to/site
```

This compiles and checks the module in memory. The demo linked at 1,404 bytes with the referenced SDK.
