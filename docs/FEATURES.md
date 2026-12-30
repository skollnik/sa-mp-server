# Katalog sistema / Feature catalog

Spisak sistema koje naš server treba da ima.
Svaki sistem ima oznaku (npr. `ACC-1`), a `PLAN.md` određuje kojim redom se rade. Cene i iznosi novca su u [ECONOMY.md](ECONOMY.md).

A list of the systems our server should have.
Every system has an ID (e.g. `ACC-1`), and `PLAN.md` sets the order in which they get built. Prices and money amounts are in [ECONOMY.md](ECONOMY.md).

---

## 🇷🇸 Srpski

### ACC — Nalog i karakter
- **ACC-1 Registracija / login:** lozinka hešovana bcrypt-om, ograničen broj pokušaja, zaključavanje posle X promašaja.
- **ACC-2 Provera imena:** jedan nalog = jedan karakter, a ime je obavezno u formatu `Ime_Prezime` (samo slova, svaki deo počinje velikim slovom, zabranjena poznata imena). Izuzetak: vlasnik i igrači kojima vlasnik dodeli izuzetak mogu imati kratko ime (npr. `skollnik`).
- **ACC-3 Pravila servera:** prikazuju se pri registraciji i preko `/pravila`, bez kviza.
- **ACC-4 Kreiranje karaktera:** pol, godine, poreklo, izbor skina, kratak opis izgleda (`/examine`).
- **ACC-5 Tutorijal / prvi spawn:** kratak obilazak (opština, banka, poslovi) i startni novac.
- **ACC-6 Čuvanje podataka:** pri izlasku i periodično (autosave). Čuva se pozicija, enterijer, virtuelni svet, HP i armor.
- **ACC-7 Payday:** svakih sat vremena provedenog u igri isplaćuje platu, kamatu i naplaćuje poreze/račune.
- **ACC-8 Statistike / lična karta** (`/stats`): ime, godine, novac, banka, posao, organizacija, sati igre.
- **ACC-9 Podešavanja igrača:** `/podesavanja` sa delovima HUD-a (sat i datum, kvart) i kanalima, melodija u meniju telefona; sve se pamti posle izlaska; traka gladi se uvek vidi
- **ACC-10 Nivoi:** respect poeni se dobijaju na payday, a sa njima se prelazi na sledeći nivo. Nivo otključava imovinu, vozila i dozvole (vidi `ECONOMY.md`).

### CHAT — Komunikacija
- **CHAT-1 IC chat po udaljenosti:** što je igrač dalje, tekst je bleđi.
- **CHAT-2 RP komande:** `/me`, `/do`, `/ame` (tekst iznad glave), `/s` (vika), `/l` (tiho), `/w` (šapat), `/cw` (u vozilu).
- **CHAT-3 OOC:** `/b` (lokalni OOC), `/o` (globalni OOC, admini ga mogu isključiti), `/pm`.
- **CHAT-4 Frakcijski chatovi:** `/f` (OOC frakcija), `/r` (radio), `/d` (među službama), `/m` (megafon).
- **CHAT-5 Oglasi:** `/ad` (plaćeni, preko novinara ili oglasne službe).
- **CHAT-6 Akcenti** (`/accent`), koji se dodaju ispred IC poruka.

### ADM — Administracija i podrška
- **ADM-1 Staff nivoi:** Helper, Admin 1–5, Vlasnik. Postoji admin duty (`/aduty`).
- **ADM-2 Kanali za pomoć:** `/report` (prijava igrača) i `/ask` (pitanje za helpere).
- **ADM-3 Kazne:** kick, ban, privremeni ban, ban po IP-u, warn sistem, admin zatvor (`/ajail`), mute.
- **ADM-4 Alati:** `/spec`, `/goto`, `/gethere`, freeze, slap, postavljanje statistika, spawn vozila, teleport lokacije.
- **ADM-5 Alati za kreiranje u igri:** kuće, firme, ulazi/izlazi, frakcijska vozila, kapije i pickup-i se prave iz igre i čuvaju u bazi.
- **ADM-7 Imena van formata:** samo vlasnik može da dodeli izuzetak od `Ime_Prezime` formata.
- **ADM-8 Auto pijaca (event):** admin povremeno otvara auto pijacu na nekoj lokaciji, postavlja vozila sa cenom i količinom, a igrači kupuju dok je pijaca otvorena. Stalni auto salon **ne postoji**, da vozila ostanu retka.
- **ADM-6 Logovi:** sve admin akcije se upisuju u bazu.

### ECO — Ekonomija
- **ECO-1 Novac:** keš u džepu i račun u banci. Novac je samo serverski, pa anti-cheat ne može da se zaobiđe.
- **ECO-2 Banka:** filijale i bankomati, uplata, isplata, transfer i štedni račun. Račun se otvara na šalteru uz ličnu kartu (besplatno), uz karticu i nasumičan PIN; bez računa plata čeka na šalteru. PIN za bankomat (blokada posle 3 pogrešna), novi PIN na šalteru ($50).
- **ECO-3 Porezi** na kuće i firme po plati, sa dugom i oduzimanjem; vozila ne plaćaju porez. Budžet države puni vlada.
- **ECO-4 Logovi transakcija**, radi borbe protiv duplikacije novca.
- **ECO-5 Igre na sreću i prošnja:** opklade kockicama i novčićem između igrača, lutrija svakog sata, prošnja za nove igrače.

### WORLD — Svet
- **WORLD-1 Dinamički ulazi/izlazi** (enterijeri) sa pickup-om i 3D labelom, plus enter/exit komande.
- **WORLD-2 Vreme i vremenske prilike:** sinhronizovano sa stvarnim vremenom ili ubrzano.
- **WORLD-3 GPS / lokacije** (`/gps`): opština, banka, bolnica, policija, poslovi.
- **WORLD-4 Opština (City Hall):** uzimanje posla, lična karta, plaćanje kazni.
- **WORLD-5 Dinamičke kapije i vrata** (frakcijske, privatne).
- **WORLD-6 Mapiranja i custom enterijeri** (streamer objekti).
- **WORLD-7 HUD i UI:** HUD od tekstura iz igre: logo gore desno, okrugla oznaka gladi sa procentom ispod novca, sat, datum, ID i broj igrača dole desno, kvart iznad radara; brzinomer, prikaz goriva, notifikacije, dijalozi, 3D labele.

