# Ekonomija / Economy

## 🇷🇸 Srpski

### Principi
- **Cene su vezane za stvarni život** (američke cene u $). Igrač tako intuitivno zna šta je jeftino, a šta skupo.
- **Svaka cena se meri satima rada.** Osnova je prosečna zarada od ~$1.000–1.500 po satu aktivnog rada.
- **Vozila su retka.** Nema stalnog salona. Admin povremeno otvara auto pijacu sa **novim** vozilima u ograničenom broju (npr. 1–2 komada od svakog modela). Ko kupi, kupio je. Posle toga vozila menjaju vlasnika samo **trgovinom između igrača**, po ceni oko koje se dogovore.
- **Novac mora i da izlazi iz igre** (porezi, gorivo, popravke, kazne, takse), inače dolazi do inflacije.
- Ovo je početni predlog. Svi iznosi će u kodu stajati na jednom mestu, a balansiraćemo ih tokom testiranja. Ako ukupan novac na serveru naglo raste, dodajemo troškove.

### Zarada
| Izvor | Iznos |
|-------|-------|
| Jednostavni poslovi (dostava, smetlar, ribar...) | ~$800–1.200 po satu |
| Stručni poslovi (mehaničar, kamiondžija...) | ~$1.200–2.000 po satu |
| Kamiondžija po turi (skill 1; svaki nivo +10%, do +40%) | po LS-u $200, Las Venturas $450, San Fierro $550 (admin menja, `/ture`) |
| Plata u legalnoj frakciji (payday, uz bar 15 min dužnosti od prošle plate) | $1.000 / 1.400 / 1.800 / 2.200 / 2.600 / $3.000 po ranku 1–6; bande i mafije nemaju platu |
| Gradska kasa | Prima porez na kuće i firme, kazne sa kamera i policije, kaucije, bolničke račune, ličnu kartu, dozvole, registraciju i tablice; isplaćuje plate legalnih frakcija (bez novca u kasi nema plate); početno $100.000; porez 50–150% osnovice po izboru gradonačelnika |
| Sef frakcije | Novac ostavljaju članovi, uzima samo lider; država ništa ne dodaje |
| Taksi | Putnik plaća vozaču cenu koju vozač postavi ($1–50) kad uđe i ponovo na svakih 15 s vožnje; plate od države nema |
| Socijalna pomoć, nezaposleni (payday) | $100 |
| Kamata na banku (payday) | 0.05% stanja, najviše $250 |
| Payday | Na svaki pun sat, ako je igrač od prošle plate bio aktivan bar 30 min; uplata ide na račun |
| Transfer na drugi račun | Od nivoa 2, provizija 1%; bankomat isplaćuje najviše $10.000 odjednom |
| Opklada (kockice, novčić) | Ulog $10–$5.000 po igraču, od nivoa 2; pobednik uzima oba uloga, nerešeno vraća uloge |
| Prošnja | Do nivoa 4; jedno davanje $1–$100, jedan davalac najviše $100 dnevno istom prosjaku, prosjak najviše $1.000 dnevno |
| Lutrija | Tiket $50, broj 1–50, jedan tiket po igraču; izvlačenje svakog sata; 70% ide u fond, 30% nestaje iz igre (kasnije u državnu kasu) |

### Startni paket
- **$2.000 keš + $3.000 koji čekaju na šalteru banke = $5.000.** Novi igrač nema račun: $3.000 podiže na šalteru ili mu prelaze na račun kad ga otvori (besplatno, uz ličnu kartu). To pokriva vozačku, telefon i hranu, ali ne i vozilo.

