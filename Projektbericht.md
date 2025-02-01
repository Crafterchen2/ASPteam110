# Projektbericht

## Problemstellung
Ein RGB-Bild soll in ein graustufen-Bild umgewandelt werden und anschliesend Gamma korrigiert werden.
- Gewichtung der verschiedenen Farben
- Gewichtung der helligkeit

## Lösungsansätze

iteration über jeden Pixel. Erst graustufen umwandlung und dann gammakorektur

| Version                  | Mit Result caching | Verbessertes POW | Sprache      | Push / Pop reduktion |
|--------------------------|--------------------|------------------|--------------|----------------------|
| Hauptimplementation (V0) | JA                 | JA               | Nur Assembly | JA                   |
| V1                       | NEIN               | JA               | Nur Assembly | JA                   |
| V2                       | NEIN               | JA               | Nur Assembly | NEIN                 |
| V3                       | JA                 | NEIN             | Nur Assembly | JA                   |
| V4                       | NEIN               | NEIN             | Nur Assembly | NEIN                 |
| V5                       | NEIN               | NEIN             | Nur Assembly | NEIN                 |
| V6                       | NEIN               | NEIN             | Nur C        | NEIN                 |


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

## Verschiedene Implementationen
- Hauptimplementation: Caching der Werte der Exponentialfunktion, Optimierung der Multiplikation in der Exponentialfunktion
- V1: Reduced Pushes and Pops in Pixel Loop, Optimierung der Multiplikation in der Exponentialfunktion
- V2: Optimierung der Multiplikation in der Exponentialfunktion
- V3: Caching der Werte der Exponentialfunktion
- V4: Reduced Pushes and Pops in Pixel Loop
- V5: None
- V6: Naive C

## Benchmarking
- Verschiedene Auflösungen
- 4 Verschiedene Bilder pro Auflösung
- Hier PC Specs einfügen

## Statements der Gruppenmitglieder