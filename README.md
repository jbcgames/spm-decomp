# spm-decomp

[![decomp.fun](https://img.shields.io/endpoint?url=https://decomp.fun/v1/badge/jbcgames/spm-decomp.json)](https://decomp.fun/jbcgames/spm-decomp/)
![EU1 Code](https://img.shields.io/badge/EU1_Code-28.24%25-brightgreen)
![EU1 Functions](https://img.shields.io/badge/EU1_Functions-33.44%25-green)
![EU1 Fuzzy](https://img.shields.io/badge/EU1_Fuzzy-43.87%25-blue)
![EU1 Data](https://img.shields.io/badge/EU1_Data-3.39%25-orange)
[![Discord Badge]][discord]

[Discord Badge]: https://img.shields.io/discord/727908905392275526?color=%237289DA&logo=discord&logoColor=%23FFFFFF
[discord]: https://discord.gg/ndrxwcyCum

Matching decompilation of **Super Paper Mario** (Wii), focused on **PAL Revision 1 (`EU1` / `R8PP01`)**.

## Progress (`EU1` — `build/EU1/report.json`)

| Metric | Progress |
| :--- | :--- |
| **Matched Code** | `1,002,448 / 3,550,036 B` (**28.24%**) |
| **Matched Functions** | `3,416 / 10,216` (**33.44%**) |
| **Complete Units** | `75 / 2,123` (`261,968 B`) |
| **Matched Data** | `157,069 / 4,636,761 B` (**3.39%**) |
| **Fuzzy Match** | **43.87%** |

See also https://github.com/SeekyCt/spm-docs for additional documentation.

## Dependency Setup

### Windows

On Windows, it's **highly recommended** to use native tooling. WSL or msys2 are **not** required.  
When running under WSL, objdiff is unable to get filesystem notifications for automatic rebuilds.

- Install [Python](https://www.python.org/downloads/) and add it to `%PATH%`.
  - Also available from the [Windows Store](https://apps.microsoft.com/store/detail/python-311/9NRWMJP3717K).
- Download [ninja](https://github.com/ninja-build/ninja/releases) and add it to `%PATH%`.
  - Quick install via pip: `pip install ninja`

### macOS

- Install [ninja](https://github.com/ninja-build/ninja/wiki/Pre-built-Ninja-packages):

  ```sh
  brew install ninja
  ```

[wibo](https://github.com/decompals/wibo), a minimal 32-bit Windows binary wrapper, will be automatically downloaded and used.

### Linux

- Install [ninja](https://github.com/ninja-build/ninja/wiki/Pre-built-Ninja-packages).

[wibo](https://github.com/decompals/wibo), a minimal 32-bit Windows binary wrapper, will be automatically downloaded and used.

## Building

- Copy your game's disc image to the subfolder of `orig` for your version:
  - `EU1`: PAL revision 1 (`R8PP01`, primary target)
  - `EU0`: PAL revision 0
  - `JP0`: NTSC-J revision 0
  - `KR0`: NTSC-K revision 0
  - Supported formats: ISO (GCM), RVZ, WIA, WBFS, CISO, NFS, GCZ, TGC
  - After the initial build, the disc image can be deleted to save space.
- Run `python configure.py --version EU1`
- Run `ninja` (or `ninja build/EU1/report.json` to generate the objdiff progress report)

## Contributing
See [CONTRIBUTING.md](CONTRIBUTING.md)

## Modding

In its current state, the repo isn't really ready for direct editing, but functions can be copied into [REL mods](https://github.com/SeekyCt/spm-rel-loader) and edited there, and the documentation is still useful.

## Credits
- SeekyCt and contributors to the original [spm-decomp](https://github.com/SeekyCt/spm-decomp) setup
- PistonMiner, Zephiles, Jdaster64, Jasper, NWPlayer123, Malleo, SolidifiedGaming and Diagamma for their TTYD documentation
- All contributors to the [PM64 decomp](https://github.com/ethteck/papermario)
- All contributors to [asm-differ](https://github.com/simonlindholm/asm-differ)
- All contributors to [decomp-toolkit](https://github.com/encounter/decomp-toolkit) and [dtk-template](https://github.com/encounter/dtk-template/)

## EU1 Progress Treemap

- **Exact code (100%):** `1,002,448 / 3,550,036 B` (**28.24%**)
- **Matched functions:** `3,416 / 10,216` (**33.44%**)
- **Fuzzy match:** **43.87%**

![EU1 Progress Treemap](docs/eu1_progress_treemap.png)
