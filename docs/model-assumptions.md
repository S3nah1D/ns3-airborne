# Pretpostavke modela i otvorene odluke

## Predviđeni obim

Komercijalni avioni predstavljaju pokretne čvorove. Zemaljske pristupne stanice su stacionarni čvorovi koji omogućavaju pristup zemaljskoj infrastrukturi. Početni model razmatra usmjerene optičke terminale i moguće veze određene udaljenošću, uz zasebne podesive domete zrak–zrak i zrak–zemlja.

Određivanje mogućih veza prema udaljenosti prethodi izboru aktivnih veza. Ograničenje broja veza po avionu primjenjuje se na aktivnu topologiju. Prije implementacije dogovoriti predstavljanje dvosmjernih veza i zauzeća terminala.

## Odluke koje treba potvrditi

| Tema | Potrebna odluka |
| --- | --- |
| Mobilnost | Podaci o letovima, unaprijed zadate tačke putanje ili sintetičke putanje |
| Koordinate | Zajednički kartezijanski sistem, jedinice, konverzija i predstavljanje geometrije Zemlje |
| Aktivnost čvorova | Ulazak, izlazak, nedostajući zapisi, filtriranje prema visini i kraj putanje |
| Veze | Dometi, broj terminala po avionu, ograničenja stanica, kapacitet i kašnjenje |
| Topologija | Algoritam, interval ažuriranja, izbor pri jednakim prioritetima i ponašanje pri prekidu povezanosti |
| Rutiranje | Protokol i reakcija na uspostavljanje i uklanjanje veze |
| Saobraćaj | UDP tokovi, prenos datoteka ili zasebni scenariji za oba slučaja |
| Mjerenja | Definicije pokazatelja, nazivnici omjera, intervali mjerenja i neuspješni prenosi |

Vrijednosti iz literature predstavljaju prijedloge za postavke eksperimenata do njihovog usvajanja i navođenja izvora.

## Ograničenja optičkog modela zasnovanog na dometu

Prag udaljenosti pojednostavljuje dostupnost optičke veze. Poravnanje terminala, vrijeme usmjeravanja, atmosfersko slabljenje i zaklanjanje trupom aviona zahtijevaju dodatno modeliranje. Za svaki eksperiment navesti obuhvaćene efekte.

Periodično ažuriranje topologije može propustiti kontakte kraće od intervala ažuriranja. Taj uticaj provjeriti scenarijem s unaprijed poznatim vremenom kontakta.

Dosegljivost u grafu, postavljene rute i uspješna isporuka paketa zasebni su pokazatelji. Veza koja zadovoljava uslov udaljenosti može ostati neaktivna zbog ograničenog broja terminala.
