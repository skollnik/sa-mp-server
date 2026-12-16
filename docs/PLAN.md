# Plan projekta / Project plan

## 🇷🇸 Srpski

**Trenutni status:** Faza 4: koraci 4.1 (kuće), 4.2 (garaže), 4.3 (sef, sobe, razgledanje, odeća i ormar), 4.3b (`/kinfo`, mesta za kuće, ormar po kući i magacin, sef kao predmet) i 4.4 (nameštaj) napisani i testirani; korak 4.5 (firme, PROP-6/7) napisan, čeka test vlasnika (ažurirano 2026-11-21)

Oznake sistema (npr. `ACC-1`) objašnjene su u [FEATURES.md](FEATURES.md), odluke su u [DECISIONS.md](DECISIONS.md), a cene u [ECONOMY.md](ECONOMY.md).
Redosled je postavljen tako da svaka faza stoji na prethodnoj. Ništa ne preskačemo dok prethodno ne radi i nije testirano u igri.

### Faza 0: Priprema
- [x] Čišćenje open.mp paketa
- [x] Osnovne odluke (baza, biblioteke, jezik, editor)
- [x] Git + GitHub repo, `.gitignore`
- [x] Instalacija XAMPP-a (MariaDB + phpMyAdmin), vidi [SETUP_MYSQL.md](SETUP_MYSQL.md)
- [x] Preuzimanje pluginova (mysql, sscanf, Pawn.CMD, streamer, bcrypt, crashdetect) i podešavanje `config.json`
- [x] VS Code: build task (Ctrl+Shift+B kompajlira gamemode) i ekstenzija za Pawn
- [x] Kostur gamemode-a (`roleplay.pwn` + `core/`) koji se kompajlira, pokreće i povezuje na bazu

### Faza 1: Jezgro
Cilj: igrač može da se registruje, napravi karakter, igra i izađe, a sve se čuva.
- [x] Sloj za bazu (tabele se prave automatski)
- [x] ACC-1, ACC-2: registracija i login
- [x] ACC-3: pravila servera (bez kviza)
- [x] ADM-7: izuzeci od Ime_Prezime formata (samo vlasnik)
- [x] ACC-4, ACC-5: kreiranje karaktera (pol, godine, nasumičan skin), prvi spawn na aerodromu
- [x] ACC-6: čuvanje podataka (izlazak + na 10 min)
- [x] CHAT-1, CHAT-2, CHAT-3: osnovni RP chat i `/pomoc`
- [x] Dopune logina: poslednja prijava, zaključavanje posle 5 pogrešnih lozinki, `/promenilozinku`, kamera na loginu
- [x] ADM-1, ADM-2, ADM-4, ADM-6 (deo 1): tim (Helper 1–3, Admin 1–6), duty, report, ask, newbie chat, alati, logovi. Vidi [ADMIN.md](ADMIN.md)
- [x] ADM-3 (deo 2): kazne (kick, ban, warn, mute, admin zatvor), provera bana, `/pmspy`
- [x] VIP sistem sa svim komandama i oznakom, vidi [VIP.md](VIP.md)
- [x] Kanali (`/kanali`) za uključivanje i isključivanje chatova i obaveštenja
- [x] AC-1, AC-3, AC-4: serverski novac/HP/armor/oružje, zaštita dijaloga (open.mp), flood zaštita, osnovna detekcija teleporta i brzine