### Svakodnevne stvari
| Stvar | Cena |
|-------|------|
| Voda / sok / pivo (traka gladi +5) | $2 / $3 / $5 |
| Hamburger / pica (traka gladi +30 / +40) | $10 / $15 |
| Cigarete (kutija, 20 komada) / upaljač | $12 / $3 |
| Gorivo (benzinska pumpa, `/gorivo`) | $3 po litru: motor 15 l ($45), auto 55 l ($165), kamion, autobus, brod i letelica 100 l ($300); pun rezervoar traje oko 45 min vožnje |
| Tehnički pregled i registracija (`/registruj`, 60 dana) | motor $500, auto $1.000, kamion, autobus, brod i letelica $2.000; bicikl se ne registruje |
| Tablice (policija, `/tablice`) | prve $300, nove nasumične $1.500, sopstvena $60.000 (Gold VIP $30.000) |
| Kazne sa kamera (`/kazne`, opština ili policija) | brzina do 20 km/h preko $150, do 40 km/h $400, više $800; neregistrovano vozilo $500; vožnja bez pojasa ili kacige $200 |
| Policija | kazna `/kazna` $1–300 (igrač prihvata); hapšenje: kazna $50–2000 (naplati se koliko igrač nosi), zatvor 1–30 min, kaucija $0–5000 |
| Bolnički račun | $100 posle smrti, kad igrač ustane iz kreveta; plaća se i bez novca (gotovina ide u minus), novac ide u gradsku kasu |
| Kanister (prazan, 24/7) / punjenje na pumpi (do 10 l, $3 po litru) | $50 / do $30 |
| Telefon (aparat) | $500 |
| SIM kartica (nasumičan broj) | $50 |
| Izbor svog broja (besplatno za Silver i Gold VIP i admine) | +$2.000 |
| Kredit: SMS / minut poziva / pretraga javnog imenika | $1 / $2 / $2 |
| Dopuna kredita (24/7 gotovinom ili sa računa preko telefona; najviše $500 na kartici) | $10, $20, $50, $100 |
| Prva pomoć (leči do 75 HP) | $150 |
| Otvaranje bankovnog računa (uz ličnu kartu, dobija se kartica i PIN) / novi PIN | besplatno / $50 |
| Kockice / novčić (za opklade, ne troše se) | $20 / $5 |
| Naočare (3 vrste, prodavnica odeće) | $150 / $200 / $250 |
| Zimska kapa / kačket / panama šešir / polucilindar | $150 / $200 / $300 / $350 |
| Kaciga (crna, crvena, bela; prodavnica odeće) | $150 |
| Odeća (skin; obuče se odmah ili ide u kesu u inventaru) | $500 |
| Rent-a-car po satu (1–3 sata unapred): bicikl / Faggio / auto | $20 / $80 / $200 |
| Popravka kod mehaničara na terenu (do 60%) | $20 po procentu |
| Popravka kod mehaničara u radionici (do traženog procenta, karoserija srazmerno) | $15 po procentu |
| Pukla guma (uz popravku ili servis) | $50 po gumi |
| Mehaničar od popravke dobija 60%, ostatak su delovi (izlazi iz igre) | |
| Servis do 100% kad nema mehaničara (izlazi iz igre) | $20 po procentu |
| Servis vozila posla (radnik na smeni) | besplatno |
| Tjuning kod mehaničara (mehaničar dobija 30%, ostatak izlazi iz igre): svetla i otvori $300, krov i auspuh $500, hauba i branici $600, pragovi $700, spojler i stereo $800, felne $1.200, hidraulika $3.000, nitro x2 / x5 / x10 $1.500 / $3.000 / $5.000, zaštite $400 | |
| Farbanje / paintjob kod mehaničara | $300 / $1.500 |
| Neon kod mehaničara (Gold VIP upola) | $5.000 ($2.500) |
| Torba / ranac | $400 / $600 |
| Lična karta (opština) | $50 |
| Radio | $700 |
| Alat (kit za popravku) | $300 |
| Uže | $50 |
| Maska (crno tržište) | $2.000 |
| Bolnica (lečenje posle smrti) | $500 |
| Otkup vozila sa pauka | $750 |
| Kirija za sobu (payday) | ~$50 (postavlja vlasnik) |

### Dozvole
Auto škola (`/skola`): cena se plaća pre teorije, a posle pada ponovo. Uslovi: motor i auto nivo 1, kamion nivo 3 i dozvola za auto, brod nivo 3, letenje nivo 5; ribolov bez testa.

| Dozvola | Cena |
|---------|------|
| Ribolov | $250 |
| Motor | $1.000 |
| Auto | $1.500 |
| Kamion | $5.000 |
| Brod | $7.500 |
| Oružje | $15.000 |
| Letenje | $50.000 |

### Oružje (legalno, uz dozvolu)
| Oružje | Cena |
|--------|------|
| Palica | $100 |
| Nož | $300 |
| Pištolj 9mm | $3.000 |
| Desert Eagle | $8.000 |
| Pumparica | $10.000 |
| Municija (pakovanje) | $100–400 |