### LIC — Dozvole
- **LIC-1 Vozačke dozvole:** auto škola sa teorijskim testom i praktičnom vožnjom po checkpoint-ima. Postoje kategorije auto, motor, kamion.
- **LIC-2 Ostale dozvole:** za letenje, brod, ribolov.
- **LIC-3 Dozvola za oružje:** izdaje je policija.

### VEH — Vozila
- **VEH-1 Lična vozila:** kupuju se samo na auto pijaci (ADM-8) ili od drugog igrača. Postoji maksimalan broj po igraču, a vozila se čuvaju u bazi.
- **VEH-2 Tablice / registracija:** registracija na tehničkom pregledu (`/registruj`, 60 dana), tablice u policiji (`/tablice`, i sopstvene), kamere po gradu kažnjavaju brzinu i neregistrovano vozilo (`/kazne`); tablica može da se proveri u MDC-u.
- **VEH-3 Ključevi:** zaključavanje/otključavanje (taster Y), jedna kopija ključa za drugog igrača.
- **VEH-4 Ručno upravljanje:** motor, svetla, hauba i gepek.
- **VEH-5 Gorivo:** potrošnja zavisi od tipa vozila. Toči se na benzinskim pumpama, a postoji i kanister.
- **VEH-6 Oštećenja i popravka:** stanje vozila u procentima (brzinomer, `/v`, ponude), kilometraža ličnih vozila; ispod 20% motor otkazuje i pali nasumično (10–40%, 3 s između pokušaja), ispod 7% ne pali i vozilo ide na šlep; letelice i brodovi se ne gase u pokretu i teško pale samo dok stoje. Popravka kod mehaničara ili u servisu vozila (mesta `servis` i `pregledservis`); letelice u servisu letelica (`hangar`), brodovi u servisu brodova (`luka`), gde je i njihov tehnički pregled; vozila poslova radnik servisira besplatno.
- **VEH-7 Parkiranje** (`/v parkiraj`): vozilo je stalno u svetu, a na parking se vraća posle restarta servera, uništenja ili admin reseta.
- **VEH-8 Gepek / pregradak:** inventar u vozilu.
- **VEH-9 Rent-a-car i javna vozila:** rent vozila stoje na mapi (aerodrom, Unity), uđeš i `/rent [sati]`; vozila poslova stoje na parkingu posla i vozi ih samo radnik na smeni.
- **VEH-10 Frakcijska vozila:** dostupna samo članovima, sa sirenama.
- **VEH-11 Impound (pauk služba):** odneseno vozilo se otkupljuje.
- **VEH-12 Alarm i krađa:** obijanje brave, vruća žica, prodaja na otpadu (chop shop).
- **VEH-13 Pojas i kaciga:** `/pojas` u autu, kombiju, kamionu i letelici, `/kaciga` na motoru (kaciga se kupuje u prodavnici odeće). Udes bez njih oduzima HP, a jak udes bez pojasa izbacuje kroz šoferšajbnu. Kamere kažnjavaju vozača bez pojasa ili kacige; na ispitu za auto, motor i kamion bez njih se pada. Policija proverava u fazi 5.
- **VEH-14 Natpisi na vozilima:** kratak natpis u uglastim zagradama u visini vozila: `[ADMIN]` crni, `[RENT]` beli sa cenom ispod dok je slobodan, `[AUTO SKOLA]` plavi, `[MEHANICAR]` sivi; kasnije policija i ostali.

### PROP — Imovina
- **PROP-1 Kuće (urađeno 4.1):** admin ih pravi u igri (`/napravikucu`, 27 enterijera iz igre u tri veličine po oceni referentnog moda, izlaz može da se pomeri); zelena kućica na prodaju, plava sa vlasnikom; na mapi kuće na prodaju i sopstvena kuća; `/kupikucu`, meni `/kuca` (informacije, zaključavanje, GPS, pojavljivanje u kući, prodaja državi za 70%), prodaja igraču preko `/ponudi`, `/kucaj`; posle 30 dana neaktivnosti kuća se vraća na prodaju uz 50% na račun. Prvobitni opis: kupovina, prodaja državi ili igraču, zaključavanje, enterijeri različite veličine.
- **PROP-2 Iznajmljivanje soba (urađeno 4.3):** vlasnik u `/kuca` otvara sobe (1/2/3 po veličini) i bira kiriju $0–300 po plati; igrač `/iznajmisobu` ispred vrata (bez svoje kuće), prva kirija odmah, posle na plati (račun pa džep, bez novca iseljenje); stanar ulazi i kad je zaključano, pojavljuje se u kući, ima ikonu na mapi i ormar; `/napustisobu`; vlasnik vidi stanare i iseljava ih (i van servera); promena vlasnika i 30 dana neaktivnosti iseljavaju. Odluka 189 je zamenjena (odluka 192).
- **PROP-3 Kućni sef i ormar (urađeno 4.3, dorađeno 4.3b):** sef $5.000 (novac i 10/20/30 predmeta, samo vlasnik, `/sef` ili F, logovan) je predmet iz igre koji se postavlja kao bankomat: stoji na podu korak ispred vlasnika, okrenut ka njemu, a pomera se tako što vlasnik stane drugde (`/kuca` → Sef → „Pomeri“); ne sme na izlaz ni u zid; ormar `/ormar` (3/5/8 odeća po veličini kuće) svaki stanovnik ima posebno u svakoj kući i sobi; odeća se nosi u kesi iz prodavnice odeće. Garderoba i predmeti iz sefa doma koji je igrač izgubio idu u magacin („Stare stvari“ u ormaru bilo kog doma). Oružje i droga u sefu dolaze sa tim sistemima.
- **PROP-9 Razgledanje kuće na prodaju (urađeno 4.3):** svako ulazi u kuću na prodaju do 5 minuta; ako je neko kupi, posetioci izlaze.
- **PROP-4 Nameštaj (urađeno 4.4):** prodavnica nameštaja (`/napravimesto namestaj`, `/kupi`), 10 kategorija i oko 300 predmeta iz igre sa slikama, cena po kategoriji ($100–800). Kupljeno čeka u kući, a vlasnik ga u `/namestaj` postavlja i pomera mišem ili prodaje za 50%. Limit 30/50/80 komada po veličini kuće, plus admin `/setmesta namestaj` (do 50). Pri prodaji igraču nameštaj ide uz kuću; pri prodaji državi ili oduzimanju država otkupljuje nameštaj i sef za 50% (na račun), a kuća se prodaje bez njih. Nameštaj ne sme stajati na izlazu (2,5 m), u zidu ni iza zida; predmeti za pod uvek stoje uspravno i sami padnu na pod ili na nameštaj ispod sebe (TV na sto), a police, svetla i dekoracija smeju da vise ako dodiruju zid ili plafon (kolizije iz igre preko ColAndreas).
- **PROP-5 Garaže** vezane za kuću (urađeno 4.2): admin postavi mesto ispred garažnih vrata; `/garaza` za volanom ostavlja vozilo (nestane iz sveta, bezbedno), peške ga vadi; mala kuća 1, srednja 2, velika 3 mesta; garaža može biti parking vozila (`/v parkiraj` ispred nje).
- **PROP-6 Firme (biznisi):** 24/7, restoran, bar, klub, prodavnica odeće i benzinska (pumpe napolju). Prodavnica oružja dolazi sa dozvolom za oružje (LIC-3), a mehaničarska radionica ostaje posao. Salona vozila nema (vidi ADM-8).
- **PROP-7 Ekonomija firmi:** roba po artiklu (do 100 komada svakog) koja se troši pri prodaji i naručuje odmah iz kase po artiklu, jedna cena za celu firmu (50–200% državne), kasa, ulaznica u klubu, dodatna mesta za firme (`/setmesta firme`), porez po plati, `/ponudi`. Zaposlenih nema (nema ih ni u referentnim modovima).
- **PROP-8 Dostava produkata** firmama (posao kamiondžije), čime se pravi lanac ekonomije.

