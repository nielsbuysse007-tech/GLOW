/*
  Glow – Wizard of Oz-sturing voor wave 2 (Deelopdracht 2 Definition)
  Volgt het protocol "Protocol Deelopdracht 2: Definition, wave 2".
  ------------------------------------------------------------------
  Hardware : Arduino Uno, WS2812B strip (20 LEDs), data op pin 6,
             strip op aparte 5V 3A adapter (GND van adapter en Uno verbinden!)
  Library  : Adafruit NeoPixel
  Serial Monitor: 9600 baud. Commando intypen en Enter drukken.
  Hoofdletters of kleine letters maakt niet uit.

  ===== DEEL A – lichtfamilies (protocol 5.2) =====
    a1 .. a6  Start familie L1..L6 met de representatieve variant (x.1).
              Het licht start na een willekeurige vertraging van 30–90 s
              (ook jij weet niet wanneer) en herhaalt tot de deelnemer het opmerkt.
    m         Deelnemer zegt "melding": licht stopt, tijd tot opgemerkt verschijnt.
              Na 60 s zonder 'm' stopt het vanzelf: "niet opgemerkt (60 s)".
              TIP: typ 'm' al in het invoerveld, en druk enkel Enter op het moment zelf.
    h1 .. h6  Toon het patroon nog één keer, meteen (na uitleg betekenis).

  ===== Subvarianten (protocol 5, 30–35') =====
    v1 .. v6  Speel alle subvarianten van die familie na elkaar, met pauze ertussen.

  ===== DEEL B – interacties (protocol 5.3 en 4.4) =====
    n         Toon een melding (blijft lopen tot p of s) – start van T2.
    p         Bevestigingsfeedback: één zachte puls.
              Loopt er een melding (n), dan dooft die eerst zacht uit.
    d1 .. d3  T1: nieuw drukte-niveau tonen (1 = enkel belangrijkste, 3 = alles).
    g1 .. g3  T3: groep uit (1 = Werk, 2 = Sociaal, 3 = Nieuws & overige).

  ===== Algemeen =====
    s of 0    Alles zacht uit / huidige actie stoppen.
    ?         Menu tonen.

  LED-indeling (protocol 4.3, 0-based):
    bovenste rij : index 0..9   van links naar rechts
    onderste rij : index 10..19 van rechts naar links
    -> kolom x (0 = links, 9 = rechts): boven = x, onder = 19 - x
    -> index 0..19 in volgorde = rondlopen met de klok mee
*/

#include <Adafruit_NeoPixel.h>
#include <math.h>

// =====================================================================
//                     INSTELLINGEN – pas hier aan
//   Alle tijden in milliseconden (1000 ms = 1 s).
//   Fracties (0.0 – 1.0): 0.0 = uit, 1.0 = volle MAX_HELDERHEID.
// =====================================================================

// ---------- algemeen (protocol 4.1: zelfde kleur en helderheid voor alle patronen) ----------
const uint8_t KLEUR_R = 255;          // warm wit
const uint8_t KLEUR_G = 140;
const uint8_t KLEUR_B = 40;
const uint8_t MAX_HELDERHEID = 150;   // 0-255, plafond voor alles
const float   GAMMA = 2.2;            // 1.0 = lineair; hoger = fades ogen natuurlijker

const uint8_t       HERHALINGEN  = 1
;     // v-commando: herhalingen per subvariant
const unsigned long PAUZE_MS     = 4000;  // v-commando: pauze tussen subvarianten
const unsigned long RUST_MS      = 1500;  // rust tussen twee herhalingen
const unsigned long FADE_IN_MS   = 800;   // zacht aangaan
const unsigned long FADE_UIT_MS  = 1200;  // zacht uitgaan
const unsigned long STOP_FADE_MS = 600;   // uitfaden na een stop-commando (s, m)