### Vozila na auto pijaci (nova, ograničen broj komada)
| Kategorija | Primeri | Cena |
|------------|---------|------|
| Bicikli | BMX, Bike, Mountain Bike | $300–1.500 |
| Skuter | Faggio | $3.500 |
| Jeftini automobili | Perennial, Clover, Manana, Previon, Tampa, Glendale | $12.000–20.000 |
| Srednja klasa | Premier, Sentinel, Stratum, Elegant, Washington, Merit | $25.000–45.000 |
| SUV i pickup | Huntley, Landstalker, Rancher, Sadler, Yosemite | $35.000–70.000 |
| Motori | Freeway $18.000, PCJ-600 $25.000, FCR-900 $30.000, NRG-500 $90.000 | $18.000–90.000 |
| Sportski | Elegy, Jester, ZR-350, Buffalo, Banshee, Comet, Super GT | $80.000–200.000 |
| **Top 5** | Sultan $350.000, Cheetah $450.000, Bullet $550.000, Turismo $700.000, Infernus $900.000 | $350.000–900.000 |

**Trgovina između igrača:** prodaja ide preko komande (prodavac zadaje cenu, kupac prihvata), pa je razmena novca i vozila sigurna. Država uzima **taksu od 5%** na prenos vlasništva: prodavac dobija 95% cene, a kod zamene taksu od doplate plaća onaj ko je prima. Najmanja cena je $1.000. Na pijaci se plaća cela cena gotovinom ili sa računa, a novo vozilo dobija pola rezervoara.

### Nekretnine
| Tip | Cena |
|-----|------|
| Mala kuća ili stan (nivo 3) | $50.000–80.000 |
| Srednja kuća (nivo 5) | $120.000–200.000 |
| Velika kuća ili vila (nivo 8) | $300.000 i više |

Tačnu cenu i nivo svake kuće admin određuje kad je pravi. Prodaja državi vraća **70%** cene. Ako vlasnik ne uđe na server **30 dana**, kuća se vraća na prodaju, a vlasnik dobija **50%** cene na račun u banci. Prodaja drugom igraču ide preko `/ponudi`, uz taksu od 5%.

- **Sef** u kući: **$5.000** (kupuje se u `/kuca`). Novac bez ograničenja, predmeti 10 / 20 / 30 po veličini kuće. Kad se kuća oduzme, novac iz sefa ide vlasniku u banku, a predmeti u magacin (uzimaju se iz ormara u sledećem domu).
- **Nameštaj:** kreveti $800, kaučevi i fotelje $600, elektronika $500, kupatilo $450, kuhinja $400, ormari i police $350, stolovi $300, stolice $200, svetla $150, dekoracija $100 po komadu. Prodaja vraća **50%**; pri prodaji kuće državi ili oduzimanju država otkupljuje nameštaj i sef za 50% vrednosti (na račun), a kuća se vraća na prodaju bez njih, a pri prodaji igraču nameštaj ide uz kuću.
- **Izdavanje soba:** 1 / 2 / 3 sobe po veličini kuće, kirija od **$0 do $300** po plati (vlasnik bira; $0 je za porodicu i prijatelje). Prva kirija se plaća odmah, posle na svakoj plati koju stanar dobije: sa računa, pa iz džepa; bez novca stanar se iseljava. Kirija ide vlasniku na račun; kad vlasnik iseli stanara, vraća mu poslednju plaćenu kiriju.
- **Vozilo** čiji vlasnik ne uđe na server **30 dana** briše se, a vlasnik dobija **50%** plaćene cene na račun (cena sa pijace ili iz `/ponudi`; vozilo od admina $0). Posle 14 dana vozilo se samo ne prikazuje.

| Mala firma (24/7, bar) | $250.000–500.000 |
| Velika firma (benzinska, klub) | $750.000–1.500.000 |

**Firme:** tačnu cenu svake firme određuje admin. Za firmu treba **nivo 6**, najviše 1 po igraču (admin može dati još do 5, `/setmesta firme`). Kupljena od države dolazi sa pola od svakog artikla. Vlasnik postavlja jednu cenu za celu firmu, od **50% do 200%** državne cene. Roba se drži po artiklu: do **100 komada** svakog (gorivo do 10.000 l). Svaka prodaja ide u kasu i troši jedan komad tog artikla (gorivo: litar). Vlasnik bira artikal i količinu, a komad košta **35%** državne cene tog artikla (telefon $175, viski $4,20, hamburger $3,50) i stiže odmah, plaća se iz kase. Firma bez vlasnika prodaje po državnoj ceni i nikad ne ostaje bez robe. Prodaja državi vraća **70%**; vlasnik koji ne uđe **30 dana** gubi firmu i dobija **50%** i novac iz kase na račun. Prodaja igraču ide preko `/ponudi`, uz taksu 5% (kasa prazna, bez duga za porez). Ulaznica u klub: **$0–500**, ide u kasu.

