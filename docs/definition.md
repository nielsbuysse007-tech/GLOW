[← Terug naar hoofdpagina](../README.md)

# Definition

## Doelstellingen
De Discovery leverde een richting op: meldingen bundelen en rustig met licht tonen. In deze fase zochten we in twee waves uit hoe dat product eruitziet en werkt.

| | Hoofdvraag | Deelaspecten |
|:---|:---|:---|
| **Wave 1** | Welke productvorm brengt gebundelde meldingen het best over zonder de gebruiker uit zijn focus te halen? | Opvallendheid, storendheid, integratie, meeneembaarheid, voorkeur |
| **Wave 2** | Welke interacties zijn het meest intuïtief, en welke lichtpatronen brengen meldingen duidelijk over zonder te storen? | Begrijpelijkheid, gemak, hardware of app, feedback |

## Materiaal & methoden
Beide waves waren vergelijkende tests aan het eigen bureau van de deelnemer. Er was nog geen koppeling met echte meldingen.

### Wave 1: vier productvormen (N=6)
<p align="center">
  <img src="../img/wave%201/opstelling_interview_wave1/opstelling_A_gloeiend.jpeg" alt="Prototype A: kartonnen lichtbox naast de laptop" width="24%">
  <img src="../img/wave%201/opstelling_interview_wave1/opstelling_B.jpeg" alt="Prototype B: ledring aan het laptopscherm" width="24%">
  <img src="../img/wave%201/opstelling_interview_wave1/opstelling_C.jpeg" alt="Prototype C: ledring op een muismat" width="24%">
  <img src="../img/wave%201/opstelling_interview_wave1/opstelling_D.jpeg" alt="Prototype D: doos met bewegende balk" width="24%">
</p>
<p align="center"><em>A: los object met licht · B: licht aan de laptop · C: muismat met licht · D: bewegende balk</em></p>

Tijdens een focustaak van zes minuten gaf elke vorm drie keer hetzelfde signaal: drie rustige 'ademhalingen'. De Arduino stuurde het licht aan, de balk werd met de hand bewogen. Daarna volgden een vragenlijst, een rangschikking en een interview.

📄 [Volledig protocol wave 1](../reports%20and%20protocols/define%20wave%201/PROTOCOL%20DEFINITION%20WAVE%201.pdf)

### Wave 2: licht en bediening (N=8)
Zes deelnemers uit wave 1 en twee nieuwe testten een muismat met een lichtbox van 20 leds. In **deel A** werkten ze aan hun eigen werk terwijl zes lichtpatronen verschenen. In **deel B** voerden ze drie taken uit met een knop, draaiknop, slider, switch, muisbeweging en een app in Figma. De onderzoeker stuurde het licht aan (Wizard of Oz).

<p align="center">
  <img src="../img/definition/wave2_bedieningen.jpg" alt="De vier 3D-geprinte bedieningen op de muismat: knop, draaiknop, slider en switch" width="100%">
</p>

📄 [Volledig protocol wave 2](../reports%20and%20protocols/define%20wave%202/PROTOCOL%20DEFINITION%20WAVE%202.pdf)

## Resultaten

### Wave 1: de muismat wint
<p align="center">
  <img src="../img/definition/wave1_matrix.png" alt="Staafdiagram: muismat 72 %, los object 64 %, laptop 63 %, bewegende balk 33 %" width="75%">
</p>

- **Zichtbaar zonder te storen.** Alle signalen van de muismat werden opgemerkt (18/18), en ze haalde mensen het minst uit hun taak.
- **Geen extra object.** De muismat ligt al op het bureau. Een los toestel neemt plaats in.
- **Licht aan het scherm verdeelt.** De ene vindt het duidelijk, de andere te direct: "verblindend" (P05).
- **Beweging werkt niet.** Ze werd te laat gezien of voelde vreemd: "spooky" (P01).
- **Iedereen wil het licht zelf kunnen instellen** (6/6).

Eén zwakte bleef: vier van de zes vonden de muismat minder goed in het zicht. Daarom kreeg ze in wave 2 een lichtbox bovenaan, een combinatie van A en C.

📄 [Volledig rapport wave 1](../reports%20and%20protocols/define%20wave%201/RAPPORT%20DEFINITION%20WAVE%201.pdf)

### Wave 2: licht
<p align="center">
  <img src="../img/definition/wave2_lichtpatronen.png" alt="Zes lichtpatronen met hun betekenis en score. Bewegend ledje, ademen, flikkeren en vullende balk blijven behouden" width="100%">
</p>

- **Opmerken is makkelijk, begrijpen niet.** Elk patroon werd binnen 10 seconden gezien, maar enkel flikkeren werd spontaan begrepen (4 van de 5 bevraagde deelnemers).
- **Flikkeren stoort het meest**, maar dat wordt aanvaard voor iets dringends.
- **Felheid weegt zwaarder dan het patroon.** Zes van de acht vonden minstens één patroon te fel.

> "Het ene haalt mij op een brute manier uit mijn focus, het andere laat mij nog de kans om af te werken." – P06

### Wave 2: bediening
<p align="center">
  <img src="../img/definition/wave2_interacties.png" alt="Staafdiagram per taak: slider wint bij drukte aanpassen, knop bij gezien markeren en bij groepen uitzetten" width="75%">
</p>

- **De knop werkt meteen.** Iedereen gebruikte hem zonder hulp.
- **De muisbeweging moet je leren.** Zes van de acht hadden een hint of uitleg nodig.
- **Hardware voor snelle handelingen, de app voor instellingen.** Bij het uitzetten van groepen lag de app dicht bij de knop (92,4 % tegenover 97,4 %).
- **"Drukte" is niet voor iedereen logisch.** P05 schoof de slider in de verkeerde richting.

📄 [Volledig rapport wave 2](../reports%20and%20protocols/define%20wave%202/RAPPORT%20DEFINITION%20WAVE%202.pdf)

**Beperkingen.** De groepen waren klein en kwamen uit ons eigen netwerk. Deelnemers wisten dat er signalen zouden komen, dus in het echt vallen ze waarschijnlijk minder op. Bij P01–P03 van wave 2 zijn niet alle metingen afgenomen.

## Conclusies & implicaties
Deze beslissingen zijn uitgewerkt in de [design requirements](design_requirements.md):

| Designbeslissing | Onderbouwing | Eis |
|:---|:---|:---:|
| Glow is een muismat met een lichtbox | Wave 1 | 3.1 |
| Vier patronen met een vaste betekenis | Wave 2, licht | 2.1–2.4 |
| Het patroon draagt de betekenis, kleur is een extra; zo werkt Glow ook voor wie kleurenblind is | Wave 2 | 2.6 |
| Zachter licht als standaard, zelf aan te passen | Wave 1 en 2 | 2.5 |
| Slider voor de drukte, knop voor gezien en groepen | Wave 2, bediening | 2.7–2.9 |
| App voor instellingen, met een korte kennismaking bij de eerste start | Wave 2 | 1.4, 2.10 |
| Glow werkt goed zonder iets in te stellen | Wave 2, P06 | 2.13 |

De codes P01, P02 … zijn per wave opnieuw toegekend en komen niet overeen.

[← Discovery](discovery.md) · [Conclusie →](conclusie.md)