// ---------- deel A ----------
const unsigned long A_MIN_VERTRAGING_MS = 30000;  // protocol: 30–90 s
const unsigned long A_MAX_VERTRAGING_MS = 90000;
const unsigned long A_TIMEOUT_MS        = 60000;  // protocol: na 60 s "niet opgemerkt"

// ---------- L1 bewegend ledje ----------
const unsigned long L1_VEEG_MS   = 3500;    // 1 keer van links naar rechts
const float         L1_BREEDTE   = 1.8;     // breedte gloed in kolommen (1.0 = scherp)

// ---------- L2 rondje ----------
const unsigned long L2_RONDE_MS  = 6000;    // 1 volledige ronde
const float         L2_BREEDTE   = 2.5;     // breedte gloed in LEDs

// ---------- L3 ademen ----------
const unsigned long L3_ADEM_MS   = 6000;    // 1 ademhaling (in + uit)
const float         L3_ZIJKANT   = 0.30;    // 3.2: zijkanten t.o.v. midden

// ---------- L4 flikkeren (zachte puls) ----------
const unsigned long L4_PULS_MS   = 900;     // 1 puls (aan + uit); korter = scherper
const unsigned long L4_TUSSEN_MS = 300;     // 4.2: tijd tussen de twee pulsen

// ---------- L5 oplopende helderheid ----------
const float         L5_START         = 0.10; // 10%
const unsigned long L5_OPBOUW_MS     = 6000; // van start naar 100%
const unsigned long L5_VASTHOUDEN_MS = 2000; // 100% vasthouden

// ---------- L6 vullende balk ----------
const unsigned long L6_VUL_MS        = 4500;
const float         L6_ZACHTE_RAND   = 1.5;  // zachte voorkant in kolommen
const unsigned long L6_VASTHOUDEN_MS = 1500;

// ---------- deel B: feedback ----------
const int           MELDING_FAMILIE   = 3;    // patroon voor 'n' (3 = ademen: ongelezen melding)
const unsigned long MELDING_RUST_MS   = 500;  // rust tussen herhalingen van 'n'
const unsigned long BEVESTIG_MS       = 900;  // duur bevestigingspuls 'p'
const float         BEVESTIG_NIVEAU   = 0.6;  // helderheid bevestigingspuls
const int           DRUKTE_NIVEAUS    = 3;    // aantal drukte-niveaus voor 'd'
const unsigned long DRUKTE_VUL_MS     = 2500; // balk vult tot het niveau
const unsigned long DRUKTE_TOON_MS    = 2000; // niveau tonen voor het uitfaden
const unsigned long GROEP_TOON_MS     = 1000; // groepszone tonen
const unsigned long GROEP_UIT_MS      = 2500; // groepszone dooft traag uit
// groepszones (kolommen, 0 = links): Werk | Sociaal | Nieuws & overige
const int GROEP_VAN[3] = {0, 3, 7};
const int GROEP_TOT[3] = {2, 6, 9};

// =====================================================================
//                 Hieronder hoef je normaal niets te wijzigen
// =====================================================================

#define LED_PIN   6
#define NUM_LEDS  20
#define KOLOMMEN  10
const unsigned long FRAME_MS = 20;   // ~50 beelden per seconde

typedef void (*TekenFunctie)(float);
bool animeerIntern(unsigned long duur, TekenFunctie teken, bool onderbreekbaar);

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

// commando's
char cmd = 0;            // laatst ontvangen commando
int  cmdArg = 0;         // cijfer erbij (bv. a3 -> 3)
bool cmdKlaar = false;   // er wacht een commando
char wachtLetter = 0;    // letter die nog een cijfer verwacht

// timeout (deel A)
unsigned long stopOp = 0;   // 0 = geen timeout
bool timeoutBereikt = false;

// beeld
float lvl[NUM_LEDS];    // helderheid per LED (0.0 – 1.0)
float dimmer = 1.0;     // voor fade in/uit