### Faza 2: Svet i ekonomija
- [x] WORLD-6 (deo 1): prve mape, i to opština spolja i parking ispred nje, ograđena auto pijaca, banka spolja i enterijeri opštine, policije, zatvora i banke. Ulazi u enterijere se postavljaju u igri (`/napraviulaz`)
- [x] WORLD-6 (deo 2): bolnica spolja sa parkom ispred nje i enterijer bolnice
- [x] WORLD-1: ulazi i izlazi (F, `/udji`, `/izadji`), admin ih pravi u igri; „mesta“ za šaltere, bankomate i prodavnice
- [x] WORLD-2, WORLD-3, WORLD-7: stvarno vreme, GPS sa upravljačem checkpoint-a, HUD (sat, datum, kvart)
- [x] ECO-1, ECO-2, ECO-4: novac sa logovima, banka, bankomat, transfer, `/daj`
- [x] ACC-7, ACC-8, ACC-10: payday (sa AFK proverom i happy hour), `/stats`, nivoi
- [x] ACC-9: podešavanja (`/podesavanja`: delovi HUD-a i kanali, melodija u `/telefon`; sve se pamti)
- [x] WORLD-4: opština (lična karta); prijava na posao čeka poslove
- [x] INV-1, INV-2: inventar sa slotovima, predmeti, prodavnice 24/7, `/vskin` sa slikama
- [x] PHONE-1, PHONE-2: telefon (pozivi, SMS, kontakti, 911 adminima)
- [x] Ispravke posle testa vlasnika (HUD, lična karta, ID-jevi, bankomat, cigareta, spam, spec)
- [x] HEALTH-5: glad sa trakom
- [x] PHONE-1 (nadogradnja): telefon i SIM kartica odvojeno, kredit i dopuna, meni `/telefon`, javni imenik
- [x] Strelice na vratima, nivo po uobičajenoj formuli, happy hour po broju plata
- [x] HUD od tekstura iz igre (datum na pločici, glad sa ikonom, kvart na pločici, logo sa ID-jem i brojem igrača)
- [x] PIN za bankomat i karticu
- [x] Opklade (kockice, novčić), prošnja, lutrija svakog sata
- [x] Dodaci na telu: prodavnica odeće (`/kupi`), naočare, šeširi, kapa, kačket, ranac i torba, `/dodaci` (fiksni položaji)
- [x] Kockice i novčić se kupuju u 24/7; prošnja se prekida kad igrač ustane ili uđe u vozilo
- [x] Novi HUD: logo gore desno, okrugla oznaka gladi, sat i ostalo dole desno
- [x] Bankovni račun: otvaranje na šalteru uz ličnu kartu, nasumičan PIN, plata bez računa čeka na šalteru

### Faza 3: Vozila i dozvole
- [x] Korak 3.1: VEH-1, VEH-2, VEH-3, VEH-4, VEH-5, VEH-7: lična vozila, tablice, ključ i jedna kopija, motor (N), brava (Y), svetla, hauba, gepek, gorivo i benzinske pumpe, parkiranje, brzinomer, `/dajvozilo`, `/obrisivozilo`, `/resetvozila`
- [x] Dopune 3.1: vozila stalno u svetu, paljenje motora 1,5 s, upaljeno vozilo vozi i igrač bez ključa, VEH-2 registracija i tehnički pregled (mapa u Willowfield-u), admin `/atune`, `/resetvozila` sa odbrojavanjem, `/vinfo`, `/gotoveh`, `/getveh`, `/respawnveh`, `/setgorivo`, `/napravimesto` sa listom
- [x] Tablice u policiji (prve, nove, sopstvene), kamere po gradu sa kaznama (`/kazne`)
- [x] Korak 3.2: ADM-8 auto pijaca (event), prodaja i zamena vozila između igrača (`/ponudi`), sačuvane tablice, VIP mesto za vozilo; admin meniji (`/aigrac`, `/izmenivozilo` i ostali)
- [x] Dopune 3.2: `/atune` u GTA meniju sa strane (vozilo se vidi), admin sopstvene tablice, slobodna i VIP mesta u `/v`, GTA radionice ne menjaju lična vozila; GTA radionice i Pay'n'spray zatvoreni, admin dodatna mesta za vozila (`/setmesta`)
- [x] Korak 3.3: VEH-8 gepek kao inventar (`/gepek`; auto 6, kombi i pikap 12, veliki kamion 20 mesta), kanister od 10 l; GTA radionice i Pay'n'spray zatvoreni kapijama
- [x] Korak 3.4: LIC-1, LIC-2 auto škola i dozvole (`/skola`: teorija 8 pitanja i vožnja po ruti; auto, motor, kamion, brod, letenje, ribolov), zgrada sa tablama u El Coroni, rute menja admin (`/rutaskole`)
- [x] Dopune 3.4: VEH-13 pojas i kaciga (`/pojas`, `/kaciga`), kazna sa kamera i pad na ispitu bez njih; natpis na vozilu za ispit, duža ruta za brod, helikopter na otvorenoj pisti
- [x] Korak 3.5: VEH-6 stanje u procentima, kilometraža i kvar motora; JOB-1 osnova za poslove (`/posao`, `/oprema`, `/otkaz`); JOB-3 mehaničar (popravka na terenu i u radionici, tjuning i farbanje, poziv 555, šlep); servis bez mehaničara; VEH-9 rent-a-car na mapi (`/rent`); VEH-14 natpisi na vozilima; tehnički pregled traži 900 HP
- [x] Korak 3.6: nasumično paljenje motora, pravilo za letelice i brodove; popravka po procentima sa fiksnom cenom, mehaničar zamrznut dok radi; servis letelica i brodova (`hangar`) i njihov tehnički pregled; `/tune` na mestu za tehnički pregled, proba pre plaćanja; natpisi u zagradama; kazne sa kamera za vozila poslova; `/vratirent` iz vozila; 911 i 555 u imeniku
- [x] Korak 3.7: anti-cheat za popravku vozila, `/cw`, zabranjena mesta za `/v parkiraj` (25 m), neon u tjuningu
- [x] Dopune 3.6: radionica 8 m, potvrda za `/servis` i besplatan servis vozila posla; posebni `hangar` i `luka`; mesto `tjuning`; popravka motora ispred haube; motor na ispitu pali kandidat; razmaknut lift za šlep

