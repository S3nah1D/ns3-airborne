# Plan realizacije

Ciljna verzija simulatora je ns-3.42. Početno okruženje je Ubuntu, uz predstojeću provjeru instalacije i alata.

| Faza | Rezultati rada | Kriteriji završetka |
| --- | --- | --- |
| M1 — Priprema repozitorija i modula | Dokumentacija, CMake konfiguracija i minimalni primjer | Modul se uspješno gradi i primjer pokreće na ns-3.42, uz zabilježene naredbe |
| M2 — Mobilnost i topologija | Ulazne putanje, moguće veze, izbor aktivnih veza i periodično ažuriranje | Deterministički scenariji potvrđuju promjene veza i ograničenje broja veza |
| M3 — Saobraćaj i mjerenja | Aplikacije, povezivanje s rutiranjem i izvoz rezultata | Povezan scenarij isporučuje saobraćaj, a mjerenja odgovaraju očekivanim vrijednostima |
| M4 — Evaluacija i završna verzija | Konfiguracije eksperimenata, grafikoni, izvještaj i izdanje | Odabrani eksperimenti ponovljivi su iz zabilježenih ulaza i naredbi |

## Naredni zadaci

- Provjeriti alate na Ubuntuu i instalaciju ns-3.42.
- Kreirati osnovne fajlove modula u `contrib/airborne` i registrovati minimalni primjer.
- Dogovoriti podatke o kretanju, algoritam topologije, saobraćaj i obim eksperimenata.
- Otvoriti GitHub zadatke s odgovornim osobama i kriterijima završetka.
- Dodati automatizovanu provjeru izgradnje nakon potvrde lokalnih naredbi.

Završetak faze potvrđuje se ispunjavanjem njenih kriterija i zapisom o izvršenim provjerama.