// parameters voor de teken-functies
int   p_van, p_tot, p_aantal, p_doel;
bool  p_richting;
float p_d0, p_niveau;

#define WACHT(ms) if (!wacht(ms)) return false
#define DOE(x)    if (!(x)) return false

// ---------------------------------------------------------------------
//  hulpfuncties
// ---------------------------------------------------------------------
int boven(int x) { return x; }
int onder(int x) { return NUM_LEDS - 1 - x; }

float klem01(float v) { return v < 0 ? 0 : (v > 1 ? 1 : v); }
float ease(float t)   { return t * t * (3 - 2 * t); }   // zacht vertrekken en aankomen

uint32_t kleur(float h) {
  h = klem01(h);
  if (h <= 0) return 0;
  float s = pow(h, GAMMA) * MAX_HELDERHEID / 255.0;
  return strip.Color((uint8_t)(KLEUR_R * s + 0.5),
                     (uint8_t)(KLEUR_G * s + 0.5),
                     (uint8_t)(KLEUR_B * s + 0.5));
}

void wisBuffer() { for (int i = 0; i < NUM_LEDS; i++) lvl[i] = 0; }
void zetKolom(int x, float h) { lvl[boven(x)] = h; lvl[onder(x)] = h; }
void zetAlles(float h) { for (int i = 0; i < NUM_LEDS; i++) lvl[i] = h; }

void toon() {
  for (int i = 0; i < NUM_LEDS; i++) strip.setPixelColor(i, kleur(lvl[i] * dimmer));
  strip.show();
}

void uit() {
  wisBuffer();
  dimmer = 1.0;
  strip.clear();
  strip.show();
}

bool brandtIets() {
  for (int i = 0; i < NUM_LEDS; i++) if (lvl[i] * dimmer > 0.001) return true;
  return false;
}

// ---------------------------------------------------------------------
//  Serial: commando's lezen (werkt met elke line ending)
// ---------------------------------------------------------------------
void toonMenu();

void zetCmd(char c, int arg) { cmd = c; cmdArg = arg; cmdKlaar = true; }

void leesSerial() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c >= 'A' && c <= 'Z') c += 32;                 // naar kleine letter
    if (wachtLetter) {
      if (c >= '0' && c <= '9') { zetCmd(wachtLetter, c - '0'); wachtLetter = 0; continue; }
      if (c == '\n' || c == '\r' || c == ' ') continue;
      wachtLetter = 0;                                  // ander teken: vorige letter vergeten
    }
    if (c == 'a' || c == 'h' || c == 'v' || c == 'd' || c == 'g') wachtLetter = c;
    else if (c == 'm' || c == 'p' || c == 'n' || c == 's') zetCmd(c, 0);
    else if (c == '0') zetCmd('s', 0);
    else if (c == '?') toonMenu();
  }
}

// wacht ms; stopt vroeger (false) bij een nieuw commando of timeout, als onderbreekbaar
bool wachtIntern(unsigned long ms, bool onderbreekbaar) {
  unsigned long start = millis();
  do {
    leesSerial();
    if (onderbreekbaar) {
      if (cmdKlaar) return false;
      if (stopOp && (long)(millis() - stopOp) >= 0) { timeoutBereikt = true; return false; }
    }
    delay(1);
  } while (millis() - start < ms);
  return true;
}
bool wacht(unsigned long ms) { return wachtIntern(ms, true); }

// speelt een animatie af over 'duur' ms; teken(t) krijgt t van 0.0 tot 1.0
bool animeerIntern(unsigned long duur, TekenFunctie teken, bool onderbreekbaar) {
  unsigned long start = millis();
  while (true) {
    float t = (duur == 0) ? 1.0 : (millis() - start) / (float)duur;
    if (t > 1) t = 1;
    teken(t);
    toon();
    if (t >= 1) return true;
    if (!wachtIntern(FRAME_MS, onderbreekbaar)) return false;
  }
}
bool animeer(unsigned long duur, TekenFunctie teken) { return animeerIntern(duur, teken, true); }