### Faza 4: Imovina
- [x] Korak 4.1 i 4.2: PROP-1 kuće i PROP-5 garaže
- [x] Korak 4.3: PROP-3 sef i ormar, PROP-2 iznajmljivanje soba, PROP-9 razgledanje kuće, INV-6 odeća; uz to brisanje vozila posle 30 dana neaktivnosti
- [x] Korak 4.3b: `/kinfo`, dodatna mesta za kuće i nameštaj (`/setmesta`), ormar za svaku kuću i magacin, sef kao predmet koji se postavlja mišem
- [x] Korak 4.4: PROP-4 nameštaj (prodavnica `namestaj`, `/namestaj`, postavljanje mišem, prodaja za 50%)
- [x] Dorada 4.4: kolizije iz igre (ColAndreas): nameštaj ne ide kroz zid i ne lebdi; sef kao bankomat
- [ ] PROP-6, PROP-7: firme (korak 4.5 napisan: 24/7, restoran, bar, klub, odeća, benzinska; odeća, benzinska, 24/7 i picerija gotovi; klub je GTA Pig Pen; kafić je terasa kod opštine (firma bez enterijera); oružje sa LIC-3)
- [x] JOB-1, JOB-2: okvir za poslove i kamiondžija (ture sa prikolicom i skill; dostava robe firmama, PROP-8, nije deo posla po odluci vlasnika)
- [x] ADM-5: alati za kreiranje u igri (kapije i vozila frakcija dolaze sa svojim fazama)
- [x] ECO-3: porezi (kuće i firme)

### Faza 5: Frakcije, legalne
- [x] FAC-1 – FAC-6: okvir za frakcije (korak 5.1; sef za predmete dolazi sa oružjem kao predmetom)
- [ ] CHAT-4, CHAT-5: frakcijski chat i oglasi
- [x] HEALTH-1 – HEALTH-4: smrt kao u većini referentnih modova (krevet u bolnici, 50 HP, račun $100); ranjavanje, `/damages` i PK/CK se ne rade (09.12.2026.)
- [ ] LAW-1 – LAW-10: policija, saobraćajna, SWAT (LAW-1 – LAW-6 i LAW-8 urađeni 10.12.2026.; fale alkotest i pauk, dojava pucnjave, uže iz helikoptera)
- [ ] LIC-3: dozvola za oružje, INV-3: oružje kao predmet
- [ ] EMS-1 – EMS-3: hitna i vatrogasci
- [ ] VEH-10, VEH-11: frakcijska vozila, pauk
- [x] GOV-1: vlada (gradska kasa, porez, `/gov`; 08.12.2026.)
- [ ] GOV-2: sud i advokati
- [ ] NEWS-1, ARMY-1: novinari, vojska (frakcije, baze i vozila napravljeni 09.12.2026.; fale `/news`, `/live`, konvoj); TAXI-1 urađen 08.12.2026.; SAJ napravljen 09.12.2026.

