# Cleaner Robot

Simulation eines Saugroboters in C++. Der Roboter berechnet selbst einen Weg, um eine quadratische Fläche zu reinigen, und fährt diesen Weg ab.

Das Projekt ist im GIT-Labor an der Hochschule Darmstadt (Fachbereich EIT) entstanden.

## Funktionen

- Drehen und Fahren mit Polarkoordinaten
- Einen Zielpunkt direkt anfahren
- Spot Cleaning: Bahnen berechnen, abfahren und zum Startpunkt zurückkehren
- Steuerung mit der Tastatur

## Aufbau

| Klasse | Aufgabe |
|---|---|
| `CCleanerRobot` | Zustand, Bewegung und Pfadplanung des Roboters |
| `CCoordinate` | Position, Abstände und Umrechnung in Polarkoordinaten |
| `CRingBuffer` | FIFO-Speicher für die Zielpunkte, mit Copy-Konstruktor und überladenen Operatoren |

## Steuerung

Zum Testen in `main()` die Funktion `controlRobotWithKeys()` aufrufen.

| Taste | Aktion |
|---|---|
| `w` | 1 m vorwärts |
| `a` / `d` | 45° nach links / rechts drehen |
| `s` | Spot Cleaning starten |
| `e` | Beenden |

## Hinweis zum Ausführen

Die grafische Anzeige nutzt die CleanerBot-Bibliothek der Hochschule (`cleanerbot/World.h`). Sie gehört nicht zu meinem Code und ist hier nicht enthalten. Ohne sie lässt sich das Projekt nicht direkt kompilieren.