// ---------- fades ----------
void tekenFadeIn(float t)  { dimmer = ease(t); }
void tekenFadeUit(float t) { dimmer = p_d0 * (1.0 - ease(t)); }  // vanaf huidige helderheid

bool fadeIn() { dimmer = 0; return animeer(FADE_IN_MS, tekenFadeIn); }

bool fadeNaarUit(unsigned long duur) {
  p_d0 = dimmer;
  DOE(animeer(duur, tekenFadeUit));
  uit();
  return true;
}
bool fadeUit() { return fadeNaarUit(FADE_UIT_MS); }

// niet-onderbreekbaar uitfaden na een stop (vanuit elke toestand)
void zachtUit() {
  if (brandtIets()) {
    p_d0 = dimmer;
    animeerIntern(STOP_FADE_MS, tekenFadeUit, false);
  }
  uit();
}

// ---------------------------------------------------------------------
//  Lichtpatronen: elke functie = 1 cyclus van 1 variant (met eigen in/uit)
// ---------------------------------------------------------------------

// ----- L1 bewegend ledje -----
void tekenGloedKolom(float pos) {
  for (int x = 0; x < KOLOMMEN; x++) zetKolom(x, klem01(1.0 - fabs(x - pos) / L1_BREEDTE));
}
void tekenL1(float t) { tekenGloedKolom(p_van + (p_tot - p_van) * ease(t)); }
bool L1_veeg(int van, int tot) { p_van = van; p_tot = tot; return animeer(L1_VEEG_MS, tekenL1); }

bool L1_cyclus(int van, int tot) {
  tekenGloedKolom(van);
  DOE(fadeIn());
  DOE(L1_veeg(van, tot));
  return fadeUit();
}

bool L1_heenWeer() {
  tekenGloedKolom(0);
  DOE(fadeIn());
  DOE(L1_veeg(0, KOLOMMEN - 1));
  DOE(L1_veeg(KOLOMMEN - 1, 0));
  return fadeUit();
}

// ----- L2 rondje -----
void tekenGloedRing(float pos) {
  for (int i = 0; i < NUM_LEDS; i++) {
    float d = fmod(fabs(i - pos), (float)NUM_LEDS);
    if (d > NUM_LEDS / 2.0) d = NUM_LEDS - d;      // kortste afstand rond de ring
    lvl[i] = klem01(1.0 - d / L2_BREEDTE);
  }
}
void tekenL2(float t) {
  float pos = t * NUM_LEDS;
  if (!p_richting) pos = -pos;                     // tegen de klok in
  pos = fmod(pos + 10 * NUM_LEDS, (float)NUM_LEDS);
  tekenGloedRing(pos);
}
bool L2_cyclus(bool metKlok) {
  p_richting = metKlok;
  tekenGloedRing(0);
  DOE(fadeIn());
  DOE(animeer(L2_RONDE_MS, tekenL2));
  return fadeUit();
}

// ----- L3 ademen -----
float profielL3(int x) {
  if (!p_richting) return 1.0;                     // 3.1: volledige strip
  float afstand = fabs(x - (KOLOMMEN - 1) / 2.0) / ((KOLOMMEN - 1) / 2.0);
  return L3_ZIJKANT + (1.0 - L3_ZIJKANT) * (1.0 - afstand);
}
void tekenL3(float t) {
  float adem = (1.0 - cos(2.0 * PI * t)) / 2.0;    // 0 -> 1 -> 0
  for (int x = 0; x < KOLOMMEN; x++) zetKolom(x, adem * profielL3(x));
}
bool L3_cyclus(bool midden) {
  p_richting = midden;
  dimmer = 1.0;
  DOE(animeer(L3_ADEM_MS, tekenL3));
  uit();
  return true;
}