| Restoran | Cena | Glad |
|---|---|---|
| Mali / srednji / veliki meni | $8 / $14 / $20 | +30 / +55 / +85 (i malo zdravlja) |
| Sok, kafa | $3 | +5 |

| Bar | Cena | | Klub | Cena |
|---|---|---|---|---|
| Pivo | $5 | | Pivo | $8 |
| Vino | $8 | | Koktel | $15 |
| Viski | $12 | | Viski | $15 |
| Sok | $3 | | Energetsko piće | $6 |
| Kikiriki | $4 | | Sok | $5 |

### Porezi i troškovi (payday)
- Kuća: 0.02% vrednosti (kuća od $150.000 plaća $30), na svaku platu vlasnika sa računa, prvo stari dug pa porez; ostatak je dug. Kuća sa dugom ne može da se proda kroz `/ponudi`, a prodaja državi je umanjena za dug. Dug veći od 1% vrednosti (kod kuće od $150.000 to je $1.500): država oduzima kuću, a vlasnik dobija 50% vrednosti umanjeno za dug.
- Vozila ne plaćaju porez (retko u referentnim modovima; odluka vlasnika 05.12.2026.).
- Firma: 0.05% vrednosti (firma od $500.000 plaća $250), na svaku platu vlasnika: iz kase, pa sa računa, a ostatak je dug. Dug veći od 1% vrednosti (kod firme od $500.000 to je $5.000, oko 20 neplaćenih plata): država oduzima firmu, a vlasnik dobija 50% vrednosti umanjeno za dug.

### Šta to znači u praksi (uz ~$1.200 po satu)
| Cilj | Potrebno vreme rada |
|------|---------------------|
| Jeftin auto ($12.000–20.000) | ~10–17 h |
| Mala kuća ($50.000–80.000) | ~40–70 h |
| Srednja kuća ($120.000–200.000) | ~100–170 h |
| Sportski auto ($80.000–200.000) | ~65–170 h |
| Sultan ($350.000) | ~290 h |
| Infernus ($900.000) | ~750 h |

### Nivoi
- 1 respect poen se dobija na svaki payday (svaki sat igre).
- Za prelaz sa nivoa N na N+1 potrebno je **(N+1) × 4** poena, kao na većini servera: 1→2 za 8 h, 2→3 za 12 h, 3→4 za 16 h, 4→5 za 20 h (ukupno 56 h do nivoa 5).
- Happy hour (`/happyhour [broj plata]`, menadžment): naredne plate (1–12) donose duplu platu i dupli respect.

| Nivo | Otključava |
|------|------------|
| 1 | Posao, vozačka dozvola, telefon |
| 2 | Lično vozilo, ulazak u legalne frakcije |
| 3 | Kuća, ulazak u ilegalne organizacije |
| 5 | Dozvola za oružje |
| 6 | Firma |

### Ograničenja
- Najviše **2 lična vozila** po igraču.
- Najviše **1 kuća** (Silver i Gold VIP 2; kad VIP istekne kuće ostaju, ali nova ne može dok je igrač na limitu) i **1 firma** po igraču (admin može dati dodatna mesta, `/setmesta`).

---

## 🇬🇧 English

### Principles
- **Prices are anchored to real life** (US prices in $). Players intuitively know what is cheap and what is expensive.
- **Every price is measured in hours of work.** The baseline is an average income of ~$1,000–1,500 per hour of active work.
- **Vehicles are rare.** There is no permanent dealership. An admin occasionally opens a car market with **new** vehicles in limited stock (e.g. 1–2 units of each model). First come, first served. After that, vehicles only change hands through **player-to-player trades**, at whatever price the players agree on.
- **Money must also leave the game** (taxes, fuel, repairs, fines, fees), otherwise inflation follows.
- This is an initial proposal. All amounts will live in one place in the code, and we will balance them during testing. If the total money on the server grows sharply, we add more costs.

