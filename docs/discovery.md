[← Terug naar hoofdpagina](../README.md)

# Discovery

## Doelstellingen
De opdracht *Rethink the Desk* vraagt een slim, fysiek product dat een hinderlijke kantoorroutine aanpakt. In deze fase werd gezocht naar het probleem waar zo'n product het meest voor kan betekenen.

**Hoofdvraag:** welke interacties, routines en omstandigheden aan het bureau zijn hinderlijk of frustrerend, en welke daarvan kan een fysiek product met een digitaal deel verbeteren?

**Deelvragen**
1. Wie is de doelgroep en in welke context werkt die?
2. Welke problemen ervaren bureauwerkers, waarom en wanneer?
3. Wat zegt de literatuur over de oorzaken en gevolgen?
4. Welke oplossingen bestaan er al en waar schieten ze tekort?
5. Met welke randvoorwaarden en barrières moet een ontwerp rekening houden?

## Materiaal & methoden
Niels en Ruben voerden de Discovery eerst elk apart uit en legden hun resultaten daarna samen.

<p align="center">
  <img src="../img/discovery/proces.png" alt="Van opdracht via interviews, literatuurstudie en benchmark naar clusteren, kiezen en de how might we" width="100%">
</p>

| Methode | Aanpak |
|:---|:---|
| **Interviews (N=6)** | Semigestructureerd, 30 tot 60 minuten, met een planner, teleoperator, ambtenaar, programmeur en twee bankmedewerkers |
| **Literatuurstudie (N=35)** | Bronnen over meldingen, focus, bewegen, ergonomie en kantooromgeving |
| **Benchmark (N=14)** | Producten en diensten, gescoord op 11 criteria |
| **Synthese** | Uitspraken geclusterd in thema's, 18 problemen gescoord in een matrix |

De respondenten komen uit het eigen netwerk en hebben een code (P01 tot P06). Die komt niet overeen met de codes in wave 1 en wave 2.

📄 [Volledig protocol](../reports%20and%20protocols/discovery/PROTOCOL%20DISCOVERY.pdf)

## Resultaten

### Interviews

| Thema | Belangrijkste inzicht | Wie |
|:---|:---|:---|
| Geluid en onderbrekingen | Pratende en bellende collega's halen mensen uit hun concentratie | P01–P06 |
| Eigen oplossingen voor focus | Een koptelefoon filtert geluid en zegt "niet storen" | P01, P03 |
| Meldingen | Ze worden gemist of storen op drukke momenten | P02, P04, P06 |
| Het lichaam vergeten | Lang stilzitten; een herinnering helpt of zou helpen | P01–P03 |
| Een werkplek die tegenwerkt | Losse kabels, zonlicht of een ongebruikt zitsta-bureau | P01–P06 |
| Een rustig signaal mag | Warm, gedempt en traag pulserend licht zou niet storen | P01–P03 |

> "Zonder mijn smartwatch zou ik dat nooit doen." – P02, over rechtstaan

> "Er worden veel meetings gemist hoor, vooral bij de mensen die thuis werken." – P06

Hier zit een spanning: een herinnering helpt om te bewegen, maar is zelf ook een onderbreking. Daarom verschoof de aandacht van *extra* meldingen naar de meldingen zelf.

<p align="center">
  <img src="../img/discovery/user_model_kelly.jpeg" alt="User model Kelly" width="48%">
  <img src="../img/discovery/user_model_jurgen.jpeg" alt="User model Jurgen" width="48%">