// ----- L4 flikkeren (zachte puls) -----
void tekenPuls(float t) { zetAlles(p_niveau * sin(PI * t)); }  // 0 -> niveau -> 0

bool L4_cyclus(int aantal) {
  p_niveau = 1.0;
  dimmer = 1.0;
  for (int f = 0; f < aantal; f++) {
    DOE(animeer(L4_PULS_MS, tekenPuls));
    if (f < aantal - 1) WACHT(L4_TUSSEN_MS);
  }
  uit();
  return true;
}

// ----- L5 oplopende helderheid -----
void tekenL5(float t) { zetAlles(L5_START + (1.0 - L5_START) * ease(t)); }

bool L5_cyclus() {
  zetAlles(L5_START);
  DOE(fadeIn());                                   // zacht naar 10%
  DOE(animeer(L5_OPBOUW_MS, tekenL5));
  WACHT(L5_VASTHOUDEN_MS);
  return fadeUit();
}

// ----- L6 vullende balk (ook gebruikt voor drukte-niveau) -----
void tekenBalk(float t) {
  float vul = ease(t) * (p_doel + L6_ZACHTE_RAND);
  for (int s = 0; s < KOLOMMEN; s++) {
    int x = p_richting ? s : KOLOMMEN - 1 - s;     // s = afstand vanaf de startkant
    zetKolom(x, s < p_doel ? klem01((vul - s) / L6_ZACHTE_RAND) : 0);
  }
}

bool L6_cyclus(bool linksNaarRechts) {
  p_richting = linksNaarRechts;
  p_doel = KOLOMMEN;
  wisBuffer();
  dimmer = 1.0;
  DOE(animeer(L6_VUL_MS, tekenBalk));
  WACHT(L6_VASTHOUDEN_MS);
  return fadeUit();
}

// ---------------------------------------------------------------------
//  Varianten per familie
// ---------------------------------------------------------------------
int aantalSub(int fam) {
  switch (fam) {
    case 1: return 3;
    case 5: return 1;
    default: return 2;
  }
}

void printNaam(int fam, int sub) {
  switch (fam * 10 + sub) {
    case 11: Serial.print(F("L1.1 bewegend ledje links -> rechts")); break;
    case 12: Serial.print(F("L1.2 bewegend ledje rechts -> links")); break;
    case 13: Serial.print(F("L1.3 bewegend ledje heen en weer")); break;
    case 21: Serial.print(F("L2.1 rondje wijzerzin")); break;
    case 22: Serial.print(F("L2.2 rondje tegenwijzerzin")); break;
    case 31: Serial.print(F("L3.1 ademen, volledige strip")); break;
    case 32: Serial.print(F("L3.2 ademen, piek midden / zijkanten 30%")); break;
    case 41: Serial.print(F("L4.1 flikkeren, een keer")); break;
    case 42: Serial.print(F("L4.2 flikkeren, twee keer")); break;
    case 51: Serial.print(F("L5.1 oplopende helderheid 10% -> 100%")); break;
    case 61: Serial.print(F("L6.1 vullende balk links -> rechts")); break;
    case 62: Serial.print(F("L6.2 vullende balk rechts -> links")); break;
  }
}

bool speelVariant(int fam, int sub) {
  switch (fam * 10 + sub) {
    case 11: return L1_cyclus(0, KOLOMMEN - 1);
    case 12: return L1_cyclus(KOLOMMEN - 1, 0);
    case 13: return L1_heenWeer();
    case 21: return L2_cyclus(true);
    case 22: return L2_cyclus(false);
    case 31: return L3_cyclus(false);
    case 32: return L3_cyclus(true);
    case 41: return L4_cyclus(1);
    case 42: return L4_cyclus(2);
    case 51: return L5_cyclus();
    case 61: return L6_cyclus(true);
    case 62: return L6_cyclus(false);
  }
  return true;
}