### INV — Inventar i predmeti
- **INV-1 Inventar igrača:** slotovi i količine, `/inv`, davanje, bacanje i podizanje predmeta sa zemlje.
- **INV-2 Predmeti:** telefon, radio, hrana, piće, cigarete, alat, kanister, maska, uže, povez za oči, droga, materijali.
- **INV-3 Oružje kao predmet:** ima serijski broj i municiju, a može da se stavi u futrolu ili gepek.
- **INV-4 Inventar kontejnera:** kuća, vozilo, firma i frakcija.
- **INV-6 Odeća (urađeno 4.3):** prodavnica odeće prodaje svakodnevne skinove po polu ($500): obuče se odmah (stara odeća u kesu) ili se pakuje u kesu; kesa se oblači kod kuće ili u prodavnici, stoji u inventaru, gepeku i sefu.
- **INV-5 Dodaci na telu:** naočare, kape, šeširi, ranac i torba iz prodavnice odeće; po jedan na glavi, licu i leđima/ruci; položaji su fiksni, stavljaju se i skidaju u `/dodaci`.

### PHONE — Telefon
- **PHONE-1 Broj telefona:** telefon i SIM kartica se kupuju odvojeno, broj je na nalogu; pozivi (`/pozovi`, `/javi`, `/prekini`), SMS i javni imenik se plaćaju kreditom; lični kontakti; meni `/telefon`; broj se gasi posle 6 meseci neaktivnosti.
- **PHONE-2 Hitni brojevi:** 911 (policija/hitna/vatrogasci), 555 mehaničar, 444 taksi; brojevi službi su uvek na vrhu imenika i ne brišu se.
- **PHONE-3 Govornice.**
- **PHONE-4 Prisluškivanje / praćenje lokacije** (za policiju, sa nalogom).

### HEALTH — Zdravlje, povrede i smrt
- **HEALTH-1 – HEALTH-4 Smrt kao u većini referentnih modova** (odluka 09.12.2026.): posle smrti igrač leži u krevetu bolnice 30 s (60 s ako je tražen), ustaje sa 50 HP i plaća bolnički račun od $100 (i kad nema novca, pa ide u minus; novac ide u gradsku kasu), a oružje gubi (krevet i račun od 10.12.2026.). Stanje ranjenosti, `/damages` i PK/CK nema nijedan referentni mod (samo jedan ima zahtev za CK), pa se ne rade.
- **HEALTH-5 Glad:** traka gladi polako pada, a na nuli igrač polako gubi HP. Hrana puni glad i vraća malo HP-a, ali ne može da se jede kad je igrač sit, pa se hranom ne vraća pun HP. Prva pomoć iz 24/7 vraća deo HP-a (ne u borbi ni dok je igrač ranjen); pun HP vraćaju bolnica i hitna. Žeđi nema.
- **HEALTH-6 Droga i alkohol** imaju vizuelne efekte (vremenske prilike, kretanje kamere).

### FAC — Frakcije (okvir)
- **FAC-1 Dinamičke frakcije** (urađeno): pravi ih admin iz igre (`/napravifrakciju`, `/frakcije`). Tip određuje mogućnosti: policija, hitna, vlada, novinari, vojska, banda, mafija. Taksi je frakcija „Taxi“ (tip 8, urađeno 08.12.2026.), sa dužnošću i uniformom (skin 255) kod ormarića, bez plate. Specijalna jedinica (tip 9) je policijski tip: otvara kapije policije i ima `/gov` za rukovodstvo. Napravljene su i SAJ (baza iz referentnog moda, 18 vozila), Novinarska agencija (12 vozila) i Armija (baza u Ocean Docks-u sa kapijama, 12 vozila), sve sa mestima iz referentnih modova.
- **FAC-2 Rankovi** (urađeno): 6, sa imenima stalnim po tipu frakcije (lider ih ne menja); rank 6 je lider i daje ga admin.
- **FAC-3 Liderske komande:** invite, uninvite, giverank; novac iz sefa frakcije uzima samo lider.
- **FAC-4 Sedište (HQ):** ulaz, ormarić za opremu, duty, uniforme po ranku (stalne po tipu frakcije, lider ih ne menja); na dužnosti je ime u boji frakcije, i u TAB listi.
- **FAC-5 Frakcijska vozila i plata po ranku** (na payday). Vozila voze članovi frakcije, i van dužnosti. LSPD (13) i Hitna pomoć (4) dobijaju vozila na mestima iz referentnog moda (podzemna garaža i krov LSPD-a, ispred All Saints); admin ih premešta i boji kroz `/izmenivozilo [id]`. Kapiju garaže i rampu LSPD-a policija otvara sirenom (H) ili `/kapija`, i same se zatvaraju; dvorište je ograđeno kao u referentnom modu. Krila prolaza u enterijeru stanice policija spušta sa F ili `/kapija`. SAJ ima dve kapije dvorišta i vrata u sedištu, a novinari dve kapije dvorišta, sve kao u referentnim modovima (urađeno 09.12.2026.). Lift (F ili `/lift`, piktogram „i“) vozi SAJ između garaže, krova i sedišta, novinare na krov sa helidromom, a vojsku stepenicama na heliodrom; meni SAJ-a ide krov, sedište, garaža; na stanicama SAJ-a i parkingu novinara stoje zatvorena vrata lifta, postavljena na najbliži zid; koristi ga samo frakcija, a ostali sa krova mogu samo da siđu. Novinari ulaze u enterijer iz igre (kao u referentnom modu) liftom sa parkinga (stanice krov, agencija, parking; parking i agencija su otvoreni za sve, krov samo za novinare), a vojska u mapirani štab iz referentnog moda.
- **FAC-6 Sef frakcije** (urađeno za novac): to je objekat sefa kao u kući, koji admin postavlja i pomera ispred sebe u sedištu; otvara se sa `/fsef` ili F pored njega; novac ostavlja svaki član, uzima samo lider, a svaku promenu vidi cela frakcija. Sef za predmete dolazi sa oružjem kao predmetom.