### Faza 6: Kriminal
- [ ] CRIME-7: maska
- [ ] CRIME-1: bande i teritorije
- [ ] CRIME-2, CRIME-4: mafije, materijali, oružje
- [ ] CRIME-3: droga, HEALTH-6: efekti
- [ ] CRIME-5, CRIME-6, CRIME-8, CRIME-9, VEH-12: pljačke, otmice, krađa vozila, crno tržište
- [ ] PHONE-3, PHONE-4: govornice, prisluškivanje

### Faza 7: Ostali poslovi i dorade
- [ ] JOB-4: ostali civilni poslovi
- [ ] AC-2: napredni anti-cheat
- [ ] WORLD-5, WORLD-6: kapije, mapiranja
- [ ] CHAT-6 (ako ga odaberemo); HEALTH-5 je urađen u Fazi 2
- [ ] LOG-1: kompletiranje logova

### Faza 8: Kasnije
- [ ] WEB-1: web panel (UCP)
- [ ] Hosting / produkcija

### Otvorena pitanja (za vlasnika)
Pitanja koja moraju da se reše pre faze kojoj pripadaju:

| Faza | Pitanje |
|------|---------|
| ✅ 5 | Taksi: frakcija (odluka 07.12.2026.; ranije je bio posao) |

---

## 🇬🇧 English

**Current status:** Phase 4: steps 4.1 (houses), 4.2 (garages), 4.3 (safe, rooms, viewing, clothes and wardrobe), 4.3b (`/kinfo`, house slots, a wardrobe per house and the stash, the safe as an object) and 4.4 (furniture) written and tested; step 4.5 (businesses, PROP-6/7) written, waiting for the owner's test (updated 2026-11-21)

System IDs (e.g. `ACC-1`) are explained in [FEATURES.md](FEATURES.md), decisions are in [DECISIONS.md](DECISIONS.md), and prices are in [ECONOMY.md](ECONOMY.md).
The order is set so that each phase builds on the previous one. Nothing gets skipped until the previous part works and is tested in-game.

### Phase 0: Preparation
- [x] Clean up the open.mp package
- [x] Core decisions (database, libraries, language, editor)
- [x] Git + GitHub repo, `.gitignore`
- [x] Install XAMPP (MariaDB + phpMyAdmin), see [SETUP_MYSQL.md](SETUP_MYSQL.md)
- [x] Download plugins (mysql, sscanf, Pawn.CMD, streamer, bcrypt, crashdetect) and configure `config.json`
- [x] VS Code: build task (Ctrl+Shift+B compiles the gamemode) and a Pawn extension
- [x] Gamemode skeleton (`roleplay.pwn` + `core/`) that compiles, runs and connects to the DB

### Phase 1: Core
Goal: a player can register, create a character, play and quit, and everything is saved.
- [x] Database layer (tables are created automatically)
- [x] ACC-1, ACC-2: register and login
- [x] ACC-3: server rules (no quiz)
- [x] ADM-7: exemptions from the Firstname_Lastname format (owner only)
- [x] ACC-4, ACC-5: character creation (gender, age, random skin), first spawn at the airport
- [x] ACC-6: data saving (on quit + every 10 min)
- [x] CHAT-1, CHAT-2, CHAT-3: basic RP chat and `/pomoc`
- [x] Login additions: last login, lockout after 5 wrong passwords, `/promenilozinku`, login camera
- [x] ADM-1, ADM-2, ADM-4, ADM-6 (part 1): staff (Helper 1–3, Admin 1–6), duty, reports, ask, newbie chat, tools, logs. See [ADMIN.md](ADMIN.md)
- [x] ADM-3 (part 2): punishments (kick, ban, warn, mute, admin jail), ban check, `/pmspy`
- [x] VIP system with all commands and the tag, see [VIP.md](VIP.md)
- [x] Channels (`/kanali`) for toggling chats and notifications
- [x] AC-1, AC-3, AC-4: server-side money/HP/armour/weapons, dialog protection (open.mp), flood protection, basic teleport and speed detection