</p>
<p align="center"><em>Twee fictieve user models op basis van de interviews met P01 tot P03 (foto's gemaakt met AI)</em></p>

### Literatuur
- **Meldingen kosten focus.** Eén melding vertraagt het denken een zevental seconden, ook als ze niet relevant is (Fournier et al., 2026) [^1].
- **Alles uitzetten werkt niet.** Wie geen meldingen kreeg, ervaarde meer angst om iets te missen. Meldingen drie keer per dag bundelen gaf wel meer aandacht en minder stress (Fitz et al., 2019) [^2].
- **Mensen verschillen.** Vooral wie veel druk voelt om snel te antwoorden, heeft baat bij minder meldingen (Ohly & Bastin, 2023) [^3]. De gebruiker moet dus zelf kunnen kiezen.
- **Privacy telt.** Hoe meer van een e-mail zichtbaar is voor anderen, hoe ongemakkelijker mensen zich voelen (Kim et al., 2019) [^4].

### Benchmark
Producten die goed informeren (smartwatch, telefoon, computer) kunnen erg storend zijn. Rustige producten (papieren agenda, post-it) informeren weinig. *Do Not Disturb* is alles of niets. **Geen enkel product in de benchmark bundelt meldingen én toont ze rustig.**

### Van problemen naar keuze
Elk probleem kreeg een score: hoe goed kan een fysiek én digitaal product het aanpakken, en hoe vaak komt het voor in literatuur en interviews?

<p align="center">
  <img src="../img/discovery/probleemmatrix.png" alt="Staafdiagram met de acht hoogst scorende problemen. Gemiste meldingen staan bovenaan met 0,70" width="85%">
</p>
<p align="center"><em>De acht hoogst scorende problemen uit de probleemmatrix</em></p>

Gemiste meldingen scoren het hoogst, maar het verschil met stilzitten en onderbrekingen door collega's is klein. De scores zijn deels inschattingen, en voor die twee werd geen cijfer in de literatuur gevonden. Er werd voor meldingen gekozen omdat daar de meeste ontwerpkansen zitten: vier van de acht problemen gaan erover. Die keuze blijft een aanname die in de Definition-fase getoetst moet worden.

📄 [Volledig rapport](../reports%20and%20protocols/discovery/RAPPORT%20DISCOVERY.pdf)

## Conclusies & implicaties

> **How might we:** hoe kunnen we meldingen bij bureauwerkers zo bundelen en weergeven dat ze gefocust kunnen doorwerken, zonder belangrijke meldingen te missen?

De belangrijkste designbeslissingen, die de basis vormen voor de [design requirements](design_requirements.md):

| Designbeslissing | Onderbouwing |
|:---|:---|
| Meldingen komen gebundeld binnen | Literatuur, P05 |
| De gebruiker kiest zelf welke meldingen doorkomen en wanneer | Literatuur |
| Belangrijke meldingen gaan niet verloren | P04, P06 |
| Het signaal is een rustig licht in de ooghoek, zonder geluid | P01–P03, literatuur |
| Het product houdt rekening met hoe druk de gebruiker bezig is | P02, literatuur |
| De inhoud van meldingen is niet zichtbaar voor anderen | Literatuur |
| Het product stoort collega's niet | P01–P06 |
| Het past op een bureau en is makkelijk mee te nemen | P03, benchmark |

**Niet meegenomen:** een *Do Not Disturb*-signaal voor collega's, omdat statuslampen dat al doen. Een herinnering om te bewegen blijft een mogelijke uitbreiding.

In de Definition-fase wordt eerst onderzocht welke vorm het best op een bureau past en of een rustig licht opvalt zonder de focus te breken.

[← Methodologie](methodologie.md) · [Definition →](definition.md)

[^1]: Fournier, H., Fournel, A., Osiurak, F., Koenig, O., Pâris, F., Gaujoux, V., & Ringeval, F. (2026). Attention hijacked: How social media notifications disrupt cognitive processing. _Computers in Human Behavior_, 108926. https://doi.org/10.1016/j.chb.2026.108926
[^2]: Fitz, N., Kushlev, K., Jagannathan, R., Lewis, T., Paliwal, D., & Ariely, D. (2019). Batching smartphone notifications can improve well-being. _Computers in Human Behavior, 101_, 84–94. https://doi.org/10.1016/j.chb.2019.07.016
[^3]: Ohly, S., & Bastin, L. (2023). Effects of task interruptions caused by notifications from communication applications on strain and performance. _Journal of Occupational Health, 65_(1), e12408. https://doi.org/10.1002/1348-9585.12408
[^4]: Kim, Y., Fourney, A., & Kamar, E. (2019). Studying preferences and concerns about information disclosure in email notifications. In _The World Wide Web Conference (WWW '19)_ (pp. 874–885). ACM. https://doi.org/10.1145/3308558.3313451