### LAW — Policija (LSPD), saobraćajna, SWAT
- **LAW-1 Duty i oprema** (urađeno 10.12.2026.): `/pdoprema` kod ormarića daje pancir i oružje po ranku policiji, SAJ-u (dva ranka ranije) i vojsci, a oduzima se skidanjem dužnosti; radio `/r` i `/d`, `/megafon` (`/m`).
- **LAW-2 Hapšenje** (urađeno 10.12.2026.): `/tazer` (pištolj sa prigušivačem umesto pištolja: pogodak ne ranjava, a obara igrača peške na 20 s; ponovo `/tazer` vraća pištolj), `/cuff` samo osamućenog, `/uncuff`, `/drag` (vodi i kroz vrata), `/pu` u policijsko vozilo (sa lisicama ne izlazi sam; policajac ga izvlači sa `/drag`), `/arrest` na mestu za hapšenje (garaža i ulaz LSPD-a; SAJ dovodi uhapšene u policiju): 1–30 min, kazna $50–2000 (naplati se koliko ima kod sebe), kaucija $0–5000 (`/platikauciju`); kazna se služi u ćelijama mape zatvora, vreme teče samo dok je igrač u igri.
- **LAW-3 Potrage** (urađeno 10.12.2026.): `/su` (nivo 1–6 i zločin), `/trazeni`, `/ocistidosije` (rank 4+); zvezdica opada na svakih 5 minuta provedenih napolju (ne u zatvoru ni u enterijeru).
- **LAW-4 MDC** (urađeno 10.12.2026.): u vozilu policije ili SAJ-a, provera osobe (potraga, zatvor, dozvole, dosije) i tablice (vozilo, vlasnik, registracija).
- **LAW-5 Kazne** (urađeno 10.12.2026.): `/kazna` do $300, igrač plaća sa `/prihvati kaznu` u roku od 60 s, a posle toga kazna ističe i policajac dobija poruku da nije plaćena; oduzimanje dozvola kroz `/oduzmi`.
- **LAW-6 Pretres** (urađeno 10.12.2026.): `/pretresi` (predmeti, oružje, dozvole) i `/oduzmi` (oružje, dozvola ili predmet).
- **LAW-7 Saobraćajna policija:** radari, merenje brzine, alkotest, pauk služba.
- **LAW-8 Oprema na terenu** (urađeno 10.12.2026.): `/prepreka` 1–4 (dve vrste eksera koje buše gume, velika blokada, obična prepreka; rank 3+), `/unistiprepreku`, `/unistisveprepreke` (rank 4+); poziv pojačanja `/bk` sa oznakom na mapi kolega, `/backupclear`.
- **LAW-9 Dojava pucnjave:** dispečer dobija obaveštenje sa zakašnjenjem.
- **LAW-10 SWAT / specijalna jedinica:** teže naoružanje, spuštanje iz helikoptera užetom.

### EMS — Hitna pomoć i vatrogasci (LSFD)
- **EMS-1 Lečenje i oživljavanje** ranjenih igrača, prevoz u bolnicu.
- **EMS-2 Pozivi preko 911** i markeri na mapi.
- **EMS-3 Požari** (dinamički, gase se crevom/vozilom), opciono.

### GOV — Vlada
- **GOV-1 Gradonačelnik i vlada** (urađeno 08.12.2026.): gradska kasa prima porez na kuće i firme, kazne sa kamera i državne takse (lična karta, dozvole, registracija, tablice), a iz nje idu plate legalnih frakcija; kad kasa nema dovoljno, plata se ne isplaćuje. Kasa počinje sa $100.000. Gradonačelnik (lider vlade) menja porez sa `/porez` u granicama koje postavi admin (`/porezgranice`, podrazumevano 50–150% osnovice); stanje vidi svako sa `/budzet`. Objave celom gradu `/gov` imaju vlada na dužnosti i rukovodstvo (rank 5–6) policije i hitne na dužnosti.
- **GOV-2 Sud / advokati** (RP, bez posebnog skripta ili sa osnovnim komandama).

### NEWS — Novinari (SAN News)
- **NEWS-1** `/news` (vesti za ceo server), intervjui uživo (`/live`), oglasi.

### TAXI — Taksi
- **TAXI-1** (urađeno) Frakcija „Taksi“ sa 7 vozila kod Unity stanice (mesta iz referentnog moda). Taksista u taksiju svoje frakcije pali taksimetar sa `/fare [cena $1-50]`, i svi dobijaju oglas; putnik plaća cenu vozaču kad uđe i ponovo na svakih 15 s vožnje (kao u referentnom modu), iznos vidi na ekranu, a ko nema novca izlazi iz vozila; izlaskom se vožnja završava, a plaćeno ostaje vozaču. Taksimetar se gasi sa `/fare` ili kad vozač izađe. Poziv na 444 ide taksistima sa upaljenim taksimetrom, koji ga prihvataju sa `/prihvatitaksi [id]` i dobijaju tačku na mapi. Država taksistima ne daje platu.

### ARMY — Vojska
- **ARMY-1** Vojna baza, kontrola pristupa, transport materijala/oružja (konvoj), podrška policiji u vanrednom stanju.