### Phase 2: World and economy
- [x] WORLD-6 (part 1): first maps, namely the city hall exterior and the parking in front of it, the fenced car market, the bank exterior and the interiors of the city hall, the police, the prison and the bank. Doors into the interiors are set up in game (`/napraviulaz`)
- [x] WORLD-6 (part 2): the hospital exterior with the park in front of it and the hospital interior
- [x] WORLD-1: doors (F, `/udji`, `/izadji`), created by admins in game; "points" for counters, ATMs and shops
- [x] WORLD-2, WORLD-3, WORLD-7: real time, GPS with a checkpoint manager, HUD (clock, date, district)
- [x] ECO-1, ECO-2, ECO-4: money with logs, bank, ATM, transfers, `/daj`
- [x] ACC-7, ACC-8, ACC-10: payday (with AFK check and happy hour), `/stats`, levels
- [x] ACC-9: settings (`/podesavanja`: HUD parts and channels, the ringtone in `/telefon`; all remembered)
- [x] WORLD-4: city hall (ID card); job sign-up waits for jobs
- [x] INV-1, INV-2: slot inventory, items, 24/7 shops, `/vskin` with pictures
- [x] PHONE-1, PHONE-2: phone (calls, SMS, contacts, 911 to admins)
- [x] Fixes after the owner's test (HUD, ID card, IDs, ATM, cigarette, spam, spectating)
- [x] HEALTH-5: hunger with a bar
- [x] PHONE-1 (upgrade): phone and SIM card bought separately, credit and top-up, a `/telefon` menu, a public directory
- [x] Door arrows, levels by the usual formula, happy hour counted in paydays
- [x] HUD from in-game textures (date on a plate, hunger with an icon, district on a plate, logo with ID and player count)
- [x] ATM and card PIN
- [x] Bets (dice, coin), begging, hourly lottery
- [x] Body accessories: clothing shop (`/kupi`), glasses, hats, a knit hat, a cap, a backpack and a bag, `/dodaci` (fixed places)
- [x] Dice and coin are bought at a 24/7; begging ends when the player stands up or enters a vehicle
- [x] New HUD: a logo top right, a round hunger badge, the clock and the rest bottom right
- [x] Bank account: opened at the counter with an ID card, a random PIN, pay without an account waits at the counter

### Phase 3: Vehicles and licenses
- [x] Step 3.1: VEH-1, VEH-2, VEH-3, VEH-4, VEH-5, VEH-7: personal vehicles, plates, a key and one copy, engine (N), lock (Y), lights, bonnet, boot, fuel and gas stations, parking, speedometer, `/dajvozilo`, `/obrisivozilo`, `/resetvozila`
- [x] 3.1 additions: vehicles always in the world, a 1.5 s engine start, a running vehicle can be driven without a key, VEH-2 registration and technical inspection (a map in Willowfield), admin `/atune`, `/resetvozila` with a countdown, `/vinfo`, `/gotoveh`, `/getveh`, `/respawnveh`, `/setgorivo`, `/napravimesto` with a list
- [x] Plates at the police station (first, new, custom), city cameras with fines (`/kazne`)
- [x] Step 3.2: ADM-8 car market (event), vehicle sales and trades between players (`/ponudi`), kept plates, VIP vehicle slot; admin menus (`/aigrac`, `/izmenivozilo` and others)
- [x] 3.2 additions: `/atune` in GTA's side menu (the vehicle stays in view), admin custom plates, free and VIP slots in `/v`, GTA shops do not change personal vehicles; GTA shops and Pay'n'spray closed, admin extra vehicle slots (`/setmesta`)
- [x] Step 3.3: VEH-8 trunk as inventory (`/gepek`; car 6, van and pickup 12, big truck 20 slots), a 10 l jerry can; GTA shops and Pay'n'spray closed with gates
- [x] Step 3.4: LIC-1, LIC-2 driving school and licenses (`/skola`: an 8-question theory test and a route drive; car, motorbike, truck, boat, flying, fishing), the building with its signs in El Corona, routes edited by admins (`/rutaskole`)
- [x] 3.4 additions: VEH-13 seatbelt and helmet (`/pojas`, `/kaciga`), a camera fine and a failed test without them; a label on the test vehicle, a longer boat route, the helicopter on open tarmac
- [x] Step 3.5: VEH-6 condition in percent, mileage and engine failure; JOB-1 job framework (`/posao`, `/oprema`, `/otkaz`); JOB-3 mechanic (field and workshop repairs, tuning and paint, the 555 call, towing); the workshop service with no mechanic; VEH-9 rent-a-car on the map (`/rent`); VEH-14 vehicle labels; the inspection needs 900 HP
- [x] Step 3.6: a random engine start, the rule for aircraft and boats; repairs by percent at a fixed price, the mechanic frozen while working; the aircraft and boat service (`hangar`) and their inspection; `/tune` on the inspection spot, a trial before paying; labels in brackets; camera fines for job vehicles; `/vratirent` from the vehicle; 911 and 555 in the contacts
- [x] Step 3.7: anti-cheat for vehicle repairs, `/cw`, no-parking spots for `/v parkiraj` (25 m), neon in tuning
- [x] 3.6 additions: an 8 m workshop, a confirmation for `/servis` and a free service for job vehicles; separate `hangar` and `luka`; the `tjuning` spot; engine repairs at the bonnet; the candidate starts the engine on the test; the lift widened for the tow truck

