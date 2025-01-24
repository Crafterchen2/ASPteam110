# Plan (No)
1. loop durch data, replace WS -> NULL-Byte
2. cast -> ppmFile
#  Neuer Plan
* Wrapper readNextByte(): Ließt bytes, überspringt comments (nur header)
