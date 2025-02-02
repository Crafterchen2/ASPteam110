# Projektbericht

## Problemstellung

Im Bereich des Image Processings werden diverse Algorithmen auf Bilder angewendet. Um die Komplexität und den Rechenaufwand dieser zu reduzieren, macht es oft Sinn, Bilder erst zu Graustufen zu konvertieren.
Damit das Resultat möglichst realitätsnah ist, müssen die einzelnen Farbkomponenten unterschiedlich gewichtet werden und das Bild danach gamma korrigiert werden. Um möglichst performant zu sein, soll dieser Prozess in Assembly durchgeführt
werden.

```
Ein RGB-Bild soll in ein graustufen-Bild umgewandelt werden und anschließend Gamma korrigiert werden.
- Gewichtung der verschiedenen Farben
- Gewichtung der helligkeit
```

## Lösungsansätze

Um dies zu erreichen, muss über jedes Pixel iteriert werden, wobei jedes Pixel einzeln von RGB zu Graustufen umgerechnet wird. Hierbei wird folgende Formel verwendet, wobei $R$, $G$ und $B$ die jeweiligen Farbkomponenten des Pixels
sind. $a$, $b$, $c$ sind hierbei Koeffizienten, welche die Farben unterschiedlich gewichten, um Unterschiede verschiedener Kamerasensoren und des menschlichen Auges zu kompensieren.

```math
Q_{(x,y)}=\frac{a*R_{(x,y)}+b*G_{(x,y)}+c*B_{(x,y)}}{a+b+c}
```

Nicht nur die Farben, sondern auch die Helligkeit wird von verschiedenen Bildsensoren unterschiedlich wahrgenommen. Um dies zu kompensieren, muss das Graustufenbild nun noch gamma korrigiert werden. Dies geschieht mit folgender Formel,
wobei der Wert von $\gamma$ kontrolliert, wie stark das Bild angepasst wird.

```math
Q_{(x,y)}' = \left(\frac{Q_{(x,y)}}{255}\right)^\gamma*255
```

Um die Potenz in assembly durchführen zu können, muss sie auf die Grundrechenarten zurückgeführt werden. Dies wird im Folgenden genauer beschrieben.

### Zusammenfassung des POW Algorithmus

#### HOW TO UMWANDLUNG

Im IEEE-754 Standard wird ein Float durch einen Bruchteil zwischen 1 und 2 und einen optionalen Bitshift dieses Bruchteil dargestellt. Zuerst wird der Bruchteil in die Entprechenden Bits in der Festkommazahl kopiert und dannach die Bitshift
auf diesen Bits ausgeführt.

Zu Beginn wird die IEEE-754-Gleitkommazahl in eine 320-Bit-Festkommazahl umgewandelt. **WIE?????** Bei dieser Festkommazahl wird zwischen zwei Bits ein Komma festgelegt. Im folgenden Beispiel wird bei einer 5-Bit-Festkommazahl das Komma in
der Mitte ( zwischen dem 2. und 1. Bit ) festgelegt.

| Bit Nr. |   4   |   3   |   2   | , |    1     |    0     |
|:-------:|:-----:|:-----:|:-----:|:-:|:--------:|:--------:|
|  Wert   | $2^2$ | $2^1$ | $2^0$ | , | $2^{-1}$ | $2^{-2}$ |

Das Komma wurde hier nur für Visualisierungszwecke eingezeichnet. In der tatsächlichen Binärrepräsentation ist es natürlich nicht vorhanden. Dies wird im Folgenden noch mit zwei Beispielen verdeutlicht:

```math
6.75 = 1*(2^2) + 1*(2^1) + 0*(2^0) + 1*(2^{-1}) + 1*(2^{-2})\\
=> 11011   \\ 
\space \\
4.25 = 1*(2^2) + 0*(2^1) + 0*(2^0) + 0*(2^{-1}) + 1*(2^{-2}) \\
=> 10001
```

$a$ und $b$ sind zwei 4-Bit-Festkommazahlen, wie oben beschrieben. $b_n$ ist das Bit von b, mit dem Wert $2^n$ (z.B. $b_{-1}$ steht für das Bit an Position 1 mit dem Wert $2^{-1}$). Eine Potenz zweier Festkommazahlen lässt sich nun wie
folgt darstellen:

```math
a^b = a^{(b_2*(2^2)) \space+\space (b_1*(2^1)) \space+\space (b_0*(2^0)) \space+\space (b_{-1}*(2^{-1})) \space+\space (b_{-2}*(2^{-2}))} \\

a^b = a^{(b_2 * 2^2)} * a^{(b_1 * 2^1)} * a^{(b_0 * 2^0)} * a^{(b_{-1} * 2^{-1})} * a^{(b_{-2} * 2^{-2})}
```