### JOB — Civilni poslovi
- **JOB-1 Okvir za poslove** (osnova urađena: `/posao` u opštini, `/oprema` na mestu posla, `/otkaz`, `/posaoinfo`; posao koji vozi traži dozvolu): posao se uzima u opštini ili na lokaciji. Postoje checkpoint misije, plata po turi i skill nivo posla.
- **JOB-2 Kamiondžija** (urađeno): šleper sa prikolicom iz depoa u lukama, ture po LS-u, do Las Venturasa i San Fierra (`/tura`), plata u depou, skill 1–5 (otključava ture, +10% po nivou); admin menja ture (`/ture`) i skill (`/setskill`, isti za svaki posao koji ima skill).
- **JOB-3 Mehaničar:** popravka po procentima sa fiksnom cenom: na terenu do 60% i pukle gume, u radionici do traženog procenta uz karoseriju srazmerno; mehaničar je zamrznut dok radi, a motor popravlja ispred haube. Tjuning, farbanje i neon (`/tune`, neon se pali sa `/v neon`) na mestu `tjuning`, deo se prvo proba pa plaća. Poziv na 555 sa GPS-om, šlep za pokvarena vozila.
- **JOB-4 Ostali poslovi:** dostavljač pice, smetlar, autobuski vozač, čistač ulica, ribar, farmer, drvoseča, rudar, kurir.
- **JOB-5 Taksi** je frakcija (odluka 07.12.2026.), vidi TAXI-1.

### CRIME — Kriminal
- **CRIME-1 Bande:** teritorije (gang zone), zauzimanje teritorija, prihod sa teritorija, grafiti.
- **CRIME-2 Mafije:** materijali, izrada i prodaja oružja, šverc, reketiranje firmi.
- **CRIME-3 Droga:** uzgoj (marihuana), kuvanje, prodaja, efekti i zavisnost.
- **CRIME-4 Oružje:** materijali → izrada (crafting) → prodaja, ilegalni dileri.
- **CRIME-5 Pljačke:** prodavnice, kuće (provala), banka (veliki event), uz minimalan broj policajaca na dužnosti.
- **CRIME-6 Otmice:** vezivanje (`/tie`), povez preko očiju, stavljanje u gepek.
- **CRIME-7 Maska:** sakriva ime ("Stranac_1234").
- **CRIME-8 Krađa vozila** i chop shop.
- **CRIME-9 Crno tržište.**

### AC — Bezbednost i anti-cheat
- **AC-1** Novac, oružje, HP i armor su isključivo serverski. Ono što klijent prijavi se ignoriše.
- **AC-2 Detekcija:** teleport, speedhack, fly/airbreak, spawn vozila, jetpack, popravka vozila (repair hack).
- **AC-3 Zaštita dijaloga:** provera ID-a dijaloga.
- **AC-4 Ograničenje komandi i chata** (flood zaštita).

### LOG — Logovanje
- **LOG-1** Novac, imovina, admin akcije, konekcije (IP, serijski) i smrti, u bazi.

### WEB — Web / UCP (kasnije)
- **WEB-1** Web panel: registracija, pregled karaktera, aplikacije za frakcije, forum.

---

## 🇬🇧 English

### ACC — Account and character
- **ACC-1 Register / login:** password hashed with bcrypt, limited attempts, lockout after X failures.
- **ACC-2 Name validation:** one account = one character, and the name must be `Firstname_Lastname` (letters only, each part capitalized, famous names forbidden). Exception: the owner and players the owner grants an exemption can have a short name (e.g. `skollnik`).
- **ACC-3 Server rules:** shown at registration and via `/pravila`, no quiz.
- **ACC-4 Character creation:** gender, age, origin, skin selection, short appearance description (`/examine`).
- **ACC-5 Tutorial / first spawn:** short tour (city hall, bank, jobs) and starting money.
- **ACC-6 Data saving:** on quit and periodically (autosave). Saves position, interior, virtual world, HP and armour.
- **ACC-7 Payday:** every hour of playtime it pays salary and interest and charges taxes/bills.
- **ACC-8 Stats / ID card** (`/stats`): name, age, money, bank, job, organization, hours played.
- **ACC-9 Player settings:** `/podesavanja` with HUD parts (clock and date, district) and channels, the ringtone in the phone menu; everything is remembered after leaving; the hunger bar is always shown
- **ACC-10 Levels:** respect points are earned on payday and used to reach the next level. Level unlocks property, vehicles and licenses (see `ECONOMY.md`).

### CHAT — Communication
- **CHAT-1 Proximity IC chat:** the farther the player, the fainter the text.
- **CHAT-2 RP commands:** `/me`, `/do`, `/ame` (text above head), `/s` (shout), `/l` (low), `/w` (whisper), `/cw` (in vehicle).
- **CHAT-3 OOC:** `/b` (local OOC), `/o` (global OOC, admins can toggle it), `/pm`.
- **CHAT-4 Faction chats:** `/f` (faction OOC), `/r` (radio), `/d` (inter-department), `/m` (megaphone).
- **CHAT-5 Ads:** `/ad` (paid, via news faction or ad service).
- **CHAT-6 Accents** (`/accent`), prefixed to IC messages.

### ADM — Administration and support
- **ADM-1 Staff levels:** Helper, Admin 1–5, Owner. There is admin duty (`/aduty`).
- **ADM-2 Help channels:** `/report` (report a player) and `/ask` (question for helpers).
- **ADM-3 Punishments:** kick, ban, temp ban, IP ban, warn system, admin jail (`/ajail`), mute.
- **ADM-4 Tools:** `/spec`, `/goto`, `/gethere`, freeze, slap, set stats, vehicle spawn, teleport locations.
- **ADM-5 In-game creation tools:** houses, businesses, entrances/exits, faction vehicles, gates and pickups are created in-game and saved to the DB.
- **ADM-7 Non-format names:** only the owner can grant an exemption from the `Firstname_Lastname` format.
- **ADM-8 Car market (event):** an admin occasionally opens a car market at some location, lists vehicles with price and quantity, and players buy while the market is open. There is **no** permanent dealership, so vehicles stay rare.
- **ADM-6 Logs:** every admin action is written to the DB.

### ECO — Economy
- **ECO-1 Money:** cash in pocket and bank account. Money is server-side only, so anti-cheat cannot be bypassed.
- **ECO-2 Bank:** branches and ATMs, deposit, withdraw, transfer and savings. The account is opened at the counter with an ID card (free) and comes with a card and a random PIN; without one, pay waits at the counter. ATM PIN (blocked after 3 wrong tries), a new PIN at the counter ($50).
- **ECO-3 Taxes** on houses and businesses every payday, with a debt and seizure; vehicles pay no tax. The government fills the state budget.
- **ECO-4 Transaction logs**, to fight money duplication.
- **ECO-5 Games of chance and begging:** dice and coin bets between players, an hourly lottery, begging for new players.