### Phase 4: Property
- [x] Steps 4.1 and 4.2: PROP-1 houses and PROP-5 garages
- [x] Step 4.3: PROP-3 safe and wardrobe, PROP-2 renting rooms, PROP-9 viewing a house, INV-6 clothes; also deleting vehicles after 30 days of inactivity
- [x] Step 4.3b: `/kinfo`, extra house and furniture slots (`/setmesta`), a wardrobe per house and the stash, the safe as an object placed with the mouse
- [x] Step 4.4: PROP-4 furniture (the `namestaj` shop, `/namestaj`, placing with the mouse, selling for 50%)
- [x] 4.4 rework: the game's collision (ColAndreas): furniture does not go through walls or float; the safe like an ATM
- [ ] PROP-6, PROP-7: businesses (step 4.5 written: 24/7, restaurant, bar, club, clothes, gas station; clothes, gas station, 24/7 and pizzeria done; the club is the GTA Pig Pen; the cafe is the terrace by the city hall (a business with no interior); guns with LIC-3)
- [x] JOB-1, JOB-2: job framework and trucker (tours with a trailer and skill; delivering stock to businesses, PROP-8, is not part of the job by the owner's decision)
- [x] ADM-5: in-game creation tools (gates and faction vehicles come with their phases)
- [x] ECO-3: taxes (houses and businesses)

### Phase 5: Legal factions
- [x] FAC-1 – FAC-6: faction framework (step 5.1; the item safe comes with weapons as items)
- [ ] CHAT-4, CHAT-5: faction chat and ads
- [x] HEALTH-1 – HEALTH-4: death as in most reference mods (a hospital bed, 50 HP, a $100 bill); wounding, `/damages` and PK/CK are not made (2026-12-09)
- [ ] LAW-1 – LAW-10: police, traffic police, SWAT (LAW-1 – LAW-6 and LAW-8 done 2026-12-10; the breathalyzer and tow, shot reports and the helicopter rope are missing)
- [ ] LIC-3: weapon license, INV-3: weapons as items
- [ ] EMS-1 – EMS-3: medical and fire
- [ ] VEH-10, VEH-11: faction vehicles, impound
- [x] GOV-1: government (city budget, tax, `/gov`; 2026-12-08)
- [ ] GOV-2: court and lawyers
- [ ] NEWS-1, ARMY-1: news, army (factions, bases and vehicles made 2026-12-09; `/news`, `/live`, convoy missing); TAXI-1 done 2026-12-08; SAJ made 2026-12-09

### Phase 6: Crime
- [ ] CRIME-7: mask
- [ ] CRIME-1: gangs and turfs
- [ ] CRIME-2, CRIME-4: mafias, materials, weapons
- [ ] CRIME-3: drugs, HEALTH-6: effects
- [ ] CRIME-5, CRIME-6, CRIME-8, CRIME-9, VEH-12: robberies, kidnapping, car theft, black market
- [ ] PHONE-3, PHONE-4: payphones, wiretap

### Phase 7: Other jobs and polish
- [ ] JOB-4: other civilian jobs
- [ ] AC-2: advanced anti-cheat
- [ ] WORLD-5, WORLD-6: gates, mappings
- [ ] CHAT-6 (if chosen); HEALTH-5 was done in Phase 2
- [ ] LOG-1: complete logging

### Phase 8: Later
- [ ] WEB-1: web panel (UCP)
- [ ] Hosting / production

### Open questions (for the owner)
Questions that must be answered before the phase they belong to:

| Phase | Question |
|-------|----------|
| ✅ 5 | Taxi: a faction (decided 2026-12-07; it was a job before) |