bool geldigeFamilie(int fam) {
  if (fam >= 1 && fam <= 6) return true;
  Serial.println(F("! Familie moet 1-6 zijn."));
  return false;
}

// ---------------------------------------------------------------------
//  Commando's
// ---------------------------------------------------------------------

// a1..a6 – deel A
void deelA(int fam) {
  if (!geldigeFamilie(fam)) return;
  zachtUit();
  Serial.print(F("Deel A: "));
  printNaam(fam, 1);
  Serial.println(F(" klaar. Start na willekeurige vertraging (30-90 s)."));
  Serial.println(F("  'm' + Enter bij 'melding', 's' om te annuleren."));

  // 1. willekeurige vertraging
  unsigned long vertraging = random(A_MIN_VERTRAGING_MS, A_MAX_VERTRAGING_MS + 1);
  unsigned long t0 = millis();
  while (millis() - t0 < vertraging) {
    if (!wacht(20)) {
      if (cmd == 'm') {
        cmdKlaar = false;
        Serial.println(F("  ! 'm' ontvangen, maar het licht is nog niet gestart (vals alarm). Wacht verder."));
      } else {
        if (cmd == 's') cmdKlaar = false;
        Serial.println(F("  Deel A geannuleerd."));
        return;
      }
    }
  }

  // 2. patroon herhalen tot opgemerkt of timeout
  unsigned long start = millis();
  stopOp = start + A_TIMEOUT_MS;
  timeoutBereikt = false;
  while (speelVariant(fam, 1) && wacht(RUST_MS)) { }
  float sec = (millis() - start) / 1000.0;
  stopOp = 0;

  // 3. resultaat
  if (timeoutBereikt) {
    zachtUit();
    Serial.print(F("  RESULTAAT L"));
    Serial.print(fam);
    Serial.println(F(": niet opgemerkt -> tijd = 60 s"));
  } else if (cmd == 'm') {
    cmdKlaar = false;
    zachtUit();
    Serial.print(F("  RESULTAAT L"));
    Serial.print(fam);
    Serial.print(F(": opgemerkt na "));
    Serial.print(sec, 1);
    Serial.println(F(" s"));
  } else {
    if (cmd == 's') cmdKlaar = false;
    zachtUit();
    Serial.println(F("  Deel A gestopt zonder resultaat."));
  }
}

// h1..h6 – patroon nog één keer tonen
void herhaal(int fam) {
  if (!geldigeFamilie(fam)) return;
  zachtUit();
  Serial.print(F("Nog een keer: "));
  printNaam(fam, 1);
  Serial.println();
  if (!speelVariant(fam, 1)) zachtUit();
}

// v1..v6 – subvarianten na elkaar
void subvarianten(int fam) {
  if (!geldigeFamilie(fam)) return;
  zachtUit();
  int n = aantalSub(fam);
  Serial.print(F("Subvarianten L"));
  Serial.println(fam);
  for (int sub = 1; sub <= n; sub++) {
    Serial.print(F("  > "));
    printNaam(fam, sub);
    Serial.println();
    for (int r = 0; r < HERHALINGEN; r++) {
      if (!speelVariant(fam, sub)) { zachtUit(); return; }
      if (r < HERHALINGEN - 1 && !wacht(RUST_MS)) { zachtUit(); return; }
    }
    if (sub < n && !wacht(PAUZE_MS)) { zachtUit(); return; }
  }
  Serial.println(F("  Klaar."));
}

// p – bevestigingspuls
void bevestig() {
  zachtUit();
  p_niveau = BEVESTIG_NIVEAU;
  dimmer = 1.0;
  if (!animeer(BEVESTIG_MS, tekenPuls)) zachtUit();
  uit();
  Serial.println(F("Bevestiging gegeven."));
}

