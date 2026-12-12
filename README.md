# xDev-WTUI

A **C** library for building a Text User Interface in its own window or in a
terminal, also over SSH, with an xBase-style API and UTF-8 text.

## Supported drivers
- [x] gtansi
- [x] gtglfw
- [X] gtsdl3
- [x] gtwvt
- [X] gtxwc

## Platforms
- [x] Windows
- [x] Linux
- [x] macOS

## Building

The driver is selected automatically based on the platform:

| Driver | Windows | Linux | macOS | SSH | Sources |
|--------|:-------:|:-----:|:-----:|:---:|---------|
| gtansi | `√`     | `√`   | `√`   | `√` | `src/*.c` + `src/gtansi/*.c` |
| gtglfw | `√`     | `√`   | `√`   |     | `src/*.c` + `src/gtglfw/*.c` |
| gtsdl3 | `√`     | `√`   | `√`   |     | `src/*.c` + `src/gtsdl3/*.c` |
| gtwvt  | `√`     |       |       |     | `src/*.c` + `src/gtwvt/*.c`  |
| gtxwc  |         | `√`   | `√`   | `ssh -X` | `src/*.c` + `src/gtxwc/*.c` |

With every driver the library also builds `src/ctwin/*.c`, the windows of WOpen().

Without GT the Makefile takes gtwvt on Windows, gtxwc on Linux and gtansi on macOS:

```sh
make
make install
make -C example
```

To select a driver, pass it to make, the programs of example need the same driver as the library:

```sh
make GT=gtansi
make GT=gtansi install
make -C example GT=gtansi
```

An example of building on Linux:

```sh
make GT=gtansi
make install GT=gtansi PREFIX="$HOME/.local"
make -C example GT=gtansi
```

## Design notes

The library brings the xBase API to C as it is, so some choices differ from usual C libraries:

- **Names without a prefix.** The functions keep their xBase names: `QOut()`, `Len()`, `Alert()`,
  `SetCursor()`. A name that collides with the system gets the prefix `Os`: `OsTrim()` is `Trim()`,
  `OsTime()` is `Time()`. Names such as `RadioButto` keep the short names of xBase.
- **`T`, `F`, `IIF()` and `NIL`.** `xBool` has the values `T` and `F` for `.T.` and `.F.`. `IIF()` works as in
  xBase and evaluates only one branch. `NIL` marks an omitted number argument.
- **Results in a buffer of the function.** A function that returns text returns its own buffer, valid
  until the next call of the same function, like a temporary value in xBase. Copy it to keep it.
  The library is single-threaded: call it from one thread, the thread of the screen.
- **Out of memory.** The library ends the program with `exit( 1 )`, as the xBase runtime does.

## Documentation

[xDev-WTUI Documentation](https://xdev-language.github.io/xDev-WTUI/)

## A bit of history

The xBase family goes back to JPLDIS, written at the Jet Propulsion Laboratory
around the turn of the 1970s. In 1978 C. Wayne Ratliff wrote Vulcan for CP/M
based on it, which became dBASE, and later Clipper and the other languages of
the family. For more, see [dBASE on Wikipedia](https://en.wikipedia.org/wiki/DBase).

xDev-WTUI brings that familiar xBase API `QOut()`, `SetColor()`, `TBrowse`,
`Get` to C, so code and habits from that world carry over.

## License

GPL-3.0 (LICENSE) with a linking exception (LICENSE-EXCEPTION).