### Income
| Source | Amount |
|--------|--------|
| Simple jobs (delivery, garbage, fishing...) | ~$800–1,200 per hour |
| Skilled jobs (mechanic, trucker...) | ~$1,200–2,000 per hour |
| Trucker per tour (skill 1; each level +10%, up to +40%) | around LS $200, Las Venturas $450, San Fierro $550 (admins change it, `/ture`) |
| Legal faction salary (payday, with at least 15 min on duty since the last one) | $1,000 / 1,400 / 1,800 / 2,200 / 2,600 / $3,000 by rank 1–6; gangs and mafias get none |
| City budget | Takes the house and business tax, camera and police fines, bail, hospital bills, the ID card, licenses, registration and plates; pays the legal factions' salaries (no money in it, no salary); starts at $100,000; tax 50–150% of the base as the mayor picks |
| Faction safe | Members leave money, only the leader takes it; the state adds nothing |
| Taxi | The passenger pays the driver the price the driver sets ($1–50) on getting in and again every 15 s of the ride; no state salary |
| Welfare, unemployed (payday) | $100 |
| Bank interest (payday) | 0.05% of balance, max $250 |
| Payday | Every full hour, if the player was active for at least 30 min since the last one; paid into the bank |
| Transfer to another account | From level 2, 1% fee; an ATM pays out at most $10,000 at once |
| Bet (dice, coin) | Stake $10–$5,000 per player, from level 2; the winner takes both stakes, a tie returns them |
| Begging | Up to level 4; one gift $1–$100, one giver at most $100 a day to the same beggar, a beggar at most $1,000 a day |
| Lottery | Ticket $50, number 1–50, one ticket per player; a draw every hour; 70% goes into the fund, 30% leaves the game (later the state treasury) |

### Starter pack
- **$2,000 cash + $3,000 waiting at the bank counter = $5,000.** A new player has no account: the $3,000 is picked up at the counter or moves into the account once it is opened (free, with an ID card). That covers a driving license, a phone and food, but not a vehicle.

### Everyday items
| Item | Price |
|------|-------|
| Water / juice / beer (hunger bar +5) | $2 / $3 / $5 |
| Burger / pizza (hunger bar +30 / +40) | $10 / $15 |
| Cigarettes (pack of 20) / lighter | $12 / $3 |
| Fuel (gas station, `/gorivo`) | $3 per litre: motorbike 15 l ($45), car 55 l ($165), truck, bus, boat and aircraft 100 l ($300); a full tank lasts about 45 min of driving |
| Technical inspection and registration (`/registruj`, 60 days) | motorbike $500, car $1,000, truck, bus, boat and aircraft $2,000; bicycles are not registered |
| Plates (police, `/tablice`) | first $300, new random $1,500, custom $60,000 (Gold VIP $30,000) |
| Camera fines (`/kazne`, city hall or police) | speeding up to 20 km/h over $150, up to 40 km/h $400, more $800; unregistered vehicle $500; driving without a seatbelt or helmet $200 |
| Police | ticket `/kazna` $1–300 (the player accepts); arrest: a fine of $50–2000 (what the player carries is taken), 1–30 min of jail, bail of $0–5000 |
| Hospital bill | $100 after death, when the player gets up from the bed; paid even without the money (cash goes below zero), the money goes to the city budget |
| Jerry can (empty, 24/7) / filling at a pump (up to 10 l, $3 per litre) | $50 / up to $30 |
| Phone (device) | $500 |
| SIM card (random number) | $50 |
| Picking your own number (free for Silver and Gold VIP and admins) | +$2,000 |
| Credit: SMS / call minute / public directory search | $1 / $2 / $2 |
| Credit top-up (24/7 in cash or from the bank account through the phone; at most $500 on the card) | $10, $20, $50, $100 |
| First aid kit (heals up to 75 HP) | $150 |
| Opening a bank account (with an ID card; comes with a card and a PIN) / a new PIN | $100 / $50 |
| Dice / coin (for bets, not used up) | $20 / $5 |
| Glasses (3 kinds, clothing shop) | $150 / $200 / $250 |
| Knit hat / cap / panama hat / bowler | $150 / $200 / $300 / $350 |
| Helmet (black, red, white; clothing shop) | $150 |
| Clothes (a skin; worn right away or put in a bag in the inventory) | $500 |
| Rent-a-car per hour (1–3 hours ahead): bicycle / Faggio / car | $20 / $80 / $200 |
| Field repair at the mechanic (up to 60%) | $20 per percent |
| Workshop repair at the mechanic (up to the asked percent, body in proportion) | $15 per percent |
| Popped tyre (with a repair or the service) | $50 per tyre |
| The mechanic keeps 60% of a repair, the rest are parts (leaves the game) | |
| The service to 100% when no mechanic is working (leaves the game) | $20 per percent |
| The service of a job vehicle (its worker on duty) | free |
| Tuning at the mechanic (the mechanic gets 30%, the rest leaves the game): lights and vents $300, roof and exhaust $500, hood and bumpers $600, side skirts $700, spoiler and stereo $800, wheels $1,200, hydraulics $3,000, nitro x2 / x5 / x10 $1,500 / $3,000 / $5,000, guards $400 | |
| Paint / paintjob at the mechanic | $300 / $1,500 |
| Neon at the mechanic (Gold VIP half) | $5,000 ($2,500) |
| Bag / backpack | $400 / $600 |
| ID card (city hall) | $50 |
| Radio | $700 |
| Toolkit (repair kit) | $300 |
| Rope | $50 |
| Mask (black market) | $2,000 |
| Hospital (treatment after death) | $500 |
| Impound release fee | $750 |
| Room rent (payday) | ~$50 (set by the owner) |