### WORLD — World
- **WORLD-1 Dynamic entrances/exits** (interiors) with a pickup and 3D label, plus enter/exit commands.
- **WORLD-2 Time and weather:** synced to real time or accelerated.
- **WORLD-3 GPS / locations** (`/gps`): city hall, bank, hospital, police, jobs.
- **WORLD-4 City Hall:** take a job, ID card, pay fines.
- **WORLD-5 Dynamic gates and doors** (faction, private).
- **WORLD-6 Mappings and custom interiors** (streamer objects).
- **WORLD-7 HUD and UI:** HUD from in-game textures: logo top right, a round hunger badge with a percentage under the money, clock, date, ID and player count bottom right, district above the radar; speedometer, fuel display, notifications, dialogs, 3D labels.

### LIC — Licenses
- **LIC-1 Driving licenses:** driving school with a theory test and a practical checkpoint drive. Categories are car, motorbike and truck.
- **LIC-2 Other licenses:** flying, boat, fishing.
- **LIC-3 Weapon license:** issued by the police.

### VEH — Vehicles
- **VEH-1 Personal vehicles:** bought only at a car market (ADM-8) or from another player. There is a per-player cap, and vehicles are saved to the DB.
- **VEH-2 Plates / registration:** registration at the technical inspection (`/registruj`, 60 days), plates at the police (`/tablice`, custom ones too), city cameras fine speeding and unregistered vehicles (`/kazne`); a plate can be checked in the MDC.
- **VEH-3 Keys:** lock/unlock (Y key), one key copy for another player.
- **VEH-4 Manual controls:** engine, lights, hood and trunk.
- **VEH-5 Fuel:** consumption depends on vehicle type. Refuel at gas stations, or use a jerry can.
- **VEH-6 Damage and repair:** the vehicle condition in percent (speedometer, `/v`, offers), mileage of personal vehicles; below 20% the engine fails and starts at random (10–40%, 3 s between tries), below 7% it does not start and the vehicle is towed; aircraft and boats never stall while moving and start badly only while standing. Repairs at the mechanic or the vehicle service (`servis` and `pregledservis` points); aircraft at the aircraft service (`hangar`), boats at the boat service (`luka`), which is also their inspection; job vehicles are serviced free by their worker.
- **VEH-7 Parking** (`/v parkiraj`): the vehicle is always in the world and goes back to its parking spot after a server restart, destruction or admin reset.
- **VEH-8 Trunk / glovebox:** in-vehicle inventory.
- **VEH-9 Rentals and public job vehicles:** rentals stand on the map (airport, Unity), get in and `/rent [hours]`; job vehicles stand at the job's parking and only a worker on a shift drives them.
- **VEH-10 Faction vehicles:** members only, with sirens.
- **VEH-11 Impound (tow service):** an impounded vehicle has to be bought back.
- **VEH-12 Alarm and theft:** lockpicking, hotwiring, selling at a chop shop.
- **VEH-13 Seatbelt and helmet:** `/pojas` in cars, vans, trucks and aircraft, `/kaciga` on motorbikes (the helmet is bought in the clothing shop). A crash without them costs HP, and a hard crash without a belt throws the player through the windscreen. Cameras fine a driver without a belt or helmet; on the car, motorbike and truck tests driving without them fails the test. Police check them in phase 5.
- **VEH-14 Vehicle labels:** a short label in square brackets at the vehicle's height: `[ADMIN]` black, `[RENT]` white with the price below while free, `[AUTO SKOLA]` blue, `[MEHANICAR]` grey; later the police and the rest.

