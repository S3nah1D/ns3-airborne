# Planirana arhitektura

Korijen repozitorija bit će korijen dodatnog modula za ns-3.42 u direktoriju `contrib/airborne`.

| Komponenta | Odgovornost |
| --- | --- |
| Ulazni podaci o kretanju | Zadavanje položaja i pripadajućih vremena korištenjem postojećeg ns-3 modela mobilnosti kada odgovara scenariju |
| Određivanje mogućih veza | Provjera parova aviona i pristupnih stanica prema zadatim pravilima |
| Kontrola topologije | Izbor i ažuriranje aktivnih veza uz ograničenje broja veza |
| Povezivanje s mrežnim modelom | Realizacija aktivnih veza za prenos paketa i ažuriranje rutiranja prema potrebi |
| Saobraćaj i mjerenja | Generisanje i prijem saobraćaja te izvoz dogovorenih pokazatelja |

Postojeće modele mobilnosti koristiti gdje zadovoljavaju potrebe scenarija.

## Planirana struktura izvornog koda

| Putanja | Sadržaj |
| --- | --- |
| model/ | Logika modula i namjenske aplikacije |
| helper/ | Pomoćne klase za postavljanje i konfiguraciju |
| examples/ | Izvršivi scenariji i examples/CMakeLists.txt |
| test/ | Testovi modula |
| CMakeLists.txt | Izvorni fajlovi biblioteke, direktne zavisnosti, zaglavlja, testovi i primjeri |

Predstoji izbor načina predstavljanja veze i kanala te njihovog povezivanja s rutiranjem. Ažuriranje grafa topologije potrebno je povezati s mrežnim uređajima i prenosom paketa kako bi se mogla ispitati stvarna isporuka saobraćaja.

Službene upute: [Dodavanje novog modula u ns-3](https://www.nsnam.org/docs/release/3.42/manual/html/new-modules.html).
