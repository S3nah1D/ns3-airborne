# Plan testiranja

Ciljna verzija simulatora je ns-3.42. Izvršavanje testova čeka pristup Ubuntuu.

| Scenarij | Predmet provjere |
| --- | --- |
| Dva nepokretna čvora | Moguća veza određuje se prema dogovorenom pravilu na granici dometa |
| Zasebni dometi zrak–zrak i zrak–zemlja | Svaki par čvorova koristi odgovarajući domet |
| Kontakt pri konstantnoj brzini | Čvorovi ulaze u domet i izlaze iz njega u predvidljivim trenucima, uz uticaj intervala ažuriranja |
| Ograničenje broja veza | Broj aktivnih veza po avionu ostaje unutar zadatog ograničenja |
| Ulazak i izlazak čvorova | Neaktivni čvorovi uklanjaju se iz aktivnih veza i nazivnika pokazatelja |
| Odvojene komponente mreže | Dosegljivost i pokazatelji najveće komponente odgovaraju ručno provjerenom malom grafu |
| Isporuka paketa | Povezana aktivna topologija i važeće rute omogućavaju isporuku saobraćaja |
| Uklanjanje veze | Ponašanje saobraćaja i rutiranja odgovara dokumentovanom postupanju pri prekidu |

Za svaku izvršenu provjeru zabilježiti commit modula, verziju ns-3, ulaze, parametre, naredbu, očekivani i dobijeni rezultat te ishod provjere. Za stohastičke scenarije zabilježiti i sjeme generatora i broj realizacije.

Jedinični testovi obuhvataju proračun i izbor veza. Integracijski scenariji provjeravaju zajednički rad mobilnosti, aktivnih veza, rutiranja i saobraćaja.

Pri poređenju s objavljenim brojčanim rezultatima uskladiti pretpostavke scenarija i definicije pokazatelja. Razlike dokumentovati pri tumačenju trendova.

## Evaluacija i ponovljivost

- M0 porediti s referentnim radom uz navođenje razlika u parametrima i definicijama pokazatelja.
- M1–M3 porediti pod istim ulaznim uslovima.
- Za stohastičke scenarije planirati 20 nezavisnih ponavljanja.
- Prikazati srednje vrijednosti i 95% intervale pouzdanosti.
- Za svako pokretanje sačuvati konfiguraciju, sjeme generatora, broj realizacije, commit i naredbu pokretanja.
- Evidentirati neuspješna pokretanja i razlog neuspjeha.

## Provjera mjerenja

Provjeriti PDR, PLR, throughput, goodput, srednje kašnjenje i jitter na jednostavnom scenariju s poznatim brojem i veličinom paketa. 
Dokumentovati jedinice, interval mjerenja i postupanje sa zaglavljima.

Nakon zaustavljanja izvora ostaviti dovoljno vremena za prijem paketa koji su već u mreži.
