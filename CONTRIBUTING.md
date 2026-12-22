# Upute za saradnju

Dokumentaciju, zadatke i opise pull requestova vodimo na bosanskom. Commit poruke pišemo kratko, na engleskom, uz oznake `feat:`, `fix:`, `docs:`, `test:`, `build:`, `refactor:` ili `chore:`.
Nazive klasa, funkcija i drugih identifikatora pišemo na engleskom, prema konvencijama ns-3.42.

Za svaki veći zadatak otvoriti issue s opisom cilja i provjerljivim kriterijima završetka. Odgovornu osobu dodijeliti prema dogovoru tima.

Iz grane `main` napraviti kratkotrajnu radnu granu, npr. `feature/topology-controller`, `fix/link-update` ili `docs/model-assumptions`. Otvoriti pull request s opisom izmjene, povezanim zadatkom i izvršenim provjerama. Zatražiti pregled kolege kada je dostupan.

Izmjene držati usmjerenim na zadatak. Ažurirati dokumentaciju kada se promijene ponašanje ili pretpostavke modela. Jasno označiti šta je planirano, implementirano i potvrđeno eksperimentom.

Kod izmjena koda navesti verziju simulatora i stvarno izvršene naredbe za izgradnju, pokretanje primjera ili testiranje. Provjere koje čekaju izvršenje označiti kao takve. Za dokumentaciju pregledati sadržaj i poveznice.

Sirove rezultate eksperimenata čuvati u `results/`. Odabrane završne grafikone i tabele uključiti uz naredbu i parametre kojima se mogu ponoviti. Za tuđi kod i podatke navesti porijeklo i uslove korištenja.
