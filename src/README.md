# Code

Arduinocode voor de gebruikerstests. Er is nog geen koppeling met echte meldingen.

| Map | Test | Wat doet het |
|:---|:---|:---|
| `Wave1/Ademende_lamp_A` tot `_C` | Wave 1 | Laat een ledring op vaste tijdstippen drie keer ademen (5 s aan, 1 s uit), één versie per prototype |
| `Wave2/lichtanimaties_3_10_` | Wave 2 | Zes lichtpatronen en feedback, aangestuurd door de onderzoeker via de laptop |

Prototype D uit wave 1 heeft geen code: de balk werd met de hand bewogen, omdat de servomotor te veel lawaai maakte.

## Installeren
1. Installeer de [Arduino IDE](https://www.arduino.cc/en/software).
2. Installeer de bibliotheek **Adafruit NeoPixel** via de Library Manager.
3. Open het `.ino`-bestand, kies *Arduino Uno* en upload.

## Aansluiten

| | Wave 1 | Wave 2 |
|:---|:---|:---|
| Licht | Grove RGB LED Ring, 16 leds | WS2812B-strip, 20 leds in twee rijen van 10 |
| Data | Pin 6 (Grove-poort D6) | Pin 6 |
| Voeding | Via de Grove Base Shield | Aparte adapter van 5 V, 3 A |

⚠️ Verbind bij wave 2 de GND van de adapter met de GND van de Arduino, anders werkt de datalijn niet betrouwbaar.

De bovenste rij loopt van links (led 1) naar rechts (led 10). De onderste rij loopt terug van rechts (led 11) naar links (led 20).

## Commando's wave 2
Open de seriële monitor op **9600 baud**, typ een commando en druk op Enter.

| Commando | Wat gebeurt er |
|:---|:---|
| `a1` – `a6` | Start patroon L1–L6 na een willekeurige 30 tot 90 s |
| `m` | Deelnemer zegt "melding": licht stopt en de tijd verschijnt |
| `h1` – `h6` | Toon het patroon meteen opnieuw |
| `v1` – `v6` | Speel alle varianten van een patroon na elkaar |
| `n` | Toon een melding die blijft lopen |
| `p` | Bevestiging: één zachte puls |
| `d1` – `d3` | Toon het nieuwe drukteniveau |
| `g1` – `g3` | Zet een groep uit: Werk, Sociaal of Nieuws & overige |
| `s` of `0` | Alles zacht uit |
| `?` | Menu |

Kleur, helderheid en snelheden pas je bovenaan het bestand aan.
