# Projektbericht

## Problemstellung
Ein RGB-Bild soll in ein graustufen-Bild umgewandelt werden und anschliesend Gamma korrigiert werden.
- Gewichtung der verschiedenen Farben
- Gewichtung der helligkeit

## Lösungsansätze

iteration über jeden Pixel. Erst graustufen umwandlung und dann gammakorektur

### Zusammenfassung des POW Algorithmus
Umwandlung der Floats von IEEE 754 in Fixed Point Format (320 bit)
Nutzung der Darstellung von Zahlen in Fixed Point Format
6.75 wird dagestellt als (2^2) + (2^1) + (2^-1) + (2^-2)
Wenn a,b Floats in Fixed Point Format und a_n ,dass n-the bit in a ist, dass für a^n steht:

a^b = a^((b_2 * (2^2)) + (b_1 * (2^1)) + (b_0 * (2^0)) + (b_-1 * (2^-1)) + (b_-2 * (2^-2))) = 
(a^(b_2 * (2^2))) * (a^(b_1 * (2^1))) * (a^(b_0 * (2^0))) * (a^(b_-1 * (2^-1))) * (a^(b_-2 * (2^-2)))

dadurch nur a^2, a^0, a^0.5 und float * float nötig zum berechnen

float * float => easy 
a^2 => a * a
a^0.5 => a^2 ist implementiert => "Binary search" für die Lösung

## Verschiedene Komplett Implementationen

| Version                  | Mit Result caching | Benutzes POW     | Sprache      | Push / Pop reduktion |
|--------------------------|--------------------|------------------|--------------|----------------------|
| Hauptimplementation (V0) | JA                 | Haupt            | Nur Assembly | JA                   |
| V1                       | NEIN               | Haupt            | Nur Assembly | JA                   |
| V2                       | NEIN               | Haupt            | Nur Assembly | NEIN                 |
| V3                       | JA                 | e2               | Nur Assembly | JA                   |
| V4                       | NEIN               | e2               | Nur Assembly | NEIN                 |
| V5                       | NEIN               | e2               | Nur Assembly | NEIN                 |
| V6                       | NEIN               | e2               | Nur C        | NEIN                 |

## Verschiedene POW Implementationen (ohne Bildbearbeitung)

| Version                  | Sprache | Features                          | 
|--------------------------|---------|-----------------------------------|
| Hauptimplementation (e1) | ASM     | Verbesserte Multiplikation von e2 |
| e2                       | ASM     | Erste ASM Implementation          |
| e3                       | C       | Erste C Implementation            |
| e4                       | C       | e3 ohne malloc                    |
| e5                       | C       | e3 mit obergrene 0xFFFFFFFF       |
| e6                       | C       | <math.h> powf (Vergleich)         |

## Benchmarking
- Verschiedene Auflösungen
- 4 Verschiedene Bilder pro Auflösung
- Hier PC Specs einfügen

## Statements der Gruppenmitglieder