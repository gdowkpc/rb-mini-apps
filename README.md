# RepeaterBook Mini Apps

Browse an offline repeater directory on a Baofeng UV-5R Mini running compatible [Open UV-5R Mini firmware](https://github.com/MegaTheLEGEND/Open-UV5R-Mini). Use **UP** and **DOWN** to browse and **EXIT** to close the directory.

**Prototype 0.1** compiled with the upstream SDK and passed simulated keypad and display tests. Physical radio testing is pending. The app only displays information. It does not tune the radio, program channels, transmit or fetch live data.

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

The C test simulates screen output and key presses. It does not measure physical display timing.

For an optional SDK check, use an [upstream source checkout](https://github.com/MegaTheLEGEND/Open-UV5R-Mini/tree/66aade58744e7b35c5bf09799dd537afd798bcf5) and a site directory containing the upstream toolchain files [llvm.wasm.gz](https://megathelegend.github.io/Open-UV5R-Mini/toolchain/llvm.wasm.gz), [clang-include.json](https://megathelegend.github.io/Open-UV5R-Mini/toolchain/clang-include.json) and [libclang_rt.builtins.a](https://megathelegend.github.io/Open-UV5R-Mini/toolchain/libclang_rt.builtins.a) under `toolchain/`.

```sh
node check-sdk.mjs /path/to/Open-UV5R-Mini /path/to/site
```

This compiles and checks the module in memory. The demo linked at 964 bytes with the referenced SDK.
