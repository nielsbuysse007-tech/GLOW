[← Terug naar hoofdpagina](../README.md)

# Overzicht van Design Requirements
> ❌ niet voldaan || ⚠️ gedeeltelijk voldaan || ✅ voldaan ||

De status geldt voor het prototype van wave 2 (december 2026). De codes P0X horen bij de wave die in de kolom Source staat.

**⭐ Key Success Criteria**
|ID|Criterium|Source|Status|Toelichting|
|:---|:---|:---|:---:|:---|
|1.1|Glow bundelt meldingen in plaats van ze één voor één door te geven|[Discovery, 7.2][d]|❌|Nog geen koppeling met echte meldingen|
|1.2|De gebruiker merkt elk signaal op zonder ernaar te zoeken|[Wave 2, 5.2][r2]|⚠️|In de test altijd binnen 10 s, maar deelnemers wisten dat er signalen kwamen|
|1.3|Een niet-dringend signaal haalt de gebruiker niet uit zijn focus|[Wave 1, 7][r1] · [Wave 2, 5.1][r2]|⚠️|Mediaan 3 tot 3,5 op 5 voor "niet storend"|
|1.4|De gebruiker weet na een korte kennismaking wat elk patroon betekent|[Wave 2, 10][r2]|❌|Kennismaking in de app bestaat nog niet|
|1.5|Belangrijke meldingen gaan niet verloren|[Discovery, 7.2][d]|⚠️|Dringend patroon wordt begrepen, maar er is nog geen filter|

**Functies: licht**
|ID|Design Requirement|Source|Status|Toelichting|
|:---|:---|:---|:---:|:---|
|2.1|Een nieuwe melding verschijnt als een ledje dat van links naar rechts beweegt|[Wave 2, 8.1][r2]|⚠️|Gekozen en geprogrammeerd, maar niet spontaan duidelijk|
|2.2|Ongelezen meldingen verschijnen als ademend licht|[Wave 2, 8.1][r2]|⚠️|Idem|
|2.3|Een dringende melding flikkert twee keer|[Wave 2, 8.1][r2]|✅|4 van de 5 begrepen het patroon juist|
|2.4|Het aantal meldingen verschijnt als een balk die van links naar rechts vult|[Wave 2, 8.1][r2]|⚠️|Gekozen en geprogrammeerd, maar niet spontaan duidelijk|
|2.5|Het licht is standaard zacht en de gebruiker kan de sterkte zelf instellen|[Wave 1, 6.2][r1] · [Wave 2, 7.2][r2]|❌|6 van de 8 vonden minstens één patroon te fel|
|2.6|De betekenis hangt nooit enkel van kleur af|[Wave 2, 4.1][r2]|✅|Het patroon draagt de betekenis|

**Functies: bediening en app**
|ID|Design Requirement|Source|Status|Toelichting|
|:---|:---|:---|:---:|:---|
|2.7|De gebruiker past de drukte aan met een slider met zichtbare standen en een duidelijke richting|[Wave 2, 8.2][r2]|⚠️|Hoogste score (95,5 %), maar P05 las de richting omgekeerd|
|2.8|De gebruiker markeert een melding als gezien met één druk op een knop|[Wave 2, 8.2][r2]|⚠️|8 van de 8 zonder hulp; knop werkt nog niet echt|
|2.9|De gebruiker zet een groep meldingen snel aan of uit met een knop|[Wave 2, 8.2][r2]|⚠️|Het aantal knoppen bij veel groepen is nog niet opgelost|
|2.10|In de app stelt de gebruiker groepen, prioriteit en licht in|[Wave 2, 10][r2]|⚠️|Enkel een Figma-prototype|
|2.11|Na elke handeling volgt een korte, zachte bevestiging met licht|[Wave 2, 10][r2]|⚠️|Getest met Wizard of Oz|
|2.12|Een groep die uit staat, gaat na een ingestelde tijd vanzelf weer aan|[Wave 2, P07][r2]|❌|Nog uit te werken|
|2.13|Glow werkt goed zonder dat de gebruiker iets instelt|[Wave 2, P06][r2]|❌|Standaardinstellingen nog te bepalen|
|2.14|De bediening maakt geen storend geluid|[Wave 2, P04 en P08][r2]|❌|Slider en knop maakten te veel lawaai|

**Vorm en gebruik**
|ID|Design Requirement|Source|Status|Toelichting|
|:---|:---|:---|:---:|:---|
|3.1|Het licht zit in de muismat en is geen los object op het bureau|[Wave 1, 7][r1]|⚠️|De lichtbox ligt nu nog los achter de mat|
|3.2|Het licht zit in de ooghoek en schijnt niet recht in de ogen|[Wave 1, 7][r1]|⚠️|Plaats klopt, maar voor P06 (wave 2) scheen het nog in de ogen|
|3.3|Glow past in een rugzak en is makkelijk mee te nemen|[Discovery, 7.2][d] · [Wave 1, 5.2][r1]|❌|Losse elektronica en kabels|
|3.4|Glow ziet er strak uit en past op een professionele werkplek|[Wave 1, 6.2][r1]|❌|Vormgeving volgt in Develop|
|3.5|Glow is ook bruikbaar voor wie zonder muis werkt|[Wave 2, P05][r2]|❌|Open vraag voor Develop|

**Privacy en omgeving**
|ID|Design Requirement|Source|Status|Toelichting|
|:---|:---|:---|:---:|:---|
|4.1|Anderen kunnen de inhoud van een melding niet zien|[Discovery, 5.5][d]|✅|Glow toont enkel licht|
|4.2|Glow geeft geen geluidssignaal|[Discovery, 7.2][d]|✅|Enkel licht|
|4.3|Het licht stoort collega's niet|[Discovery, 7.2][d]|⚠️|Nog niet getest op kantoor|

**Veiligheid**
|ID|Design Requirement|Source|Status|Toelichting|
|:---|:---|:---|:---:|:---|
|5.1|De leds krijgen een aparte 5 V-voeding, met een gedeelde massa met de Arduino|[Code wave 2](../src/README.md)|✅|Adapter van 5 V en 3 A|
|5.2|Het licht flitst nooit meer dan drie keer per seconde|[WCAG 2.3.1](https://www.w3.org/WAI/WCAG22/Understanding/three-flashes-or-below-threshold.html)|✅|Het flikkeren haalt minder dan 1 puls per seconde|
|5.3|De gebruiker kan geen elektronica of losse draden aanraken|Eigen eis|❌|Breadboard en kabels liggen nog open|

[← Conclusie](conclusie.md) · [Bill of Materials →](bom.md)

[d]: ../reports%20and%20protocols/discovery/RAPPORT%20DISCOVERY.pdf
[r1]: ../reports%20and%20protocols/define%20wave%201/RAPPORT%20DEFINITION%20WAVE%201.pdf
[r2]: ../reports%20and%20protocols/define%20wave%202/RAPPORT%20DEFINITION%20WAVE%202.pdf