Somit wurde die Potenz $a^b$ in eine Reihe von Potenzen $a^{b_n*2^n}$ aufgeteilt, welche miteinander multipliziert werden. Je nachdem, ob $b_n$ gleich 1 oder gleich 0 ist, erhalten wir somit $a^{2^n}$ oder $a^0$. Dies wird jetzt weiter
vereinfacht: $a^0 = 1$ und $a^{2^n} = (a*a)^n = (a*a)_1 * (a*a)_2 * ... * (a*a)_n$. Dadurch lässt sich eine Potenz aus zwei Festkommazahlen nur mithilfe von Grundrechenarten, welche von der CPU-Architektur unterstützt werden, berechnen.

Danach wird der Float wieder zurück in eine IEEE-754-Gleitkommazahl umgewandelt.

```
Umwandlung der Floats von IEEE 754 in Fixed Point Format (320 bit)
Nutzung der Darstellung von Zahlen in Fixed Point Format
6.75 wird dargestellt als (2^2) + (2^1) + (2^-1) + (2^-2)
wenn a,b Floats in Fixed Point Format und a_n ,dass n-the bit in a ist, dass für a^n steht:
a^b = a^((b_2 * (2^2)) + (b_1 * (2^1)) + (b_0 * (2^0)) + (b_-1 * (2^-1)) + (b_-2 * (2^-2))) = 
(a^(b_2 * (2^2))) * (a^(b_1 * (2^1))) * (a^(b_0 * (2^0))) * (a^(b_-1 * (2^-1))) * (a^(b_-2 * (2^-2)))
dadurch nur a^2, a^0, a^0.5 und float * float nötig zum Berechnen

float * float => easy 
a^2 => a * a
a^0.5 => a^2 ist implementiert => "Binary search" für die Lösung
```

## Verschiedene Gammakorrektur Implementationen

|         Version          | Mit Result caching | Benutztes POW | Sprache | Push / Pop reduktion |
|:------------------------:|:------------------:|:-------------:|:-------:|:--------------------:|
| Hauptimplementation (V0) |         JA         |     Haupt     |   ASM   |          JA          |
|            V1            |        NEIN        |     Haupt     |   ASM   |          JA          |
|            V2            |        NEIN        |     Haupt     |   ASM   |         NEIN         |
|            V3            |         JA         |      e2       |   ASM   |          JA          |
|            V4            |        NEIN        |      e2       |   ASM   |         NEIN         |
|            V5            |        NEIN        |      e2       |   ASM   |         NEIN         |
|            V6            |        NEIN        |      e2       |    C    |         NEIN         |

## Verschiedene POW Implementationen (ohne Bildbearbeitung)

|         Version          | Sprache |             Features              | 
|:------------------------:|:-------:|:---------------------------------:|
| Hauptimplementation (e1) |   ASM   | Verbesserte Multiplikation von e2 |
|            e2            |   ASM   |     Erste ASM Implementation      |
|            e3            |    C    |      Erste C Implementation       |
|            e4            |    C    |          e3 ohne malloc           |
|            e5            |    C    |   e3 mit obergrenze 0xFFFFFFFF    |
|            e6            |    C    |     <math.h> powf (Vergleich)     |

## Benchmarking

Um die Performance des Codes zu evaluieren, wurde die Zeit, die die Graustufenkonvertierung und Gammakorrektur beansprucht hat, gemessen. Es wurden mehrere Tests, mit unterschiedlich großen Bildern, durchgeführt. Somit erhält man einen
Einblick, wie skalierbar dieser Algorithmus ist.
Zudem wurden pro getesteter Auflösung vier verschiedene Bilder konvertiert und aus denen die Durchschnittszeit genommen. Dadurch ist das gemessene Ergebnis nicht nur repräsentativ für das eine getestete Bild, sondern für den allgemeinen
Fall der Konvertierung.

Die Benchmarks wurden mit folgenden Spezifikationen durchgeführt:

|       Kategorie       |        Spezifikation        |
|:---------------------:|:---------------------------:|
|          CPU          |      AMD Ryzen 5 7530U      |
|          RAM          |            16GB             |
|          OS           | Fedora Linux 40 Workstation |
|      Architektur      |           X86-64            |
|  CPU Cores / Threads  |           6 / 12            |
| Maximale CPU frequenz |           4.5GHz            |

Zudem wurde das Programm mit GCC 14.2.1 auf Fedora Linux 40 Workstation mit folgenden Argumenten kompiliert:
`-O2 -std=c17 -march=core2 -msse4 -msse4.1 -msse4.2 -lm`

```
- Verschiedene Auflösungen
- 4 verschiedene Bilder pro Auflösung
- Hier PC Specs einfügen
```

## Statements der Gruppenmitglieder
### Benjamin Decker
> Ich habe mich bei dem Projekt hauptsächlich um das Rahmenprogramm (frame.c) gekümmert und dass das Projekt den Vorgaben entspricht.

### Sebastian
> Dein Text

### Alexander
> Dein Text