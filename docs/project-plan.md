# Plan realizacije

Projekat se realizuje u simulatoru ns-3.42 prema dogovorenom
planu praktičnog dijela.

## Trenutno stanje

Projekat se realizuje u simulatoru ns-3.42.

| Cjelina | Status |
| --- | --- |
| Teorijski model i arhitektura | Završeno |
| Modul i osnovna topologija | Implementirano lokalno, čeka prenos i provjeru |
| AirborneHeader | Implementirano lokalno, čeka prenos i provjeru |
| Vlastite aplikacije | Započeto |
| Mobilnost, FSO veze i dinamička topologija | Planirano |
| OLSR, vlastito i prediktivno rutiranje | Planirano |
| Mjerenja, eksperimenti i validacija | Planirano |

## Raspodjela odgovornosti

Oznake Kolega 1 i Kolega 2 zamijeniti imenima nakon dogovora tima.

| Član | Oblast | Zadaci | SP |
| --- | --- | --- | --- |
| Omar Bašić | Aplikacije, rutiranje, kontroler i integracija | US-01–US-07 | 26 |
| Azel Kuldija | Mobilnost, FSO veze, greške i topologija | US-08–US-14 | 26 |
| Senahid Behmen | GitHub, referentni model, mjerenja i evaluacija | US-15–US-21 | 27 |

Story Points (SP) predstavljaju relativnu složenost zadataka.

## Zadaci

| Oznaka | Zadatak | SP |
| --- | --- | --- |
| US-01 | Završetak vlastitih aplikacija | 3 |
| US-02 | Integracija OLSR rutiranja | 3 |
| US-03 | Implementacija vlastitog algoritma rutiranja | 5 |
| US-04 | Implementacija kros-slojevitog kontrolera | 5 |
| US-05 | Implementacija prediktivnog rutiranja | 5 |
| US-06 | Integracija kompletnog modula | 3 |
| US-07 | Dokumentovanje arhitekture i demonstracija | 2 |
| US-08 | Integracija i konfiguracija 3D mobilnosti | 3 |
| US-09 | Integracija i konfiguracija Gauss-Markov modela | 3 |
| US-10 | Implementacija FSO modela veza | 5 |
| US-11 | Integracija modela grešaka kanala | 3 |
| US-12 | Implementacija dinamičke topologije | 5 |
| US-13 | Testiranje mobilnosti, veza i topologije | 5 |
| US-14 | Dokumentovanje mobilnosti i komunikacijskog modela | 2 |
| US-15 | Organizacija GitHub repozitorija i projekta | 2 |
| US-16 | Analiza i implementacija referentnog modela | 5 |
| US-17 | Implementacija mjerenja mrežnih performansi | 5 |
| US-18 | Vizualizacija simulacije i rezultata | 3 |
| US-19 | Automatizacija simulacijskih scenarija | 5 |
| US-20 | Poređenje s referentnim rezultatima | 5 |
| US-21 | Dokumentovanje rezultata i završni izvještaj | 2 |

Detaljni opisi i kriteriji prihvatanja vode se u GitHub issues.

## Iteracije

| Iteracija | Omar | Azel | Senahid |
| --- | --- | --- | --- |
| 1 — Osnovne komponente | US-01, US-02, US-03 | US-08, US-09, US-10 | US-15, US-16, US-17 |
| 2 — Dinamička mreža | US-04, US-05 | US-11, US-12, US-13 | US-18, US-19 |
| 3 — Završna integracija | US-06, US-07 | US-14 i podrška integraciji | US-20, US-21 |

Datume iteracija i rok predaje tim će naknadno usaglasiti.

## Modeli za evaluaciju

| Model | Opis |
| --- | --- |
| M0 | Približna reprodukcija rada Brown i Sampigethaya |
| M1 | Airborne model s OLSR rutiranjem |
| M2 | Kros-slojevito rutiranje prema trenutnom stanju mreže |
| M3 | Prediktivno kros-slojevito rutiranje |

M0 se poredi s referentnim radom uz dokumentovanje razlika.
M1–M3 porede se pod istim ulaznim uslovima. Pri tumačenju
rezultata uzima se u obzir dostupnost globalnih informacija
centralizovanom kontroleru.

## Zavisnosti i koordinacija

- Prenos postojećeg koda omogućava zajednički razvoj.
- Mobilnost, aplikacije i referentni model mogu se razvijati paralelno.
- Prije povezivanja komponenti dogovoriti interfejse za položaje,
  moguće i aktivne veze, kašnjenja i promjene topologije.
- OLSR i vlastito rutiranje početno provjeriti na statičkim topologijama.
- Konačne eksperimente izvršavati nakon integracije i provjere modula.

## Završetak zadatka

Zadatak je završen kada su ispunjeni njegovi kriteriji prihvatanja,
izmjene uključene u zajedničku granu i evidentirane izvršene provjere.