// n – melding tonen tot p of s
void melding() {
  zachtUit();
  Serial.print(F("Melding actief: "));
  printNaam(MELDING_FAMILIE, 1);
  Serial.println(F(" ('p' = gezien + bevestiging, 's' = stop)"));
  while (speelVariant(MELDING_FAMILIE, 1) && wacht(MELDING_RUST_MS)) { }
  if (cmd == 'p') {
    cmdKlaar = false;
    zachtUit();
    wachtIntern(300, false);
    bevestig();
  } else {
    if (cmd == 's') cmdKlaar = false;
    zachtUit();
    Serial.println(F("Melding gestopt."));
  }
}

// d1..dN – drukte-niveau tonen als balk
void drukte(int niveau) {
  if (niveau < 1 || niveau > DRUKTE_NIVEAUS) {
    Serial.print(F("! Drukte-niveau moet 1-"));
    Serial.print(DRUKTE_NIVEAUS);
    Serial.println(F(" zijn."));
    return;
  }
  zachtUit();
  Serial.print(F("Drukte-niveau "));
  Serial.println(niveau);
  p_richting = true;
  p_doel = (int)((float)niveau * KOLOMMEN / DRUKTE_NIVEAUS + 0.5);
  wisBuffer();
  dimmer = 1.0;
  if (!(animeer(DRUKTE_VUL_MS, tekenBalk) && wacht(DRUKTE_TOON_MS) && fadeUit())) zachtUit();
}

// g1..g3 – groep uit
void groepUit(int g) {
  if (g < 1 || g > 3) { Serial.println(F("! Groep moet 1-3 zijn.")); return; }
  zachtUit();
  Serial.print(F("Groep uit: "));
  if (g == 1) Serial.println(F("Werk"));
  else if (g == 2) Serial.println(F("Sociaal"));
  else Serial.println(F("Nieuws & overige"));
  wisBuffer();
  for (int x = GROEP_VAN[g - 1]; x <= GROEP_TOT[g - 1]; x++) zetKolom(x, 1.0);
  if (!(fadeIn() && wacht(GROEP_TOON_MS) && fadeNaarUit(GROEP_UIT_MS))) zachtUit();
}

void toonMenu() {
  Serial.println();
  Serial.println(F("=== Glow – Wizard of Oz wave 2 ==="));
  Serial.println(F("Deel A : a1-a6 start familie (vertraging 30-90 s)  |  m = melding opgemerkt"));
  Serial.println(F("         h1-h6 patroon nog een keer tonen"));
  Serial.println(F("Subvar.: v1-v6 alle subvarianten na elkaar"));
  Serial.println(F("Deel B : n = melding tonen  |  p = bevestiging (puls)"));
  Serial.println(F("         d1-d3 drukte-niveau  |  g1-g3 groep uit (1 Werk, 2 Sociaal, 3 Nieuws)"));
  Serial.println(F("Altijd : s of 0 = alles uit  |  ? = menu"));
}

// ---------------------------------------------------------------------
//  setup & loop
// ---------------------------------------------------------------------
void setup() {
  Serial.begin(9600);
  randomSeed(analogRead(A0));   // A0 los laten: ruis geeft elke sessie andere vertragingen
  strip.begin();
  strip.setBrightness(255);     // helderheid regelen we via MAX_HELDERHEID
  uit();
  toonMenu();
}

void loop() {
  leesSerial();
  if (!cmdKlaar) { delay(1); return; }

  char c = cmd;
  int arg = cmdArg;
  cmdKlaar = false;

  switch (c) {
    case 'a': deelA(arg);        break;
    case 'h': herhaal(arg);      break;
    case 'v': subvarianten(arg); break;
    case 'n': melding();         break;
    case 'p': bevestig();        break;
    case 'd': drukte(arg);       break;
    case 'g': groepUit(arg);     break;
    case 'm': Serial.println(F("! Geen deel A actief.")); break;
    case 's': zachtUit(); Serial.println(F("Alles uit.")); break;
  }
}
