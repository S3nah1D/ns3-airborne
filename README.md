# ns3-airborne

Simulacija mreža komercijalnih aviona, dinamičke topologije optičkih veza i povezanosti sa zemaljskim pristupnim stanicama.

Projekat iz predmeta Simulacija procesa u telekomunikacijskim mrežama (SPTM), Elektrotehnički fakultet Univerziteta u Sarajevu.

## Trenutno stanje

Ciljna verzija simulatora je **ns-3.42**.

Repozitorij sadrži dokumentaciju i organizaciju zadataka. Modul, osnovna topologija i AirborneHeader implementirani su lokalno i čekaju prenos i provjeru. 
Razvoj vlastitih aplikacija je započet.

## Tim

| Član | Odgovornosti |
| --- | --- |
| Omar Bašić | Aplikacije, rutiranje, kros-slojeviti kontroler i integracija |
| Azel Kuldija | Mobilnost, FSO veze, model grešaka i dinamička topologija |
| Senahid Behmen | Organizacija repozitorija, referentni model, mjerenja i evaluacija |

## Planirane funkcionalnosti

- Trodimenzionalna mobilnost aviona i nepokretne zemaljske stanice.
- Modeli ConstantVelocity i Gauss-Markov.
- FSO veze zrak–zrak i zrak–zemlja zasnovane na dometu.
- Model grešaka kanala s podesivim BER-om.
- Dinamička topologija s najviše tri aktivne veze po avionu.
- Vlastite aplikacije AirborneClient i AirborneSink.
- OLSR, kros-slojevito i prediktivno rutiranje.
- Mjerenje PDR-a, PLR-a, throughput-a, goodput-a, kašnjenja i jittera.
- Vizualizacija i automatizovano izvršavanje eksperimenata.
- Referentni scenarij i poređenje rezultata s literaturom.

Tim treba potvrditi algoritam, konfiguraciju saobraćaja, ulazne podatke i vrijednosti parametara. Otvorene odluke navedene su u [pretpostavkama modela](docs/model-assumptions.md).

## Sadržaj repozitorija

| Dokument | Namjena |
| --- | --- |
| [Plan realizacije](docs/project-plan.md) | Faze projekta i kriteriji završetka |
| [Arhitektura](docs/architecture.md) | Planirane komponente i struktura modula |
| [Pretpostavke modela](docs/model-assumptions.md) | Obim, ograničenja i otvorene odluke |
| [Plan testiranja](docs/testing.md) | Planirani scenariji provjere |
| [Upute za saradnju](CONTRIBUTING.md) | Organizacija timskog rada i pregled izmjena |
| [Ulazni podaci](data/README.md) | Porijeklo i priprema podataka |

Korijen repozitorija bit će korijen dodatnog modula u direktoriju `contrib/airborne`. Planirani direktoriji izvornog koda su `model/`, `helper/`, `examples/` i `test/`.

## Lokalno preuzimanje

Iz korijenskog direktorija postojećeg ns-3.42 okruženja pokrenuti:

```bash
git clone https://github.com/S3nah1D/ns3-airborne.git contrib/airborne
```

Upute za izgradnju i pokretanje bit će dodane uz prvi provjereni primjer modula.

## Ponovljivost eksperimenata

Za svaki prikazani eksperiment zabilježiti verziju ns-3, commit modula, ulazne podatke, parametre i tačnu naredbu pokretanja. Za slučajne procese zabilježiti sjeme generatora i broj realizacije. Generisane rezultate čuvati u direktoriju `results/`.

## Licenca

Licenca projekta još nije odabrana.