### Licenses
Driving school (`/skola`): the price is paid before the theory and again after a fail. Requirements: motorbike and car level 1, truck level 3 and a car license, boat level 3, flying level 5; fishing without a test.

| License | Price |
|---------|-------|
| Fishing | $250 |
| Motorbike | $1,000 |
| Car | $1,500 |
| Truck | $5,000 |
| Boat | $7,500 |
| Weapon | $15,000 |
| Flying | $50,000 |

### Weapons (legal, with a license)
| Weapon | Price |
|--------|-------|
| Bat | $100 |
| Knife | $300 |
| 9mm pistol | $3,000 |
| Desert Eagle | $8,000 |
| Shotgun | $10,000 |
| Ammo (pack) | $100–400 |

### Vehicles at the car market (new, limited stock)
| Category | Examples | Price |
|----------|----------|-------|
| Bicycles | BMX, Bike, Mountain Bike | $300–1,500 |
| Scooter | Faggio | $3,500 |
| Cheap cars | Perennial, Clover, Manana, Previon, Tampa, Glendale | $12,000–20,000 |
| Mid-range | Premier, Sentinel, Stratum, Elegant, Washington, Merit | $25,000–45,000 |
| SUVs and pickups | Huntley, Landstalker, Rancher, Sadler, Yosemite | $35,000–70,000 |
| Motorbikes | Freeway $18,000, PCJ-600 $25,000, FCR-900 $30,000, NRG-500 $90,000 | $18,000–90,000 |
| Sports | Elegy, Jester, ZR-350, Buffalo, Banshee, Comet, Super GT | $80,000–200,000 |
| **Top 5** | Sultan $350,000, Cheetah $450,000, Bullet $550,000, Turismo $700,000, Infernus $900,000 | $350,000–900,000 |

**Player-to-player trades:** a sale goes through a command (the seller sets the price, the buyer accepts), so the money/vehicle exchange is safe. The state takes a **5% fee** on the ownership transfer: the seller gets 95% of the price, and in a trade the fee on the surcharge is paid by whoever receives it. The lowest price is $1,000. At the market the whole price is paid in cash or from the account, and a new vehicle comes with half a tank.

### Property
| Type | Price |
|------|-------|
| Apartment / trailer | $60,000–90,000 |
| Small house or flat (level 3) | $50,000–80,000 |
| Medium house (level 5) | $120,000–200,000 |
| Large house or mansion (level 8) | $300,000 and up |
| Villa | $1,500,000–3,000,000 |
| Small business (24/7, bar) | $250,000–500,000 |
| Large business (gas station, club) | $750,000–1,500,000 |

**Businesses:** the admin sets each business's price. A business needs **level 6**, at most 1 per player (an admin can give up to 5 more, `/setmesta firme`). Bought from the state, it comes with half of every item. The owner sets one price for the whole business, from **50% to 200%** of the state price. Stock is kept per item: up to **100 pieces** of each (fuel up to 10,000 l). Every sale goes into the till and uses one piece of that item (fuel: a litre). The owner picks the item and the amount, and a piece costs **35%** of that item's state price (a phone $175, whisky $4.20, a burger $3.50) and arrives at once, paid from the till. A business without an owner sells at the state price and never runs out. Selling to the state returns **70%**; an owner away **30 days** loses the business and gets **50%** and the till's money in the bank. Selling to a player goes through `/ponudi` with a 5% fee (empty till, no tax debt). The club entry fee: **$0–500**, into the till.

