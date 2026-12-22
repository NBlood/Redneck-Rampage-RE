# Redneck-Rampage-RE
Redneck Rampage/Redneck Rampage Rides Again source code reconstruction by nukeykt. Originally was made as subproject of Rednukem port.

Watcom 10.5 is required to build.

With the right tools, this codebase can be used to reproduce the executables of the original releases:

|             Game            | Executable |  Bytes  |                             SHA-256                              |  CRC-32  |
|-----------------------------|------------|---------|------------------------------------------------------------------|----------|
|       Redneck Rampage       | **RR.EXE** | 1172333 | 7e0f81e15ef479c21d7b06681139800a6acbc28115f86b8048f4938c67ec76a0 | 455de2cd |
| Redneck Rampage Rides Again | **RA.EXE** | 1403731 | 30b3da1234e3b773ec7c50ed2ce828856806272ec7070539e82b6a50a756051c | 307521c0 |

For an exact match, first delete any `.obj` files left by an earlier build in the main source folder, as both games use the same names. Keep the ones in `enginera`. Then:

- **RR.EXE**: put the source in `C:\RAMPAGE\SHARE\com\src` and run `wmake` there with the Windows version of the tools (`BINNT`). The debug info stores this path, and the DOS version writes it in upper case.
- **RA.EXE**: run `wmake rrra=1`, then `wstrip redneck.exe`, and rename it to `RA.EXE`.

Special thanks to NY00123 and Hendricks266.
