# Validation results — drive

- Source commit: `36fe3df`.
- Linux VST3 bundle: `MinSizeRel`; validated from `build-validation`.
- Linux DSP suite: CTest Debug and Release passed. Outputs: [Debug](ctest-linux-debug.log), [Release](ctest-linux-release.log).
- Signal sweep and CPU measurement: [Release results](engine-sweep-release.log).
- Editor opened in Linux Standalone and inspected visually: [preview](editor-preview.png).
- pluginval strictness 5: SUCCESS. Full output: [pluginval-strictness-5.log](pluginval-strictness-5.log).
- Steinberg VST3 Validator: 47 tests passed, 0 failed. Full output: [steinberg-validator.log](steinberg-validator.log).
- Windows/MSVC Release workflow passed, including CTest and artifact upload: [GitHub Actions run](https://github.com/6uilhermeTeixeira/plugin-g3x-drive/actions/runs/46190106625).

The automated host checks do not replace FL Studio session, listening, HiDPI/keyboard/accessibility, CPU and performance checks.

- Pacotes e hashes: [PACKAGE_CHECKSUMS.md](PACKAGE_CHECKSUMS.md).
