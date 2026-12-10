#include <Adafruit_NeoPixel.h>

// ===================== INSTELLINGEN (pas hier aan) =====================

// Grove-poort D6 -> datapin 6
const uint8_t  PIN_LED     = 6;
const uint16_t AANTAL_LEDS = 16;

// Kleur (RGB, 0-255) -> warm amber: rustig, niet alarmerend
const uint8_t KLEUR_R = 255;
const uint8_t KLEUR_G = 140;
const uint8_t KLEUR_B = 40;

// Maximale helderheid tijdens het ademen (0-100 %)
const uint8_t HELDERHEID_PROCENT = 100;

// Pulsritme:
const unsigned long PULS_AAN_MS = 5000;   // 5 s ademhaling
const unsigned long PULS_UIT_MS = 1000;   // 1 s pauze tussen ademhalingen

// Aantal ademhalingen per sessie
const uint8_t AANTAL_ADEMHALINGEN = 3;

// --- VIER (of meer) SPECIFIEKE INTERVALLEN ---
// Hier definieer je de wachttijd tot de VOLGENDE melding vanaf het startmoment.
// Bijvoorbeeld: na 60s, dan na 120s, dan na 180s, en na 300s.
// Je kunt dit aanpassen naar elke willekeurige tijd in seconden.
unsigned long tijdIntervallen[] = {
  60UL  * 1000UL,  // 1e melding: 1:00
  75UL * 1000UL,  // 2e melding:  2:15
  225UL * 1000UL,  // 3e melding: 6:00
  9999UL * 1000UL   // 4e melding:  :
};

// Bereken automatisch hoeveel intervallen er in de lijst staan
const byte AANTAL_INTERVALS = sizeof(tijdIntervallen) / sizeof(tijdIntervallen[0]);

// Hoe vaak de ring ververst wordt (ms)
const unsigned long VERVERS_MS = 5;

// Afgeleide waarden
const unsigned long CYCLUS_MS = PULS_AAN_MS + PULS_UIT_MS;           
const unsigned long DUUR_MS   = AANTAL_ADEMHALINGEN * CYCLUS_MS;     

// ======================================================================

Adafruit_NeoPixel ring(AANTAL_LEDS, PIN_LED, NEO_GRB + NEO_KHZ800);

unsigned long programStart       = 0;   // Moment waarop de Arduino is opgestart
byte          huidigeIndex       = 0;   // Welk interval uit de lijst we nu gebruiken
unsigned long laatsteVerversing  = 0;
bool          sessieBezig        = false;

// ----------------------------------------------------------------------
void setup() {
  ring.begin();
  ring.show();     // alle leds uit bij opstart
  programStart = millis();
}

// ----------------------------------------------------------------------
void loop() {
  unsigned long huidigeTijd = millis();

  // 1) Niet vaker verversen dan nodig
  if (huidigeTijd - laatsteVerversing < VERVERS_MS) return;
  laatsteVerversing = huidigeTijd;

  // 2) Controleren of we de lijst van intervallen al volledig hebben gehad
  if (huidigeIndex >= AANTAL_INTERVALS) {
    zetRing(0.0);
    return; // Stopt met controleren als alle 4 de ingestelde momenten geweest zijn
  }

  // 3) Kijken of het tijd is voor het huidige interval
  // We meten vanaf het begin van het programma (programStart)
  unsigned long doelTijd = programStart + tijdIntervallen[huidigeIndex];

  if (!sessieBezig && huidigeTijd >= doelTijd) {
    sessieBezig = true;
    programStart = huidigeTijd; // Reset tijdelijk of start de sessie-timer
    // Omdat we nu vanaf 'doeltijd' willen rekenen voor de duur van de animatie:
    programStart = huidigeTijd; 
  }

  if (sessieBezig) {
    unsigned long verstrekenInSessie = huidigeTijd - programStart;

    // Als de 3 cycli voorbij zijn, sluiten we deze sessie af en gaan we door naar de volgende index
    if (verstrekenInSessie >= DUUR_MS) {
      zetRing(0.0);
      sessieBezig = false;
      huidigeIndex++; // Ga naar het volgende interval in de lijst
      return;
    }

    // Bereken het ademritme tijdens de sessie
    unsigned long posInCyclus = verstrekenInSessie % CYCLUS_MS;
    float niveau = 0.0;
    
    if (posInCyclus < PULS_AAN_MS) {
      float fase = (float)posInCyclus / PULS_AAN_MS;
      niveau = (1.0 - cos(2.0 * PI * fase)) / 2.0;
    }

    zetRing(niveau);
  } else {
    zetRing(0.0); // Zorg dat de ring uit blijft tussen de meldingen in
  }
}

// ----------------------------------------------------------------------
void zetRing(float niveau) {
  float factor = niveau * HELDERHEID_PROCENT / 100.0;

  uint32_t kleur = ring.Color(
    (uint8_t)(KLEUR_R * factor),
    (uint8_t)(KLEUR_G * factor),
    (uint8_t)(KLEUR_B * factor)
  );

  ring.fill(ring.gamma32(kleur));
  ring.show();
}