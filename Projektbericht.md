# Projektbericht

## Problemstellung

Im Bereich des Image Processings werden diverse Algorithmen auf Bilder angewendet. Um die Komplexität und den Rechenaufwand dieser zu reduzieren, macht es oft Sinn, Bilder erst zu Graustufen zu konvertieren.
Damit das Resultat möglichst realitätsnah ist, müssen die einzelnen Farbkomponenten unterschiedlich gewichtet werden und das Bild danach gamma korrigiert werden. Um möglichst performant zu sein, soll dieser Prozess in Assembly durchgeführt
werden.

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

#### Zusammenfassung des POW Algorithmus

Zu Beginn wird die IEEE-754-Gleitkommazahl in eine 320-Bit-Festkommazahl umgewandelt. Es folgt ein Beispiel, wie so eine Festkommazahl implementiert ist (Komman nur zur Visualisierung):

| Bit Nr. |   4   |   3   |   2   | , |    1     |    0     |
|:-------:|:-----:|:-----:|:-----:|:-:|:--------:|:--------:|
|  Wert   | $2^2$ | $2^1$ | $2^0$ | , | $2^{-1}$ | $2^{-2}$ |

```math
6.75 = 1*(2^2) + 1*(2^1) + 0*(2^0) + 1*(2^{-1}) + 1*(2^{-2})\\
=> 11011
```
$a$ und $b$ sind zwei 5-Bit-Festkommazahlen, wie oben beschrieben. $b_n$ ist das Bit von b, mit dem Wert $2^n$. Eine Potenz zweier Festkommazahlen lässt sich nun wie folgt darstellen:

```math
a^b = a^{(b_2*(2^2)) \space+\space (b_1*(2^1)) \space+\space (b_0*(2^0)) \space+\space (b_{-1}*(2^{-1})) \space+\space (b_{-2}*(2^{-2}))} \\

a^b = a^{(b_2 * 2^2)} * a^{(b_1 * 2^1)} * a^{(b_0 * 2^0)} * a^{(b_{-1} * 2^{-1})} * a^{(b_{-2} * 2^{-2})}
```

Somit wurde die Potenz $a^b$ in eine Reihe von Potenzen $a^{b_n*2^n}$ aufgeteilt, welche miteinander multipliziert werden. Je nachdem, ob $b_n$ gleich 1 oder gleich 0 ist, erhalten wir somit $a^{2^n}$ oder $a^0$. Dies wird jetzt weiter
vereinfacht: $a^0 = 1$ und $a^{2^n} = a^{2_1 \space*\space 2_2 \space*\space ... \space* \space2_n} = ((a^{2_1})^{...})^{2_n} = ((a*a)^{...})^{2_n}. \space a*a$ ist mit den Grundrechenarten berechenbar. Sei dieses Ergebnis $a_1$. Dadurch ergibt sich $((a_1^{2_2})^{...})^{2_n} = a_n.$ Dadurch lässt sich eine Potenz aus zwei Festkommazahlen nur mithilfe von Grundrechenarten, welche von der CPU-Architektur unterstützt werden, berechnen.

Danach wird der Float wieder zurück in eine IEEE-754-Gleitkommazahl umgewandelt.

## Verschiedene Gammakorrektur Implementationen

Result Caching: Das Ergebniss der Exponentialfunktion wird gecached.
POW Optimierung: Überspringen vom einzelnen Bit Check gegen Null, falls alle 64-Bits Null sind
Push / Pop Reduktion: Optimierte Stack Benutzung in der Pixel Iteration Schleife
SIMD: Für die Graustufenberechnung werden SIMD Instructions verwendet

|         Version          |   Result Caching   | POW Optimierung | Sprache | Push / Pop Reduktion | SIMD |
|:------------------------:|:------------------:|:---------------:|:-------:|:--------------------:|:----:|
| Hauptimplementation (V0) |         JA         |       JA        |   ASM   |          JA          |  JA  |
|            V1            |         JA         |       JA        |   ASM   |          JA          | NEIN |
|            V2            |        NEIN        |       JA        |   ASM   |          JA          | NEIN |
|            V3            |        NEIN        |       JA        |   ASM   |         NEIN         | NEIN |
|            V4            |         JA         |      NEIN       |   ASM   |          JA          | NEIN |
|            V5            |        NEIN        |      NEIN       |   ASM   |          JA          | NEIN |
|            V6            |        NEIN        |      NEIN       |   ASM   |         NEIN         | NEIN |
|            V7            |        NEIN        |      ----       |    C    |         NEIN         | NEIN |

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
|  CPU Cores / Threads  |           6 / 12            |
| Maximale CPU frequenz |           4.5GHz            |

Zudem wurde das Programm mit GCC 14.2.1 auf Fedora Linux 40 Workstation mit folgenden Argumenten kompiliert:
`-O2 -std=c17 -march=core2 -msse4 -msse4.1 -msse4.2 -lm`

Durchschnitliche Laufzeit pro Pixel in ns
|         Version          |    256 Pixel   |    1024 Pixel  |    4096 Pixel  |   16384 Pixel  |   65536 Pixel  |  262144 Pixel  | 2073600 Pixel  | 8294400 Pixel  |
|:------------------------:|:--------------:|:--------------:|:--------------:|:--------------:|:--------------:|:--------------:|:--------------:|:--------------:|
| Hauptimplementation (V0) |       176      |      241       |      62,9      |      22,8      |      8,3       |      4,6       |      2,5       |      2,3       |
|            V1            |       173      |      241       |      62,0      |      22,8      |      8,0       |      4,4       |      2,5       |      2,3       |
|            V2            |      1212      |      957       |      644       |      568       |      531       |      541       |      523       |      518       |
|            V3            |      1208      |      940       |      637       |      570       |      534       |      544       |      526       |      521       |
|            V4            |      178       |      237       |      621       |      22,9      |      8,0       |      4,3       |      2,5       |      2,3       |
|            V5            |      1874      |     1305       |      937       |      868       |      834       |      844       |      829       |      827       |
|            V6            |      1820      |     1276       |      936       |      873       |      836       |      846       |      831       |      830       |
|            V7            |      60,2      |      39,4      |      33,5      |      31,1      |      22,2      |      15,9      |      14,4      |      13,9      |

# INESERT BENCHMARK RESULTS

## Zusammenfassung

Die Implementierung in ASM ist nicht hinreichend schneller als das, was der C-Compiler bereits liefert, um den Aufwand zu rechtfertigen. Wenn man den Prozess beschleunigen will, sollte man lieber Richtung FPU oder Multithreading optimieren.

## Statements der Gruppenmitglieder
Es lassen sich die Aufgabenbereiche grob wie folgt Einteilen. Darüber hinaus, wurde jedoch viel zusammengearbeitet (Projektbericht, Präsentation)

### Benjamin Decker
> C Rahmenprogram

### Sebastian
> Exponentialfunktion

### Alexander
> Umwandlung zu Graustufen