### PROP — Property
- **PROP-1 Houses (done in 4.1):** admins create them in game (`/napravikucu`, 27 in-game interiors in three sizes by a reference gamemode's rating, a movable exit); a green house for sale, a blue one with an owner; the map shows houses for sale and your own house; `/kupikucu`, the `/kuca` menu (info, lock, GPS, spawning at home, selling to the state for 70%), selling to a player through `/ponudi`, `/kucaj`; after 30 days of inactivity the house goes back on sale with 50% to the bank. Original description: buy, sell to the state or a player, lock, interiors of different sizes.
- **PROP-2 Renting rooms (done in 4.3):** the owner opens rooms in `/kuca` (1/2/3 by size) and sets the rent $0–300 per payday; a player uses `/iznajmisobu` at the door (without a house of their own), the first rent at once, then on payday (bank then cash, eviction without money); a tenant enters when locked, spawns in the house, has a map icon and a wardrobe; `/napustisobu`; the owner sees tenants and evicts them (offline too); a change of owner and 30 days of inactivity evict. Decision 189 is replaced (decision 192).
- **PROP-3 House safe and wardrobe (done in 4.3, reworked in 4.3b):** a $5,000 safe (money and 10/20/30 items, owner only, `/sef` or F, logged) is an in-game object placed like an ATM: it stands on the floor a step in front of the owner, facing them, and moves when the owner stands elsewhere (`/kuca` → Sef → "Pomeri"); never on the exit or in a wall; every resident has their own `/ormar` wardrobe (3/5/8 outfits by house size) in each house and room; clothes are carried in a bag from the clothing shop. Outfits and safe items of a home the player lost go to the stash ("Stare stvari" in the wardrobe of any home). Weapons and drugs in the safe come with those systems.
- **PROP-9 Viewing a house for sale (done in 4.3):** anyone may enter a house for sale for up to 5 minutes; when someone buys it, visitors are put out.
- **PROP-4 Furniture (done in 4.4):** a furniture shop (`/napravimesto namestaj`, `/kupi`), 10 categories and about 300 in-game objects picked by picture, one price per category ($100–800). A bought piece waits in the house and the owner places and moves it with the mouse in `/namestaj`, or sells it for 50%. Limit 30/50/80 pieces by house size, plus admin `/setmesta namestaj` (up to 50). Sold to a player, the furniture goes with the house; sold to the state or taken, the state buys back the furniture and the safe for 50% (to the bank) and the house is sold without them. Furniture may not stand on the exit (2.5 m), in a wall or behind one; standing pieces always stay upright and drop onto the floor or the piece under them (a TV onto a table), while shelves, lights and decoration may hang when they touch a wall or the ceiling (the game's collision through ColAndreas).
- **PROP-5 Garages** tied to a house (done in 4.2): an admin places a spot in front of the garage door; `/garaza` at the wheel stores the vehicle (it leaves the world, safe), on foot takes it out; a small house holds 1, medium 2, large 3; the garage can be a vehicle's parking (`/v parkiraj` in front of it).
- **PROP-6 Businesses:** 24/7, restaurant, bar, club, clothing store and gas station (pumps outside). The gun shop comes with the weapon license (LIC-3), and the mechanic shop stays a job. There is no dealership (see ADM-8).
- **PROP-7 Business economy:** stock per item (up to 100 of each) used up by sales and ordered at once from the till item by item, one price for the whole business (50–200% of the state's), the till, a club entry fee, extra business places (`/setmesta firme`), a tax per payday, `/ponudi`. No employees (the reference mods have none either).
- **PROP-8 Product delivery** to businesses (trucker job), which creates an economy chain.

### INV — Inventory and items
- **INV-1 Player inventory:** slots and quantities, `/inv`, give, drop and pick up items from the ground.
- **INV-6 Clothes (done in 4.3):** the clothing shop sells everyday skins by gender ($500): worn right away (the old clothes go into a bag) or packed in a bag; a bag is worn at home or in the shop and fits in the inventory, trunk and safe.
- **INV-2 Items:** phone, radio, food, drinks, cigarettes, tools, jerry can, mask, rope, blindfold, drugs, materials.
- **INV-3 Weapons as items:** they have a serial number and ammo, and can be holstered or put in a trunk.
- **INV-4 Container inventories:** house, vehicle, business and faction.
- **INV-5 Body accessories:** glasses, caps, hats, a backpack and a bag from the clothing shop; one each on the head, face and back/hand; places are fixed, worn and taken off in `/dodaci`.

### PHONE — Phone
- **PHONE-1 Phone number:** the phone and the SIM card are bought separately, the number belongs to the account; calls (`/pozovi`, `/javi`, `/prekini`), SMS and the public directory are paid with credit; personal contacts; a `/telefon` menu; the number is freed after 6 months of inactivity.
- **PHONE-2 Emergency numbers:** 911 (police/EMS/fire), 555 mechanic, 444 taxi; service numbers always sit at the top of the contacts and cannot be deleted.
- **PHONE-3 Payphones.**
- **PHONE-4 Wiretap / location tracking** (police, with a warrant).

### HEALTH — Health, injuries and death
- **HEALTH-1 – HEALTH-4 Death as in most reference mods** (decided 2026-12-09): after death the player lies in a hospital bed for 30 s (60 s when wanted), gets up with 50 HP and pays a hospital bill of $100 (even without the money, going below zero; it goes to the city budget), and loses their weapons (the bed and bill since 2026-12-10). No reference mod has a wounded state, `/damages` or PK/CK (only one has a CK request), so they are not made.
- **HEALTH-5 Hunger:** a hunger bar slowly drops, and at zero the player slowly loses HP. Food fills hunger and gives a little HP, but cannot be eaten when full, so food never restores full HP. A first aid kit from a 24/7 restores part of the HP (not in combat or while wounded); full HP comes from the hospital and EMS. There is no thirst.
- **HEALTH-6 Drugs and alcohol** have visual effects (weather, camera sway).

### FAC — Factions (framework)
- **FAC-1 Dynamic factions** (done): an admin creates them in-game (`/napravifrakciju`, `/frakcije`). The type sets the capabilities: police, medical, government, news, army, gang, mafia. Taxi is the faction "Taxi" (type 8, done 2026-12-08), with duty and a uniform (skin 255) at the locker, without a salary. The special unit (type 9) is a police type: it opens the police gates and its heads have `/gov`. SAJ (the reference mod's base, 18 vehicles), Novinarska agencija (12 vehicles) and Armija (the Ocean Docks base with gates, 12 vehicles) are made too, all with spots from the reference mods.
- **FAC-2 Ranks** (done): 6, with names fixed by the faction type (the leader does not change them); rank 6 is the leader and an admin gives it.
- **FAC-3 Leader commands:** invite, uninvite, giverank; only the leader takes money from the faction safe.
- **FAC-4 Headquarters:** entrance, equipment locker, duty, uniforms per rank (fixed by the faction type, the leader does not change them); on duty the name is in the faction colour, in the TAB list too.
- **FAC-5 Faction vehicles and salary per rank** (on payday). Faction members drive the vehicles, off duty too. LSPD (13) and Hitna pomoc (4) get vehicles at the spots from the reference mod (the LSPD underground garage and roof, in front of All Saints); admins move and paint them through `/izmenivozilo [id]`. The police open the LSPD garage gate and barrier with the horn (H) or `/kapija`, and they close by themselves; the yard is fenced as in the reference mod. The police drop the turnstile leaves inside the station with F or `/kapija`. The SAJ has two yard gates and a door in its headquarters, and the news agency two yard gates, all as in the reference mods (done 2026-12-09). A lift (F or `/lift`, the "i" pickup) takes the SAJ between its garage, roof and headquarters, the news agency up to its roof with the helipad, and the army up the stairs to the helicopter deck; the SAJ menu goes roof, headquarters, garage; closed lift doors stand at the SAJ stops and the news parking stop, set on the nearest wall; only the faction rides it, and others can only go down from a roof. The news agency enters a game interior (as in the reference mod) by the lift from the parking deck (stops roof, agency, parking; the parking and agency are open to everyone, the roof only to the agency), and the army a mapped headquarters from the reference mod.
- **FAC-6 Faction safe** (done for money): it is a safe object as in houses, which an admin places and moves in front of them in the HQ; it opens with `/fsef` or F next to it; every member leaves money, only the leader takes it, and the whole faction sees every change. The item safe comes with weapons as items.

### LAW — Police (LSPD), traffic police, SWAT
- **LAW-1 Duty and equipment** (done 2026-12-10): `/pdoprema` at the locker gives armour and weapons by rank to the police, the SAJ (two ranks earlier) and the army, taken back when the duty ends; radio `/r` and `/d`, `/megafon` (`/m`).
- **LAW-2 Arrests** (done 2026-12-10): `/tazer` (a silenced pistol in place of the pistol: a hit does no harm and knocks a player on foot down for 20 s; `/tazer` again gives the pistol back), `/cuff` only a stunned one, `/uncuff`, `/drag` (through doors too), `/pu` into a police vehicle (a cuffed player does not get out alone; the officer takes them out with `/drag`), `/arrest` at an arrest point (the LSPD garage and entrance; the SAJ brings its arrests to the police): 1–30 min, a fine of $50–2000 (what they carry is taken), bail of $0–5000 (`/platikauciju`); the sentence is served in the cells of the prison map and runs only while the player is in the game.
- **LAW-3 Wanted** (done 2026-12-10): `/su` (level 1–6 and the crime), `/trazeni`, `/ocistidosije` (rank 4+); a star drops every 5 minutes spent outside (not in prison or an interior).
- **LAW-4 MDC** (done 2026-12-10): in a police or SAJ vehicle, a person check (wanted, prison, licenses, record) and a plate check (vehicle, owner, registration).
- **LAW-5 Fines** (done 2026-12-10): `/kazna` up to $300, paid with `/prihvati kaznu` within 60 s, after which it lapses and the officer is told it was not paid; licenses are taken with `/oduzmi`.
- **LAW-6 Frisk** (done 2026-12-10): `/pretresi` (items, weapons, licenses) and `/oduzmi` (weapons, a license or an item).
- **LAW-7 Traffic police:** speed cameras, speed gun, breathalyzer, tow service.
- **LAW-8 Field equipment** (done 2026-12-10): `/prepreka` 1–4 (two kinds of spikes that pop tyres, a big roadblock, a plain barrier; rank 3+), `/unistiprepreku`, `/unistisveprepreke` (rank 4+); a backup call `/bk` marked on the colleagues' map, `/backupclear`.
- **LAW-9 Shots-fired alerts:** dispatch gets a delayed notification.
- **LAW-10 SWAT / special unit:** heavier weapons, rappelling from a helicopter.

### EMS — Medical and fire department (LSFD)
- **EMS-1 Healing and reviving** wounded players, transport to hospital.
- **EMS-2 911 calls** with map markers.
- **EMS-3 Fires** (dynamic, extinguished with a hose or truck), optional.

### GOV — Government
- **GOV-1 Mayor and government** (done 2026-12-08): the city budget takes the house and business tax, camera fines and state fees (ID card, licenses, registration, plates), and pays the legal factions' salaries; when it is short, the salary is not paid. It starts with $100,000. The mayor (the government's leader) changes the tax with `/porez` within the limits an admin sets (`/porezgranice`, by default 50–150% of the base); anyone sees it with `/budzet`. City-wide announcements `/gov` belong to the government on duty and the heads (rank 5–6) of the police and the hospital on duty.
- **GOV-2 Court / lawyers** (RP only, or with basic commands).

### NEWS — News (SAN News)
- **NEWS-1** `/news` (server-wide news), live interviews (`/live`), ads.

### TAXI — Taxi
- **TAXI-1** (done) The "Taksi" faction with 7 vehicles at Unity Station (spots from a reference mod). A driver in their faction's taxi starts the meter with `/fare [price $1-50]`, and everyone gets an ad; a passenger pays the driver the price on getting in and again every 15 s of the ride (as in the reference mod), sees the sum on screen, and one without the money gets out; getting out ends the ride, and what was paid stays with the driver. The meter goes off with `/fare` or when the driver gets out. A call to 444 goes to drivers with the meter on, who take it with `/prihvatitaksi [id]` and get a map marker. The state pays taxi drivers no salary.

### ARMY — Army
- **ARMY-1** Military base, access control, material/weapon transport (convoy), police support in a state of emergency.

### JOB — Civilian jobs
- **JOB-1 Job framework** (the base is done: `/posao` at the city hall, `/oprema` at the workplace, `/otkaz`, `/posaoinfo`; a job that drives needs the license): a job is taken at City Hall or on location. There are checkpoint missions, pay per run and a job skill level.
- **JOB-2 Trucker** (done): a semi with a trailer from the Ocean Docks depot, tours around LS, to Las Venturas and San Fierro (`/tura`), paid at the depot, skill 1–5 (unlocks tours, +10% per level); admins change the tours (`/ture`) and skill (`/setskill`, the same for every job with a skill).
- **JOB-3 Mechanic:** repairs by percent at a fixed price: in the field up to 60% and popped tyres, in the workshop up to the asked percent with the body in proportion; the mechanic is frozen while working and does engine work at the bonnet. Tuning, paint and neon (`/tune`, the neon is switched with `/v neon`) on the `tjuning` spot, a part is tried on first and then paid. The 555 call with GPS, a tow truck for broken-down vehicles.
- **JOB-4 Other jobs:** pizza delivery, garbage collector, bus driver, street sweeper, fisherman, farmer, lumberjack, miner, courier.
- **JOB-5 Taxi** is a faction (decided 2026-12-07), see TAXI-1.

### CRIME — Crime
- **CRIME-1 Gangs:** turfs (gang zones), turf capture, turf income, graffiti.
- **CRIME-2 Mafias:** materials, weapon crafting and sales, smuggling, business extortion.
- **CRIME-3 Drugs:** growing (weed), cooking, selling, effects and addiction.
- **CRIME-4 Weapons:** materials → crafting → sale, illegal dealers.
- **CRIME-5 Robberies:** stores, houses (burglary), bank (big event), with a minimum number of cops on duty.
- **CRIME-6 Kidnapping:** tie up (`/tie`), blindfold, put in trunk.
- **CRIME-7 Mask:** hides the name ("Stranger_1234").
- **CRIME-8 Car theft** and chop shop.
- **CRIME-9 Black market.**

### AC — Security and anti-cheat
- **AC-1** Money, weapons, HP and armour are server-side only. What the client reports is ignored.
- **AC-2 Detection:** teleport, speedhack, fly/airbreak, vehicle spawn, jetpack, vehicle repair (repair hack).
- **AC-3 Dialog protection:** dialog ID validation.
- **AC-4 Command and chat rate limiting** (flood protection).

### LOG — Logging
- **LOG-1** Money, property, admin actions, connections (IP, serial) and deaths, in the DB.

### WEB — Web / UCP (later)
- **WEB-1** Web panel: registration, character overview, faction applications, forum. Komande: `/pijaca` (admin meni, za igrače GPS), `/kupivozilo`; prodaja i zamena između igrača: `/ponudi`. Commands: `/pijaca` (admin menu, GPS for players), `/kupivozilo`; sales and trades between players: `/ponudi`.
