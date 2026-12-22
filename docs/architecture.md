# Planirana arhitektura

Korijen repozitorija bit će korijen dodatnog modula za ns-3.42 u direktoriju `contrib/airborne`.

Tabela prikazuje planiranu arhitekturu. Implementirane komponente i njihovi interfejsi bit će potvrđeni nakon prenosa i pregleda koda.

| Komponenta | Odgovornost |
| --- | --- |
| AirborneHeader | Serijalizacija i deserijalizacija projektnog zaglavlja |
| AirborneClient / AirborneSink | Generisanje i prijem saobraćaja |
| Pomoćne klase | Postavljanje i konfiguracija aplikacija i modula |
| Modeli mobilnosti | Položaji i kretanje aviona te nepokretne zemaljske stanice |
| FSO model veza | Moguće A2A/A2G veze, domet, kapacitet i propagacijsko kašnjenje |
| Model grešaka | Odbacivanje paketa prema konfigurisanom BER-u |
| Upravljač topologije | Izbor i ažuriranje aktivnih veza uz ograničenje broja terminala |
| Rutiranje | OLSR i vlastiti algoritam za određivanje ruta |
| Kros-slojeviti kontroler | Ažuriranje ruta prema trenutnom ili predviđenom stanju mreže |
| Mjerenja | Prikupljanje statistike, CSV izvoz i priprema rezultata |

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