| Restaurant | Price | Hunger |
|---|---|---|
| Small / medium / large meal | $8 / $14 / $20 | +30 / +55 / +85 (and a little health) |
| Juice, coffee | $3 | +5 |

| Bar | Price | | Club | Price |
|---|---|---|---|---|
| Beer | $5 | | Beer | $8 |
| Wine | $8 | | Cocktail | $15 |
| Whisky | $12 | | Whisky | $15 |
| Juice | $3 | | Energy drink | $6 |
| Peanuts | $4 | | Juice | $5 |

Each house's price and level are set by the admin who makes it. Selling to the state returns **70%**. An owner away **30 days** loses the house and gets **50%** of the price in the bank. Selling to a player goes through `/ponudi` with a 5% fee.

- **Safe** in a house: **$5,000** (bought in `/kuca`). Unlimited money, 10 / 20 / 30 items by house size. When the house is taken, the safe's money goes to the owner's bank and the items to the stash (taken from the wardrobe in the next home).
- **Furniture:** beds $800, sofas and armchairs $600, electronics $500, bathroom $450, kitchen $400, cabinets and shelves $350, tables $300, chairs $200, lights $150, decoration $100 per piece. Selling gives back **50%**; when the house is sold to the state or taken, the state buys back the furniture and the safe for 50% of their value (to the bank) and the house goes back on sale without them, and when sold to a player the furniture goes with the house.
- **Renting rooms:** 1 / 2 / 3 rooms by house size, rent **$0 to $300** per payday (the owner picks; $0 is for family and friends). The first rent is paid at once, then on every payday the tenant gets: from the bank, else from cash; without money the tenant moves out. The rent goes to the owner's bank; an owner who evicts a tenant gives back the last rent paid.
- A **vehicle** whose owner is away **30 days** is deleted, and the owner gets **50%** of the price paid in the bank (the market or `/ponudi` price; an admin-given vehicle $0). After 14 days the vehicle is only hidden.

### Taxes and upkeep (payday)
- House: 0.02% of value (a $150,000 house pays $30), on every owner's payday from the bank, the old debt first and then the tax; the rest is a debt. A house with a debt cannot be sold through `/ponudi`, and a sale to the state is less the debt. A debt above 1% of value ($1,500 for a $150,000 house): the state takes the house and the owner gets 50% of the value less the debt.
- Vehicles pay no tax (rare in the reference mods; the owner's decision 2026-12-05).
- Business: 0.05% of value (a $500,000 business pays $250), on each of the owner's paydays: from the till, then the bank, the rest is a debt. A debt over 1% of the value (for a $500,000 business that is $5,000, about 20 unpaid paydays): the state takes the business and the owner gets 50% of the value less the debt.

### What that means in practice (at ~$1,200 per hour)
| Goal | Work time needed |
|------|------------------|
| Cheap car ($12,000–20,000) | ~10–17 h |
| Apartment ($60,000–90,000) | ~50–75 h |
| Small house ($50,000–80,000) | ~40–70 h |
| Medium house ($120,000–200,000) | ~100–170 h |
| Sports car ($80,000–200,000) | ~65–170 h |
| Sultan ($350,000) | ~290 h |
| Infernus ($900,000) | ~750 h |

### Levels
- 1 respect point is earned on every payday (every hour played).
- Going from level N to N+1 takes **(N+1) × 4** points, as on most servers: 1→2 in 8 h, 2→3 in 12 h, 3→4 in 16 h, 4→5 in 20 h (56 h total to reach level 5).
- Happy hour (`/happyhour [paydays]`, management): the next paydays (1–12) give double wage and double respect.

| Level | Unlocks |
|-------|---------|
| 1 | Job, driving license, phone |
| 2 | Personal vehicle, joining legal factions |
| 3 | House, joining illegal organizations |
| 5 | Weapon license |
| 6 | Business |

### Limits
- At most **2 personal vehicles** per player.
- At most **1 house** (Silver and Gold VIP 2; when VIP ends the houses stay, but no new one while at the limit) and **1 business** per player (admins can give extra places, `/setmesta`).
