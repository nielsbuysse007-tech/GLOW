[← Terug naar hoofdpagina](../README.md)

# Bill of materials
Dit heb je nodig om het prototype van wave 2 na te bouwen. De prijzen zijn richtprijzen (december 2026, incl. btw, zonder verzending). De meeste onderdelen hebben we zelf niet gekocht: zie de kolom Herkomst.

## Elektronica
|Onderdeel|Aantal|Voorbeeld|Richtprijs|Herkomst|
|:---|:---:|:---|---:|:---|
|Arduino Uno R3|1|[TinyTronics](https://www.tinytronics.nl/en/development-boards/microcontroller-boards/arduino-compatible/arduino-uno-r3)|€ 25,00|Geleend van een vriend|
|Breadboard, 400 punten|1|[TinyTronics](https://www.tinytronics.nl/nl/gereedschap-en-montage/prototyping-toebehoren/breadboards/breadboard-400-points)|€ 2,25|Geleend van een vriend|
|Ledstrip WS2812B, 5 V, 60 leds/m (BTF-Lighting)|1 m, 20 leds gebruikt|[Amazon](https://www.amazon.com.be/-/en/BTF-LIGHTING-WS2812B-Strip-60LED-Alloy/dp/B088BNNP63)|€ 9,49|Zelf gekocht|
|Adapter 5 V, 3 A, DC-plug 5,5 × 2,1 mm|1|[RS](https://benl.rs-online.com/web/p/ac-dc-adapters/2064920)|€ 18,13|School|
|Aansluitdraden en DC-aansluiting|–|–|–|School|
|USB-kabel type A naar B|1|–|–|**IN TE VULLEN**|

## Behuizing en bediening
|Onderdeel|Aantal|Voorbeeld|Richtprijs|Herkomst|
|:---|:---:|:---|---:|:---|
|Muismat 70 × 30 cm (Logitech Desk Mat)|1|[Logitech](https://www.logitech.com/nl-be/shop/p/desk-mat-studio-series.956-000052)|€ 19,99|Eigen muismat|
|Diffuser, 200 × 65 × 35 mm|1|[STL-bestand](../cad/Diffuser_v01.stl)|± € 1,50|3D-print, ± 60 g PETG|
|Filament PETG Translucent, clear|1 rol|[Bambu Lab](https://eu.store.bambulab.com/collections/petg/products/petg-translucent)|€ 22,99 per rol|Eigen filament|
|Knop, draaiknop, slider en switch|4|[Overzicht van de modellen](../cad/README.md)|–|3D-print|

**Totaal:** ongeveer € 76 als je alles nieuw koopt, zonder draden, USB-kabel en de vier bedieningen. Reken je een volledige rol filament, dan is het ongeveer € 98.

## Software
- [Arduino IDE](https://www.arduino.cc/en/software) met de bibliotheek Adafruit NeoPixel
- [Code van wave 2](../src/README.md)
- Figma-prototype van de app: [zie bijlagen](bijlagen.md)

## Nabouwen
1. Knip twee stukken van 10 leds af en leg ze onder elkaar in de diffuser.
2. Verbind de twee stukken aan de rechterkant met draden. De onderste rij loopt van rechts naar links.
3. Sluit de data aan op pin 6 van de Arduino, aan het eerste ledje linksboven.
4. Voed de strip met de 5 V-adapter en verbind de GND van de adapter met de GND van de Arduino.
5. Zet de code op de Arduino en open de seriële monitor op 9600 baud. De commando's staan in de [README van de code](../src/README.md).
6. Leg de lichtbox bovenaan de muismat.

In wave 1 gebruikten we een [Grove RGB LED Ring met 16 leds](https://www.kiwi-electronics.com/en/grove-rgb-led-ring-16-ws2813-mini-10313) en een Grove Base Shield van school, in kartonnen prototypes.

[← Design Requirements](design_requirements.md) · [Kritische Reflectie →](reflectie.md)
