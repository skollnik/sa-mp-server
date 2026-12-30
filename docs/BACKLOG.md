# Podsetnik / Backlog

## 🇷🇸 Srpski

Ovde je **sve**: šta je urađeno od početka projekta, šta dolazi po planu i šta čeka neki drugi sistem. Svaki zahtev vlasnika koji nije odmah urađen upisuje se ovde, a kad se uradi, prelazi u „Urađeno“ sa datumom. Detaljan redosled faza je u [PLAN.md](PLAN.md).

### Sledeće po redu (plan)
| Faza | Šta dolazi |
|------|-----------|
| 4 | Vlasnik testira firme (4.5 i 4.5b) i postavlja ih po gradu, pa poslovi i kamiondžija JOB-1/2 |
| 4 | Kuće, sef, nameštaj, garaže; firme sa zalihama; poslovi i kamiondžija; porezi |
| 5 | Frakcije (rankovi, sedišta, plate); povrede i smrt; policija, saobraćajna, SWAT; hitna i vatrogasci; vlada; novinari; taksi; vojska |
| 6 | Maska; bande i teritorije; mafije, materijali i oružje; droga; pljačke, otmice, krađa vozila, crno tržište |
| 7 | Ostali civilni poslovi, napredni anti-cheat, kapije i mape, kompletni logovi |
| 8 | Web panel (UCP), hosting |

### Čeka drugi sistem
**Kad vlasnik doda mape** (vlasnik ih pravi, a ja ih ubacujem u `gamemodes/maps/`)
| Stavka |
|--------|
| Baza za admine i helpere (`/abaza`, `/hbaza`) i admin zatvor u njoj |
| Baze bandi, mafija i frakcija |
| Uređenje spawna ispred aerodroma |
| VIP klub (enterijer za Silver i Gold VIP) |
| Svlačionica za doktore u bolnici (izabrani enterijer je nema): posebna prostorija iza vrata |
| Vrata u bolnici koja otvaraju samo doktori (izbačena su iz mape dok ne dođe frakcija bolnice) |
| Auto škola, mehaničar, novinari: još nema izabrane mape |
| Auto pijaca (korak 3.2): prostor sa parkingom gde admin postavlja vozila |

**Posle opštine, banke i ostalih mesta (Faza 2)**
| Stavka |
|--------|
| Vlasnik postavlja u igri ulaze (`/napraviulaz`), šaltere (`/napravimesto`) i GPS lokacije (`/dodajgps`) za opštinu, policiju i banku; prodavnice 24/7 i bankomate po gradu |
| Prijava na posao u opštini i GPS kategorija „Posao“ (kad dođu poslovi, Faza 4) |
| Telefon: SMS igraču koji nije online (sanduče poruka) |
| Tutorijal posle registracije |

**Posle sistema vozila (Faza 3)**
| Stavka |
|--------|
| ✅ Šapat u vozilu (`/cw`, korak 3.7) |
| Vlasnik postavlja pumpe na benzinskim stanicama iz GTA (`/napravimesto pumpa`, gde vozač staje) i GPS lokacije za njih |
| Vozila poslova i frakcija dobijaju gorivo kad se naprave, inače im se motor odmah gasi |
| ✅ Mesta gde se ne sme parkirati (korak 3.7; put se ne proverava, to čeka pauka u fazi 5) |
| ✅ Kanister (korak 3.3); vožnja bez dozvole (korak 3.4) |
| ✅ Anti-cheat za HP vozila (repair hack, korak 3.7). Ostaje: ulazak u zaključano vozilo |
| ✅ VIP: mesto za još jedno vozilo (Silver+) i sopstvena tablica upola cene (Gold) već postoje. Neon je urađen u koraku 3.7 kao deo tjuninga (Gold VIP upola) |
| Kad dođe policija (Faza 5): provera registracije i tablica, kazna i pauk za neregistrovano vozilo ili vozilo sa isteklom registracijom |
| Kad dođu vozila poslova i frakcija: `/resetvozila` i `/respawnveh` da ih vraćaju na njihova mesta |
| ✅ GTA radionice za tuning (Transfender i ostale) i Pay'n'spray ne menjaju lična vozila: drugi igrači ne vide promenu, a vozilo se vraća kakvo je bilo (naplaćena popravka u Pay'n'spray-u je u koraku 3.5) |
| ✅ Prodaja kuće (korak 4.1) i firme (korak 4.5) kroz `/ponudi` |
| Kad dođe policija (Faza 5): provera i oduzimanje dozvola, kazna za vožnju bez dozvole |
| Auto škola u El Coroni: vlasnik postavlja ulaz (`/napraviulaz`, pa izlaz unutra), šalter (`/napravimesto skola`) i GPS lokaciju |
| Kad dođe oružje kao predmet: oružje u gepeku |
| Kad dođu vozila poslova i frakcija: gepek za njih (npr. oprema frakcije) |
| Brisanje neaktivnog naloga (6 meseci): oslobađanje sačuvanih tablica |
| Izložbena vozila na pijaci mogu da se guraju; ako bude problem, vraćati ih na mesto kad se pomere |
| Kad dođu frakcije: kamere za njihova vozila (policija i hitna sa rotacijom izuzete); vozila poslova su urađena u koraku 3.6 |
| Kad dođe policija (Faza 5): neplaćene kazne u MDC-u, policija piše kazne ručno (`/ticket`) |

**Posle kuća (Faza 4) i frakcija (Faza 5)**
| Stavka |
|--------|
| Izbor spawna pri loginu: poslednja pozicija, kuća, sedište frakcije ili javni spawn |
| Nalog neaktivan 6 meseci: brisanje naloga i sve imovine (kuće, vozila, firme, posao); broj telefona se gasi ranije, uz telefon sa SIM karticom |
| Radio, frakcijski chat, megafon |
| VIP: popust na oglase (10/20/30%) |
| Sef: oružje i droga kao predmeti (kad oružje postane predmet, INV-3, i kad dođe droga) idu u isti meni sefa i gepeka (`storage.inc`) |
| Provala u kuću i obijanje sefa (Faza 6, kriminal), uz alarm |
| Skladište firme i frakcije: dodaje se kao novo mesto u `storage.inc` (meni je isti kao za gepek i sef) |
| Prodavnica oružja kao firma kad dođe dozvola za oružje (LIC-3, policija u Fazi 5); enterijer je izabran (Ammu-Nation, int 7) (21.11.2026.) |
| Vlasnik postavlja GPS lokaciju depoa kamiondžija (mesto `kamion` je postavljeno) (05.12.2026.) |
| Vlasnik postavlja sefove frakcija (`/izmenifrakciju [id]` → Sef ovde) i lidere (`/makeleader`); ormarići su postavljeni, vozila LSPD-a i hitne su dodata (07.12.2026.) |
| Megafon (`/m`) dolazi sa policijskim vozilima (korak policije) |
| Vlasnik proverava prolaz „Krov“ posle restarta (svet mu je ispravljen na 1004) i ponovo čuva sef frakcije (stari je sačuvan upola u podu); postavlja ormarić taksija napolju kod Unity (08.12.2026.) |
| Vlasnik postavlja sefove novinara i Armije (modovi ih nemaju; ormarići su postavljeni na mesta iz modova) (09.12.2026.) |
| Krov novinara nema zid za vrata lifta (ostaje samo ikonica) (09.12.2026.) |
| Skok sa zgrade: igrač izgubi HP, a umre tek posle teleporta i hodanja; u kodu nema ničeg što menja HP na taj način, čeka tačan opis (admin dužnost, god, koliko HP-a) (16.12.2026.) |
| FBI kao frakcija (u referentnim modovima postoji, vlasnik nije tražio) (09.12.2026.) |
| Policija: vlasnik testira; ostaju LAW-7 (alkotest, pauk), LAW-9 (dojava pucnjave), LAW-10 (uže iz helikoptera) (10.12.2026.) |
| Vozila vlade, ako vlada ostaje (modeli iz referentnog moda, mesta na parkingu opštine) (07.12.2026.) |
| Pljačka firme (kasa) kad dođe kriminal (CRIME-2, rat za biznise) (21.11.2026.) |
| Uniforme frakcija: ne pakuju se u kesu i ne idu u ormar (`Clothes_CanBag` zna samo za svakodnevnu odeću) |

**Posle povreda, smrti i policije (Faza 5)**
| Stavka |
|--------|
| Spawn posle smrti u bolnici; admin komanda za podizanje ranjenog igrača |
| Glad na nuli: kad dođu bolnica i ranjavanje, igrač može da padne ranjen umesto da HP stane na 20 |
| Poziv 911 ide policiji i hitnoj (sada ide adminima) |
| Oružje se daje samo preko `AC_GivePlayerWeapon` |
| Vrata ćelija u zatvorskom enterijeru da se otvaraju i zatvaraju (sada su nepomična i zatvorena) |
| VIP: `/vheal` ne sme da radi dok je igrač ranjen; `/vgoto` i `/vfix` ne smeju da rade u potjeri ili sa potragom |

**Napredni anti-cheat (Faza 7)**
| Stavka |
|--------|
| Lažna smrt (fake kill), spam konekcija i botovi |
| Automatske kazne za teleport i brzinu kad se pragovi provere u praksi |
| C-bug, drive-by, spam ulaska u vozilo i promene stanja, tuning van mehaničara |

### Odobreni sistemi (izbor vlasnika 28.10.2026.)
Brojevi mapa (#) su iz atlasa mapa. Svaka stavka se pre izrade predlaže vlasniku. ✅ ispred stavke znači da je urađena (datum je u „Urađeno“).

**Faza 2: novac, banka, payday, telefon, inventar**
| Stavka | Kako radi i sa čim se vezuje | Mapa |
|--------|------------------------------|------|
| Bankarski kredit | Iznos zavisi od nivoa, rata se skida na payday; ako se ne plaća, dug raste i blokira kupovine, a posle X dana se oduzima imovina | — |
| ✅ PIN za bankomat i karticu | Bez PIN-a nema isplate na bankomatu; posle 3 pogrešna PIN-a kartica se blokira na neko vreme | — |
| ✅ Lutrija | Tiket se kupuje do izvlačenja u zadato vreme; deo uplata ide u državnu kasu | — |
| Državna kasa sa donacijama | Igrači uplaćuju u budžet države (ECO-3, GOV-1), lista najvećih donatora | — |
| ✅ Prošnja (do nivoa 4) | Sitan novac od drugih igrača, ne radi kod spawna; dnevni limit po davaocu i log, da se novac ne prebacuje sa drugih naloga | — |
| ✅ Novčić i kockice uz opkladu | Oba igrača potvrde ulog, novac drži server dok traje bacanje, najveći ulog je ograničen, sve ide u log | — |
| ✅ Meni za ponude između igrača (vozila; kuće i firme dolaze sa Fazom 4) | Jedna komanda za prodaju vozila, kuće i firme: oba igrača blizu, potvrda dijalogom, log protiv prevare | — |
| ✅ Dodaci na telu (naočare, kape, torbe) | Predmeti iz prodavnice u inventaru, nose se na telu, igrač sam podešava položaj | — |
| Muzika: radio u vozilu, boombox, muzika sa linka | Radio stanice u vozilu, boombox kao predmet koji svira ljudima oko njega | — |

**Faza 3 i 4: vozila, imovina, firme, poslovi**
| Stavka | Kako radi i sa čim se vezuje | Mapa |
|--------|------------------------------|------|
| Limiter brzine (`/limit`) | Vozač zada najveću brzinu | — |
| ✅ Tehnički pregled | Registracija važi X dana, produžava se na tehničkom pregledu; policija proverava | — |
| Perionica | Plaćeno pranje vozila | Nema mapu; Pay'n'spray je ugašen (odluka vlasnika 02.11.2026), popravka i farbanje su samo kod mehaničara |
| ❌ Drive-thru (vlasnik 05.12.2026.: ne treba) | Naručivanje hrane iz vozila na prolazu restorana brze hrane | Prolazi postoje u GTA |
| Iznajmljivanje bicikala i skutera | Punkt sa vozilima, plaća se po satu, vozilo nestaje kad istekne | Mapa sa 7 malih punktova (LS: Unity stanica, kod opštine, kod bolnice, Downtown, Conference Center; Dillimore) |
| Stanovi i vikendice | Novi tipovi imovine pored kuće (PROP-1) | Stanovi #1161; vikend naselje #0318–#0328 |
| Imanje | Kupi se parcela, sadi se voće i drveće, bere i prodaje firmama (PROP-8) | Farme #1248–#1257, #1451–#1456, #0897–#0899 |
| Nadogradnje kuće: alarm | Alarm javlja vlasniku i policiji kad neko provaljuje (sef i ormar su urađeni 18.11.2026.) | — |
| Garaže sa enterijerom i nadogradnjom | Garaža na više mesta, sa nadogradnjom broja mesta (PROP-5) | #1118–#1125, #1580, #1876, #0841 |
| Prodavnica nameštaja sa pregledom | Pre kupovine kamera pokaže objekat (PROP-4) | Nema posebne mape |
| Kamp prikolica | Prikolica se vuče autom, a parkirana ima enterijer u koji se ulazi | Enterijeri #1367–#1369, salon prikolica #1370 |
| Hotel | Soba po danu za igrače bez kuće; može da bude mesto spawna | #1218–#1225, #1526 |
| Kripto farma | Video kartice u kući ili podrumu rudare valutu koja se menja za novac; broj kartica je ograničen, a kurs pada što je više farmi | #1348, #2106, #1835, #1650 |
| Zlatara | Kupovina i prodaja zlata po promenljivoj ceni; zlato donose ronilac i rudar | Enterijer #0407 |
| Kazino i kladionica kao biznis | Igre: blackjack, poker, rulet, kockice; kladionica na evente. Krupije kao posao samo ako se pokaže potreba, igre rade i bez njega | Kazino #0790, #1828–#1829, #1878; kladionica #1234–#1235 |
| DJ u klubu | Funkcija kluba, ne poseban posao: vlasnik ili DJ pušta muziku sa linka svima u klubu | — |
| Rudnik | Posao rudara za sve igrače; ako je rudnik firma, vlasnik dobija procenat od svake ture | #1287–#1288 |
| Poslovi: ronilac, košenje trave, lovac, poštar, utovarivač u luci, vozač autobusa po linijama | Ronilac vadi zlato za zlataru; lovac prodaje meso restoranima; poštar nosi pošiljke do kuća | Luka #0678–#0679 |
| Poslovi: građevinar, mašinovođa, prevoz starog gvožđa | Građevinar nosi materijal po gradilištu; mašinovođa vozi voz po stanicama; staro gvožđe ide na otpad | Gradilište #2128–#2130 |
| Posao traži dozvolu | Urađeno za mehaničara (dozvola za auto); važi za svaki novi posao: posao na kome se vozi može da se uzme samo sa dozvolom za to vozilo (kamiondžija: kamion, ribar: brod i ribolov, dostavljač: auto ili motor, pilot: letenje); bez dozvole posao odbija; ako policija oduzme dozvolu, igrač ostaje na poslu, ali ne može da radi ture dok je ponovo ne položi (JOB-1, LIC-1) | — |
| Kućica za čamac | Imovina na vodi, kao garaža za lični čamac: čamac stoji u njoj i tu se pojavljuje; traži dozvolu za brod (LIC-2) | Pristanište #2107–#2112, enterijer #1805 |

**Faza 5: frakcije, država, policija, hitna**
| Stavka | Kako radi i sa čim se vezuje | Mapa |
|--------|------------------------------|------|
| Medicinska karta | Izdaje je doktor iz bolnice (rang koji lider ovlasti) posle RP pregleda; statusi Zdrav, Ograničeno sposoban, Nesposoban; važi 3 meseca; uslov za dozvolu za oružje (LIC-3), ulazak u državne frakcije i neke poslove; zavisnik od droge dobija „Nesposoban“ dok se ne leči. Kad istekne, ništa se ne oduzima: karta se traži samo za novu dozvolu, frakciju ili posao. Dok bolnica nema igrače, admin sebi daje ulogu bolničara | — |
| Brak | `/propose`, venčanje sa svedokom, `/divorce`; supružnici dele ključeve kuće; prezime se ne menja, u `/stats` piše „u braku sa X“ | — |
| Izbori za gradonačelnika | Glasa se u opštini, od nivoa 3 naviše | Enterijer opštine (već ubačen) |
| Političke stranke | Stranke kandiduju ljude na izborima | — |
| Savezi između organizacija | Dve organizacije postanu saveznici (zajednički chat, bez napada na teritorije) | — |
| Zatvorska služba | Čuvari, otvaranje i zatvaranje ćelija (vezano za vrata ćelija iz Faze 5) | Zatvor (već ubačen) |
| Crna lista frakcija | Ko izađe ili bude izbačen iz državne frakcije, X dana (npr. 30) ne može da uđe u državne frakcije | — |
| Zakazani razgovori za posao | Lideri objave kad i gde frakcija prima nove članove, a igrači vide listu | — |
| Narko test | Policija testira igrača; pozitivan ako je skoro koristio drogu (CRIME-3) | — |
| Pojas i kaciga: policija | Policija proverava pojas i kacigu i piše kaznu (LAW-5); sam pojas i kaciga su urađeni (VEH-13) | — |
| Policija: kazneni poeni, blokada točka, razbijanje vrata, štit, `/backup` sa markerom, praćenje poslednjeg poziva | Dodaci na LAW-2 do LAW-8 | — |
| Hitna: nosila, lečenje zavisnosti, kreveti u bolnici | Dodaci na EMS-1; lečenje zavisnosti je vezano za drogu (CRIME-3) | — |
| Lanac oružja preko državnog skladišta | Vojska vozi materijal do skladišta policije i bandi (ARMY-1, CRIME-4) | Vojne baze #0995–#0997, #1661–#1663 |
| Agencija za plaćene ubice | Ugovori se primaju preko telefona; ubistvo nije CK bez odobrenja admina | — |

**Faza 6: kriminal**
| Stavka | Kako radi i sa čim se vezuje | Mapa |
|--------|------------------------------|------|
| Pljačka banke u timu | Dogovor, poziv ekipe, C4, utovar para; minimum policajaca na dužnosti (CRIME-5) | Banka (ubačena) |
| Pljačka prodavnice sa zastrašivanjem | Iznos raste dok igrač drži prodavca na nišanu | — |
| Pljačka zlatare, kladionice i opštine | Isti sistem kao pljačka prodavnice, veći plen | Zlatara #0407, kladionica #1234 |
| Rat za biznise | Mafije se bore za „zaštitu“ firmi i dobijaju deo prihoda (CRIME-2) | — |
| Grafiti na teritorijama bandi | Banda farba grafite na svojoj teritoriji (CRIME-1) | — |
| Zakazan okršaj bandi | Napad na teritoriju se najavi, a borba počinje u zadato vreme | — |
| Prodaja teritorije drugoj bandi | Lider proda teritoriju drugoj bandi, uz potvrdu obe strane | — |
| Narko laboratorija | Pravljenje droge u laboratoriji (CRIME-3) | #0117–#0118, #0854 |
| Skrivena pošiljka droge | Kupac dobije lokaciju na kojoj je droga skrivena | — |
| Krađa vozila po porudžbini | „Donesi auto modela X“, sa markerom na radaru (CRIME-8) | — |

**Faza 7: eventi i ostalo**
| Stavka | Kako radi i sa čim se vezuje | Mapa |
|--------|------------------------------|------|
| Event sistem | Admin pokrene event, igrači se prijave sa `/join` i dobiju nagradu: trke sa checkpoint-ima, drift, derbi, dueli 1 na 1 sa statistikom, DM arena, boks meč | Trke #0459, #0490; arene #0846, #0903, #0904, #0914, #0934, #0946, #0953 |
| Teretana | Učenje stila borbe za novac | #0427, #0145, #0011, enterijer #0973 |
| Streljana i veštine oružja | Veština svakog oružja raste vežbom na streljani | #0130, #0805 |
| Sigurne zone | Oko spawna, bolnice i opštine nema štete ni izvlačenja oružja; policija na dužnosti je izuzeta | — |
| Bilbordi | Igrač plati da mu se tekst neko vreme prikazuje na bilbordu | Mapa sa 7 praznih ekrana (LS: Pershing Square i Market) |
| Tezge sa hranom i automati za piće | Kupovina hrane i pića na ulici (HEALTH-5) | GTA objekti, postavljaju se po gradu |
| Kućni detalji | Kucanje na vrata (`/knock`), interfon, lift u zgradama | — |
| Granični prelaz između gradova | Kontrola na izlazu iz grada, može da je drži policija ili vojska | #0402, #0641, #1082–#1083, #1884–#1885 |

### Potencijalno (možda, možda ne)
| Stavka |
|--------|
| Dostignuća sa nagradama (npr. 100 sati igre, 50 vožnji taksija) |
| Nedeljna nagrada za aktivnost |
| Oružje vidljivo na leđima kad nije u ruci (koristi ga dosta servera) |
| Skok padobranom kao plaćena atrakcija |
| Avio linija između gradova: pilot leti, putnici kupuju kartu |
| Aukcija kuća: kuća oduzeta zbog neplaćenog poreza ili kredita ide na licitaciju |
| Tezge na pijaci: igrač iznajmi tezgu i prodaje svoje predmete (mapa centralne pijace #1868–#1871) |
| Podrum u kući kao nadogradnja (mape #1348, #2106) |
| Inkasator: oklopnim vozilom vozi novac do banaka i bankomata, može da bude opljačkan |
| Rad u zatvoru skraćuje kaznu |
| Fudbal (mapa #1397–#1398), ankete (`/poll`), NPC pratilac, tajni admini, VIP kozmetika |
| Prijava prebivališta kao uslov za neke poslove ili kredit |
| „Najbolji radnici“ (retko se koristi) i dugovi među igračima (retko se koristi kao sistem, obično je RP) |
| Praznični eventi (novogodišnje mape i zadaci) |
| Recept od doktora za lekove (traži doktora stalno na dužnosti; ima smisla tek kad postoje droga i hitna) |

### Čeka odluku vlasnika
| Stavka |
|--------|
| Da li vlasnik automatski ima VIP pogodnosti (sada ih nema, `/vc` ima zbog moderacije) |
| Gepek na Infernusu se vizuelno ne otvara (hauba se otvara, `/gepek` radi): verovatno Infernus u igri nema gepek koji se pomera; vlasnik proverava `/v gepek` na drugom vozilu (Sultan, Premier) (19.11.2026.) |
| Vozila sama menjaju boju: vlasnik je primetio na ličnim vozilima pre poslednjih izmena i javiće ako se ponovi (koje vozilo, kada, iz koje u koju boju); admin `/veh` sada bira boju jednom pri pravljenju (19.11.2026.) |
| Presvlačenje iz `/inv` radi i pored mesta „odeca“, koje je postavljeno napolju (1521, -1710): da li ostaje tako, da li se mesto pomera unutra ili se kesa oblači samo kod kuće (18.11.2026.) |
| Da li je „trafika“ naša prodavnica 24/7 ili posebno mesto (kockice i novčić su sada u 24/7) |
| Da li VIP dobija više nameštaja po kući (sada samo admin `/setmesta namestaj`) (19.11.2026.) |
| Rupa na mestu starog butika kod auto pijace (1686, -1186): u kodu nema uklanjanja tamo; čeka proveru vlasnika posle potpunog gašenja igre (24.11.2026.) |

### Može bilo kada
| Stavka |
|--------|
| Posle `/unjail` ili isteka kazne vratiti igrača na mesto gde je bio pre zatvora (sada ide na aerodrom) |
| Ormar kao komad nameštaja koji se postavlja mišem (sada radi bilo gde u domu) |
| Bojenje nameštaja teksturama iz igre |
| Kad se pomeri ili proda nameštaj, spustiti predmete koji su stajali na njemu (TV na stolu) |
| Opis izgleda karaktera (`/examine`), akcenti (`/accent`) |
| `/try` (nasumično „uspeo“ ili „nije uspeo“) i `/todo` (radnja i govor u jednoj poruci) |
| Izbor skina pri registraciji iz ponuđene liste po polu, umesto nasumičnog |
| `/aka`: svi nalozi sa iste IP adrese ili serijskog broja, uz istoriju promene imena |
| Aktivnost tima: odgovoreni reportovi, kazne i sati na dužnosti po adminu, sa pregledom za vlasnika |
| Selfie kamera |
| Report bez igrača, npr. `/report zaglavio sam` (čeka odgovor vlasnika) |
| VIP: `/setvip` za igrača koji nije online; prelazak na viši nivo bez gubitka preostalih dana |
| VIP: besplatna promena imena jednom mesečno (Gold) |
| Email i povratak lozinke (uz web panel) |
| Happy hour da se pamti posle restarta servera (sada se gubi); može da koristi tabelu `server_vars` kao fond lutrije |
| Prodavnica odeće sa slikama predmeta (sada je lista sa imenima) i više modela dodataka |
| Ako neki dodatak loše stoji na nekom skinu: ispravka položaja po skinu (fiksno, ne pomera igrač) |
| Žeđ uz glad: druga okrugla oznaka (plava) pored gladi, kad se napravi žeđ |

### Urađeno
| Datum | Stavka |
|-------|--------|
| 21.10.2026. | Čišćenje open.mp paketa, plan projekta, katalog sistema, odluke, ekonomija |
| 21.10.2026. | Git i GitHub repo (jedini autor skollnik) |
| 21.10.2026. | MySQL (XAMPP) i uputstvo, pluginovi (mysql, sscanf, Pawn.CMD, streamer, bcrypt, crashdetect) |
| 21.10.2026. | VS Code: kompajliranje (Ctrl+Shift+B) i pokretanje servera |
| 21.10.2026. | Kostur gamemode-a sa vezom na bazu; ime servera na jednom mestu u kodu |
| 21.10.2026. | Nalog: registracija i login (bcrypt), Ime_Prezime format, izuzeci imena (`/dozvoliime`, `/zabraniime`), pol, godine, nasumičan skin, spawn na aerodromu, čuvanje podataka |
| 21.10.2026. | Dopune logina: poslednja prijava, zaključavanje posle pogrešnih lozinki, `/promenilozinku`, kamera |
| 21.10.2026. | RP chat (`/s`, `/l`, `/w`, `/me`, `/do`, `/ame`, `/b`, `/o`, `/pm`) i `/pomoc` |
| 23.10.2026. | Jedinstven izgled sistemskih poruka; zaštita od `%` u tekstu igrača |
| 23.10.2026. | Admin i helper sistem, deo 1 (nivoi, duty, report, ask, newbie chat, alati, logovi) |
| 23.10.2026. | `/ooc`, `/ado`; igrač sam isključuje chatove |
| 23.10.2026. | Oznaka iznad imena za tim na dužnosti, admin skin na dužnosti |
| 23.10.2026. | Dodatne admin komande: `/cc`, `/ao`, `/fixveh`, `/flip`, `/disarm`, `/ann`, `/settime`, `/setweather`, `/gotopos`, `/mypos` |
| 23.10.2026. | Sistem mapa (`gamemodes/maps/`); prva verzija uređenja aerodroma obrisana na zahtev vlasnika |
| 23.10.2026. | Admin sistem, deo 2: kick, ban (privremeni, trajni, offline, IP), warn, mute, newbie mute, admin zatvor, PM spy, provera bana, upozorenje za istu IP adresu |
| 23.10.2026. | Uputstvo za mapiranje (obrisano 27.10.2026. na zahtev vlasnika) |
| 24.10.2026. | Osnovni anti-cheat: oružje, jetpack, HP, armor, novac, teleport, brzina, flood, boje u chatu, `/aclog` |
| 24.10.2026. | Prikaz HP-a, armora, oružja, brzine i pinga dok admin posmatra igrača |
| 24.10.2026. | Oznaka poruke prati ko je uradio akciju ([ADMIN] ili [HELPER]) |
| 27.10.2026. | Ispravke: flood zaštita, zaključavanje po IP-u, bezbedan odloženi kick, ograničene komande u zatvoru, brisanje oružja pri smrti |
| 27.10.2026. | Prerada koda (`Account_Name`, `Staff_ParseTarget`, `Staff_CooldownLeft`), čišćenje komentara |
| 27.10.2026. | Pregled rizika i postupak provere (`docs/RISKS.md`) |
| 27.10.2026. | VIP sistem: Bronze, Silver, Gold, `/vip`, `/vc`, `/vips`, `/setvip`, kraće pauze, istorija dodela; cene 3/5/10 € odobrene |
| 27.10.2026. | Ispravke anti-cheat-a: lažne uzbune za teleport i armor, pogrešan kick za oružje; `/specoff` poruka |
| 27.10.2026. | Kanali (`/kanali`): uključivanje i isključivanje svih chatova i obaveštenja, zaključani na dužnosti |
| 27.10.2026. | VIP: oznaka [VIP] iznad glave, ime u boji u OOC chatovima, `/vtag`, `/vskin`, `/vtime`, `/vweather`, `/vcolor`, `/vfix`, `/vgoto`, `/vheal`, rezervisana mesta |
| 28.10.2026. | Prve mape: opština spolja i parking ispred nje, ograđena auto pijaca, enterijeri opštine, policije i zatvora |
| 28.10.2026. | Izbor sistema iz liste 1–118: odobreno upisano u „Odobreni sistemi“, a „možda“ u „Potencijalno“ |
| 29.10.2026. | Banka spolja i enterijer banke, natpis BANKA na pozorištu pored banke, mape se vide i iz daljine |
| 29.10.2026. | `/vskin` sa slikama skinova (zajednički meni sa slikama modela) |
| 29.10.2026. | Ulazi i izlazi (F, `/udji`, `/izadji`) sa admin alatima; mesta za šaltere, bankomate i prodavnice |
| 29.10.2026. | Novac sa logovima, banka, bankomat, transfer, `/daj`; sve cene u `core/economy.inc` |
| 29.10.2026. | Payday na pun sat sa AFK proverom, nivoi, happy hour, `/stats`; VIP bonus na platu i +1 respect za Gold |
| 29.10.2026. | Stvarno vreme, HUD (sat, datum, kvart), GPS sa upravljačem checkpoint-a, `/tp` preko GPS lokacija |
| 29.10.2026. | Opština (lična karta), `/licna` |
| 29.10.2026. | Inventar (10 mesta + VIP), predmeti, bacanje i podizanje, prodavnice 24/7 |
| 29.10.2026. | Telefon: broj, pozivi, SMS, kontakti, 911, biranje broja za Silver i Gold VIP |
| 29.10.2026. | Ispravke posle testa Faze 2: datum na HUD-u iznad sata (išao je preko armora), lična karta u dijalogu, ID-jevi ulaza, mesta i GPS-a se ponovo koriste, brisanje ulaza čisti njegov enterijer, bankomat okrenut ka igraču, F baca cigaretu i flašu, ponovljena poruka je spam samo u 10 s, `/pozovi` više ne daje mute, kontakt se prikazuje kao „Ime (broj)“, spec prati enterijer i svet, učitava objekte i ponovo kači kameru posle teleporta igrača, teleport tokom speca ga prekida, jasnija poruka za VIP komande |
| 29.10.2026. | Glad (HEALTH-5): traka ispod novca, hrana i piće je pune, na nuli se gubi HP do 20, `/setglad` |
| 29.10.2026. | Telefon sa SIM karticom: telefon i SIM odvojeno, izbor broja, kredit i dopuna (24/7 i sa računa), meni `/telefon`, javni imenik, 30 kontakata, SMS iz kontakata, gašenje broja posle 6 meseci; `/promenibroj` ukinut |
| 29.10.2026. | Strelice na vratima (meni sa slikama), nivo po formuli (sledeći nivo × 4), happy hour po broju plata; otvoreno piće se ne vraća u inventar |
| 29.10.2026. | Podešavanja (ACC-9): `/podesavanja` sa delovima HUD-a i kanalima (traka gladi se uvek vidi); melodija telefona u meniju `/telefon` (5 melodija, čuje se i okolo); `/hud` se pamti. Odluka: vozilo se prodaje samo drugom igraču |
| 30.10.2026. | HUD od tekstura iz igre: datum na pločici, traka gladi sa ikonom hamburgera koja trepće kad je igrač gladan, kvart na pločici sa ikonom, logo servera sa ID-jem i brojem igrača (može da se sakrije u `/podesavanja`) |
| 30.10.2026. | PIN kartice: postavlja se u banci, bankomat ga traži, 3 pogrešna = blokada 30 min (šalter odmah odblokira) |
| 30.10.2026. | Opklade `/kockice` i `/novcic`, prošnja `/prosim` i `/udeli`, lutrija `/loto` (svakog sata u :30, jedan tiket po igraču) |
| 30.10.2026. | Dodaci na telu: prodavnica odeće (`/napravimesto odeca`, `/kupi`), 3 naočare, polucilindar, panama šešir, zimska kapa, kačket, ranac i torba; `/dodaci` (stavi/skini, položaj mišem, vrati na početni). Kockice i novčić se kupuju u 24/7 i trebaju za opkladu. Prošnja se prekida kad igrač ustane ili uđe u vozilo. Lutrija piše „svakog sata“ |
| 30.10.2026. | Bankovni račun: otvaranje na šalteru ($100, lična karta) uz karticu i nasumičan PIN, novi PIN $50; bez računa plata, dobitak i startnih $3.000 čekaju na šalteru. Dodaci na telu imaju fiksne položaje (bez pomeranja mišem) |
| 30.10.2026. | Novi HUD (logo od oblika gore desno, okrugla oznaka gladi sa procentom); sat, datum, ID i broj igrača dole desno. Otvaranje računa besplatno. Popravljene naočare (bile su u glavi) i zimska kapa (bila je okrenuta) |
| 30.10.2026. | Ranac pomeren unazad i proširen; logo bez oznake (samo ime servera); `/setrespect` i `/setlevel` više ne izazivaju skok za više nivoa |
| 30.10.2026. | Faza 3, korak 3.1: lična vozila (`/v`, parkiranje, nestajanje 5 min posle odjave), tablice, ključ i jedna kopija, motor N, brava Y, svetla, hauba, gepek, gorivo i benzinske pumpe (`/gorivo`), brzinomer, `/dajvozilo`, `/obrisivozilo`, `/resetvozila`; VIP `/vcolor` i `/vfix` samo na svom vozilu; ranac ponovo podešen; dodaci posle restarta servera više ne ostaju vidljivi |
| 30.10.2026. | Ispravke posle testa 3.1: nalog se ponovo čuva u bazi (pozicija, nivo, račun, dodaci posle izlaska), HUD se više ne duplira posle smrti, rezervoar se toči do punog, obrisani ID-jevi GPS-a, ulaza i mesta se ponovo daju (i vozilima), hamburger pomeren desno, veća slova logoa, urađene stavke u „Odobreni sistemi“ označene sa ✅ |
| 30.10.2026. | Dopune vozila: vozila stalno u svetu (neaktivni 14 dana se ne pojavljuju), kopija ključa radi i kad vlasnik nije tu, motor se pali 1,5 s, upaljeno vozilo vozi i igrač bez ključa, registracija i tehnički pregled (`/registruj`, 60 dana, mapa u Willowfield-u, `/napravimesto pregled`), admin `/atune`, `/resetvozila [sekunde]` sa odbrojavanjem, `/vinfo`, `/gotoveh`, `/getveh`, `/respawnveh`, `/setgorivo`, `/napravimesto` sa listom, sve komande u `/pomoc` i `/ahelp` |
| 31.10.2026. | Tablice u policiji (`/tablice`: prve $300, nove nasumične $1.500, sopstvena $60.000, Gold VIP upola), postavljanje pored vozila (`/v tablice`), admin `/resettablice`; tehnički pregled sada samo registruje; 42 kamere po Los Santosu sa svojim ograničenjem (`/napravikameru`, `/obrisikameru`, `/kamere`), kazne vlasniku vozila (`/kazne`, plaćaju se u opštini ili policiji, blokiraju registraciju) |
| 31.10.2026. | Korak 3.2: auto pijaca (`/pijaca`, `/kupivozilo`; gotovina ili račun, pola rezervoara), prodaja i zamena vozila (`/ponudi`, 5% takse, najmanje $1.000), sačuvane tablice pri prodaji, VIP mesto za vozilo; admin meniji (`/aigrac`, `/izmenivozilo`, `/izmeniulaz [id]`, `/izmenimesto`, `/izmenigps`, `/izmenikameru`, `/dodajgps`, `/setvip`), nove admin komande (`/proveriinv`, `/dajpredmet`, `/uzmipredmet`, `/kazne [igrac]`, `/ponistikazne`, `/setlicna`, `/odblokirajpin`, `/givebank`); meni vozila u `/v`; natpis kamere 40 m; provera svih komandi u pomoći |
| 31.10.2026. | Bolnica spolja sa parkom ispred nje i enterijer bolnice |
| 02.11.2026. | Dopune 3.2: `/atune` u GTA meniju sa leve strane i sa kamerom na vozilo, admin sopstvene tablice (`/resettablice [id] [tablica]`, meni `/izmenivozilo`), u `/v` se vide slobodna i VIP mesta, GTA radionice i Pay'n'spray ne menjaju lična vozila (boja se više ne menja pri postavljanju tablica) |
| 02.11.2026. | GTA radionice (Transfender, Loco Low Co, Wheel Arch Angels) i svi Pay'n'spray-evi su zatvoreni: vozilo se odbija od vrata; admin daje dodatna mesta za vozila (`/setmesta [igrac] [0-5]`, i u `/aigrac`); `/atune` na poslednjoj strani nudi „Prva strana“ |
| 02.11.2026. | Korak 3.3: gepek kao inventar (`/gepek`, admin `/proverigepek` i „Isprazni gepek“ u `/izmenivozilo`), kanister od 10 l (puni se peške sa `/gorivo`); GTA radionice i Pay'n'spray zatvoreni kapijom umesto zone |
| 03.11.2026. | Kanister pamti litre (ostatak ostaje, dopuna na pumpi), bilo koji taster prekida sipanje bez izbacivanja iz vozila, zaključano vozilo ne otvara haubu ni gepek |
| 03.11.2026. | Kanister se puni koliko igrač upiše (prvo delimično puni); korak 3.4: auto škola (`/skola`, teorija i vožnja, 6 dozvola), poligon kod aerodroma, `/dozvole`, `/pokazidozvole`, upozorenje za vožnju bez dozvole, admin `/setdozvola` i `/rutaskole`; pregradak odbačen (retko se koristi) |
| 04.11.2026. | Auto škola u El Coroni: nove teksture GTA zgrade (tabla "AUTO SKOLA", bez murala i grafita), tabla iznad ulaza, ograda, podignuta rampa, lampe, čunjevi, znak STOP, klupa i saksije; mapa u San Fierru i poligon kod aerodroma obrisani; rute ispita kreću sa parkinga u El Coroni |
| 04.11.2026. | Ograda, rampa i lampe oko parkinga auto škole uklonjene na zahtev vlasnika |
| 04.11.2026. | Tabla "AUTO SKOLA" premeštena na trotoar bliže putu, veći natpis iznad ulaza, čunjevi i znak STOP uklonjeni |
| 04.11.2026. | Auto škola vraćena na izgled iz uobičajene prakse (plava traka i natpis "AUTO SKOLA" iznad ulaza), tabla na stubu uklonjena |
| 04.11.2026. | Natpis "Auto skola" na vozilu za ispit |
| 04.11.2026. | Ispit: igrač se stavlja u vozilo tek kad se učita (brod, helikopter i ostala vozila) |
| 04.11.2026. | Duža ruta za brod; helikopter na otvorenoj pisti, bez udaranja u most |
| 04.11.2026. | Kamera opet ispisuje razlog kazne (poruka je bila preduga) |
| 06.11.2026. | Saksija sa parkinga auto škole uklonjena; ostaje samo nevidljiv sudar tankog stuba (deo GTA zgrade) |
| 06.11.2026. | Pojas i kaciga (`/pojas`, `/kaciga`): udes, izbacivanje kroz šoferšajbnu, kamere, ispit, kaciga u prodavnici odeće |
| 06.11.2026. | Kaciga se stavlja i na motoru; tabla "AUTO SKOLA" na stubu na uglu parkinga vraćena |
| 19.11.2026. | Ispravke 4.4: odbijena probna boja ili paintjob kod mehaničara se uvek vraća; `/resetvozila` vraća i rent i vozila poslova; `/vinfo` i `/kinfo` u dijalogu kao `/check`; garderoba se može obući na admin dužnosti; sef se pomera iz menija (25 cm, 15°, uvek na podu); nameštaj i sef ne smeju na izlaz; država otkupljuje i sef (50%) |
| 20.11.2026. | Mape za firme: 6 mapiranih enterijera (dva 24/7, supermarket, prodavnica na pumpi, restoran, prodavnica oružja) i lista enterijera firmi sa pregledom `/enterijerifirmi` |
| 20.11.2026. | Vlasnik testirao 4.3b i 4.4 (kuće, sef, nameštaj sa kolizijama): sve radi |
| 21.11.2026. | Izabrani enterijeri firmi: 24/7, oružje, Cluckin' Bell, Ten Green Bottles, Pig Pen, Binco iz igre i mapirani kineski restoran; ostali kandidati i 6 mapa obrisani; benzinska bez enterijera |
| 21.11.2026. | Kineski restoran izbačen; restoran je Cluckin' Bell |
| 21.11.2026. | Korak 4.5, firme: 24/7, restoran, bar, klub, odeća, benzinska; `/kupifirmu`, `/firma` (kasa, cene, roba, ime, ulaznica, zatvaranje, prodaja), `/kupi` u firmi, porez po plati, neaktivnost, `/ponudi`, admin komande |
| 23.11.2026. | Jetpack admina više ne prijavljuje brzinu pešaka; ulaz u restoran je kod vrata; 11 spoljnih mapa za firme (butik, kafić, benzinska u Idlewood-u, pet marketa, tri picerije) |
| 23.11.2026. | Mape posle pregleda: originalni natpisi, tabla TEMPO, uklanjanje GTA objekata (picerija više ne treperi), Eko benzinska; roba po artiklu (do 100), ulaznica za bar, `/setmesta firme` i spisak firmi u `/firma` |
| 23.11.2026. | Porez: oduzimanje kad dug pređe 1%; ulaznica samo za klub; vraćeni butik, market, dve picerije i prva benzinska sa uklanjanjem GTA objekata; izbačeni Tempo, Billa, Konzum i Eko |
| 23.11.2026. | Izbačeni market, obe picerije i prva benzinska (pod treperi zbog same mape); nova benzinska OMV u Temple-u |
| 23.11.2026. | Benzinske kao u igri; butik zamenjen prodavnicom SECONDHAND sa njenim enterijerom; izbor enterijera po firmi (`/izmenifirmu`) |
| 05.12.2026. | Izbačeni aksesoari, SEVEN 24 i Balkan Caffe; SECONDHAND postao NOVA MODA; enterijeri McDonald's-a i picerije po referentnom modu, dva enterijera za kafić |
| 05.12.2026. | Lista enterijera firmi očišćena: ostali samo 24/7, Well Stacked Pizza, Jay's Diner, Pig Pen i Nova Moda; sve firme na enterijeru po tipu |
| 05.12.2026. | McDonald's obrisan (Burger Shot kao u igri); tri kandidata za spoljnu mapu kafića |
| 05.12.2026. | Kafić je terasa kod opštine; Cafe Central i ostali kandidati obrisani |
| 05.12.2026. | Firma bez enterijera (kupovina na mestu, do 15 m) i pomeranje izlaza firme u `/izmenifirmu` |
| 05.12.2026. | `/kupi` van dometa kaže gde sve radi (firma, 24/7, odeća, nameštaj) umesto samo 24/7 |
| 05.12.2026. | `/setname` menja ime vlasnika i na kućama i firmama; porez na kuću po plati (ECO-3); ADM-5 završen |
| 05.12.2026. | Kamiondžija (JOB-2): depo sa mapom, šleperima i prikolicama kao u referentnom modu, 6 tura, skill 1–5, admin komande `/ture`, `/napravituru`, `/izmenituru`, `/setskill`; dostava robe firmama izbačena (odluka vlasnika) |
| 05.12.2026. | Zajednički skill za poslove (`/setskill` sa izborom posla); šleper i prikolica se vraćaju u depo kad tura propadne; osmi šleper; izbacivanje sa porukom o zabrani u opštini (mrežne granice); obrisani engleski natpisi u opštini; `/tp` po kategorijama |
| 05.12.2026. | Korak 5.1, frakcije: 6 rankova, lider i admin upravljaju članovima, dužnost i uniforme kod ormarića, `/f` `/r` `/d`, vozila frakcija, plata po ranku uz dužnost, budžet; LSPD, Bolnica Los Santos i Vlada napravljene |
| 06.12.2026. | Vozilo frakcije više ne traži ključ (pali ga svaki član) i vozi se i van dužnosti; ime u boji frakcije na dužnosti (i u TAB listi); uniforme stalne po tipu frakcije, lider menja samo imena rankova |
| 07.12.2026. | Imena rankova stalna po tipu frakcije (lider ih ne menja); bolnica je „Hitna pomoc“; sef frakcije (`/fsef`, admin ga postavlja, ostavlja svako, uzima lider); 13 vozila LSPD-a i 4 hitne iz referentnog moda; kapija garaže i rampa LSPD-a (sirena ili `/kapija`); `/izmenivozilo` radi i za vozila frakcije (parking, boja, brisanje) |
| 08.12.2026. | `/obrisivozilo` briše i vozilo frakcije; natpisi na vozilima se ne vide kroz zemlju; sef frakcije je objekat kao u kući (admin ga postavlja i pomera, `/fsef` ili F); krila prolaza u stanici policija spušta (F ili `/kapija`); ograda oko dvorišta LSPD-a kao u referentnom modu |
| 08.12.2026. | Taksi frakcija (TAXI-1): 7 vozila kod Unity stanice, `/fare`, naplata pri ulasku, poziv 444 i `/prihvatitaksi`; sef frakcije se pomera strelicama mišem i sam legne na pod; vrata na krovu LSPD-a iz referentnog moda; vlada ostaje |
| 08.12.2026. | Vlada (GOV-1): gradska kasa, plate iz kase, `/porez`, `/budzet`, `/gov`; kamere kažnjavaju vozila frakcija (ne za brzinu uz sirenu); taksi je „Taxi“ sa dužnošću i uniformom; izlaz vrata u tuđem enterijeru deli njegov svet; sef više ne tone u pod |
| 09.12.2026. | F na vozilu frakcije za čijim volanom neko sedi više ne izbacuje vozača (putnik je tako prekinuo smenu taksisti) |
| 09.12.2026. | Taksimetar na svakih 15 s ($1–50) sa prikazom na ekranu; vozila bandi i mafija bez punog rezervoara posle respawna; frakcije SAJ (novi tip), Novinarska agencija i Armija sa bazama, mapama (SAJ enterijer, vojna baza) i vozilima iz referentnih modova; vrata „SAJ“ |
| 09.12.2026. | Taksimetar iznad brzinomera; uklonjen sef iz mape SAJ enterijera; kapije SAJ-a (2) i novinara (2) i vrata u SAJ sedištu; lift SAJ-a (garaža, krov, sedište), novinara (krov) i vojske (heliodrom); mapa helidroma na krovu novinara; enterijer vojske (506 objekata); ulazi „Novinarska agencija“ i „Armija“; natpisi garaža u vojnoj bazi bez pokvarenih slova |
| 09.12.2026. | Meni lifta odozgo nadole (krov, garaža, sedište); vojni prelaz se zove „Stepenice“; ulaz Armije spušten na pod (u modu visi 5 m u vazduhu); ormarići novinara i Armije na mestima iz modova; meni komandi bez `%s` više ne piše upozorenje u log (`/dodajgps`) |
| 09.12.2026. | Zatvorena vrata lifta (18756/18757, kao u liftu referentnog moda) na stanicama SAJ-a i kod novinara, okrenuta prema najbližem zidu; lift i ulaz novinara pomereni sa otvorenog parkinga do zida zgrade |
| 09.12.2026. | SAJ lift: krov, sedište, garaža; uklonjena vrata lifta kod ulaza novinara; ulaz Armije ispred vrata magacina u bazi (2790.5, -2400.1) |
| 09.12.2026. | Lift novinara sa tri stanice (krov, agencija, parking), parking i agencija otvoreni za sve; uklonjen ulaz 9; HEALTH-1 – 4 zatvoreni kao u većini modova (bolnica, 50 HP, bez naplate) |
| 10.12.2026. | Policija (LAW-1 – LAW-6, LAW-8) sa imenima komandi kao u referentnim modovima: oprema, tazer, lisice, vođenje, stavljanje u vozilo, potraga, hapšenje sa ćelijama u zatvoru i kaucijom, kazne, pretres i oduzimanje, megafon, MDC, pojačanje, prepreke i ekseri; imena drugih modova uklonjena iz dokumentacije i komentara |
| 10.12.2026. | Bolnički krevet posle smrti sa računom $100; opadanje potrage; lisice zaključavaju u vozilu, `/drag` izvlači; istek kazne; odbrojavanje zatvora na ekranu; `/pdoprema` na ormariću; lift u agenciji premešten na mesto vlasnika |
| 16.12.2026. | Krevet u bolnici uvek radi (animacija posle spawn-a, biblioteka CRACK se učitava); `/pdoprema` za vojsku; ulaz i izlaz SAJ-a okrenuti od vrata |
| 16.12.2026. | Tazer kao pištolj sa prigušivačem; hapšenje samo kod policije; okreti dolaska za SAJ lift, ulaze u stanicu i lift novinara |
| 20.11.2026. | Sef kao bankomat (ispred vlasnika, okrenut ka njemu, na podu, `/kuca` → Sef → „Pomeri“), novi model; ColAndreas: nameštaj ne može kroz zid ni da lebdi, predmeti za pod padaju na pod ili sto; čišćenje diska |
| 19.11.2026. | Korak 4.3b i 4.4: admin `/kinfo` (`/hinfo`); `/setmesta [igrac] [vozila|kuce|namestaj] [broj]` i spisak mesta u `/kuca`; ormar za svaku kuću i stanovnika, magacin („Stare stvari“ u `/ormar`) za stvari iz izgubljenog doma; sef kao predmet koji se postavlja mišem; nameštaj (prodavnica `namestaj`, `/namestaj`, 10 kategorija sa slikama, prodaja 50%, limit 30/50/80) |
| 19.11.2026. | Pad pri učitavanju enterijera (ulazak na server u kući) više ne zaključava vrata kao da je igrač u borbi; pad i davljenje se ne računaju kao šteta iz borbe |
| 19.11.2026. | Jetpack: skida se uz brisanje animacije (igra posle prima novi); ako jetpack ne stigne (u padu), admin dobija poruku umesto „dobili ste“; skidanje na F gasi jetpack, pa se onaj na zemlji ne može ponovo uzeti. Poruka o limitu kuća za VIP više ne nudi VIP mesto koje igrač već ima |
| 18.11.2026. | Ispravke 4.3: admin nivoa 5+ više ne dobija kick za jetpack (u vazduhu ga server samo skine ako je ugašen, `/jetpack` ga daje ponovo kad ga admin nema); prodaja kuće kaže tačno šta ne valja (sef, garaža, parking, prodavac nije kod kuće); `/izmenikucu` u naslovu ima vlasnika; vlasnik koji iseli stanara vraća mu poslednju plaćenu kiriju; reč „skin“ izbačena (predmet je „Garderoba“, ormar bira garderobu preko slika) |
| 18.11.2026. | Korak 4.3: sef u kući ($5.000, novac i 10/20/30 predmeta, `/sef` ili F, logovan; prodaja tek kad je prazan), iznajmljivanje soba (`/iznajmisobu`, `/napustisobu`, kirija $0–300 po plati, stanari u `/kuca`), razgledanje kuće na prodaju 5 min, odeća u prodavnici ($500, kesa) i ormar (`/ormar`, 3/5/8); vozila neaktivnog vlasnika (30 dana) se brišu uz 50% plaćene cene; admin `/jetpack` (`/rocketman`) i `/god` za nivo 5+ na dužnosti; gepek i sef dele isti meni |
| 18.11.2026. | Ikonica sopstvene kuće se uvek vidi (pravi se na prvom spawnu); `/respawnveh` i ostale admin komande nalaze i vozilo koje je posle uništenja vraćeno u garažu; iznajmljivanje soba otpada |
| 18.11.2026. | Anti-cheat više ne prijavljuje popravku posle mehaničara (proverava samo HP i gume, prihvata zakasnelu potvrdu klijenta) |
| 16.11.2026. | Na mapi samo kuće na prodaju i sopstvena kuća; `/gotoveh` za vozilo u garaži kaže gde je, a `/getveh` ga vadi iz garaže; neaktivna kuća ostaje na 50% (odluka vlasnika) |
| 16.11.2026. | Ispravljena poruka kad je garaža puna (`/garaza` i `/v parkiraj`): sada piše zauzeto/ukupno |
| 16.11.2026. | Dopune 4.1/4.2: enterijeri po oceni referentnog moda (27, migracija postojećih), pomeriv izlaz, `/gotokuca`, kraće poruke za `/izmenikucu` i `/napravikucu`; posle smrti bolnica sa 50 HP i bez zabrane vrata; kuća pri ulasku (10 min van servera) i posle zatvora; `Utils_FreeDbId` za sve module; parking u garaži; garaža se postavlja iz vozila; `/getveh` ne pravi parking; neon se odmah vidi u tjuningu; poruka o parkingu sa tačnim razmakom |
| 16.11.2026. | Korak 4.1 i 4.2: kuće (pravljenje u igri, 18 enterijera iz igre, kupovina, meni `/kuca`, prodaja državi 70% i igraču preko `/ponudi`, `/kucaj`, pojavljivanje u kući, neaktivnost 30 dana uz 50%, ikonice na mapi) i garaže (`/garaza`, 1–3 mesta); parking 40 m (10 m od tuđe kuće); `/pomoc` kao lista tema |
| 08.11.2026. | Neon u tjuningu (šest boja, $5.000, Gold VIP upola, `/v neon`); razmak za zabranu parkiranja 25 m |
| 08.11.2026. | Korak 3.7: anti-cheat za popravku vozila (vraća štetu, upozorava admine), `/cw` šapat u vozilu, `/v parkiraj` odbija mesta bliže od 8 m ulazima, šalterima, rentu, parkingu mehaničara, pijaci i auto školi |
| 08.11.2026. | `radionica` je samo `/oprema`; nova vrsta mesta `servis`; natpisi „/registruj   /servis“ svuda istim redom; promena vrste mesta sa liste |
| 07.11.2026. | Nova vrsta mesta `pregledservis` (tehnički pregled i radionica za popravku i `/servis`), a obično `pregled` je samo pregled; natpis „popravka...“ se skida pri prekidu |
| 07.11.2026. | Dopune 3.6: radionica 8 m; potvrda za `/servis`, besplatan servis vozila posla; posebni `hangar` (letelice) i `luka` (brodovi); mesto `tjuning` ispred radionice; popravka motora ispred haube; motor na ispitu pali kandidat; razmaknut lift za šlep; ispravljen dupli `%` u porukama; vraćanje boje uzima sačuvanu boju |
| 07.11.2026. | Korak 3.6: nasumično paljenje motora i pravilo za letelice i brodove; popravka po procentima ($20/% teren do 60%, $15/% radionica, $50 guma, 60% mehaničaru), mehaničar zamrznut i stoji nad motorom; servis letelica i brodova (`hangar`) i njihov pregled; `/tjuning` je sada `/tune`, samo na mestu za tehnički pregled, proba pa plaćanje, ispravljena „Prva strana“; `/servis` na natpisu radionice i u odgovoru dispečera, cena po procentu; natpisi `[ADMIN]` crni, `[MEHANICAR]` sivi, `[RENT]` beli sa cenom; kazne sa kamera za vozila poslova vozaču; `/vratirent` iz vozila; 911 i 555 uvek u imeniku |
| 06.11.2026. | Korak 3.5: stanje u procentima, kilometraža, kvar motora; osnova za poslove i mehaničar (popravka, tjuning, farbanje, poziv 555, šlep, servis); rent-a-car na mapi; natpisi na vozilima; pregled traži 900 HP; uvodni tekst posla (`/posaoinfo`) |

---

## 🇬🇧 English

**Everything** is here: what has been done since the project started, what comes next by plan, and what waits for another system. Every owner request not done right away is written here, and when done it moves to "Done" with the date. The detailed phase order is in [PLAN.md](PLAN.md).

### Next up (plan)
| Phase | What comes |
|-------|-----------|
| 4 | The owner tests businesses (4.5 and 4.5b) and places them around the city, then jobs and the trucker JOB-1/2 |
| 4 | Houses, safe, furniture, garages; businesses with stock; jobs and trucker; taxes |
| 5 | Factions (ranks, HQs, salaries); injuries and death; police, traffic police, SWAT; EMS and fire; government; news; taxi; army |
| 6 | Mask; gangs and turfs; mafias, materials and weapons; drugs; robberies, kidnapping, car theft, black market |
| 7 | Other civilian jobs, advanced anti-cheat, gates and maps, complete logs |
| 8 | Web panel (UCP), hosting |

### Waiting for another system
**Once the owner adds maps** (the owner makes them, I put them into `gamemodes/maps/`)
| Item |
|------|
| Staff base for admins and helpers (`/abaza`, `/hbaza`) with admin jail inside |
| Bases for gangs, mafias and factions |
| Decorating the spawn in front of the airport |
| VIP club (interior for Silver and Gold VIP) |
| Doctors' locker room in the hospital (the chosen interior has none): a separate room behind a door |
| Hospital doors only doctors can open (removed from the map until the hospital faction exists) |
| Driving school, mechanic, news: no map picked yet |
| Car market (step 3.2): an area with parking where the admin puts the vehicles |

**After city hall, bank and other places (Phase 2)**
| Item |
|------|
| The owner sets up in game the doors (`/napraviulaz`), counters (`/napravimesto`) and GPS locations (`/dodajgps`) for city hall, police and bank; 24/7 shops and ATMs around the city |
| Job sign-up at city hall and the "Posao" GPS category (once jobs exist, Phase 4) |
| Phone: SMS to an offline player (message inbox) |
| Tutorial after registration |

**After the vehicle system (Phase 3)**
| Item |
|------|
| ✅ Whisper in a vehicle (`/cw`, step 3.7) |
| The owner places pumps at the GTA gas stations (`/napravimesto pumpa`, where the driver stops) and GPS locations for them |
| Job and faction vehicles get fuel when they are created, otherwise their engine stops right away |
| ✅ No-parking spots (step 3.7; roads are not checked, that waits for the tow truck in phase 5) |
| ✅ Jerry can (step 3.3); driving without a license (step 3.4) |
| ✅ Anti-cheat for vehicle HP (repair hack, step 3.7). Left: entering a locked vehicle |
| ✅ VIP: one more vehicle slot (Silver+) and a half-price custom plate (Gold) already exist. Neon was done in step 3.7 as part of tuning (Gold VIP half) |
| Once police exist (Phase 5): checking registration and plates, a fine and the tow truck for an unregistered or expired vehicle |
| Once job and faction vehicles exist: `/resetvozila` and `/respawnveh` return them to their spots |
| ✅ GTA tuning shops (Transfender and others) and Pay'n'spray do not change personal vehicles: other players never see the change and the vehicle goes back to how it was (a paid Pay'n'spray repair is in step 3.5) |
| ✅ Selling a house (step 4.1) and a business (step 4.5) through `/ponudi` |
| Once police exist (Phase 5): checking and revoking licenses, a fine for driving without one |
| Driving school in El Corona: the owner places the entrance (`/napraviulaz`, then the exit inside), the counter (`/napravimesto skola`) and a GPS location |
| Once weapons are items: weapons in the trunk |
| Once job and faction vehicles exist: a trunk for them (e.g. faction gear) |
| Deleting an inactive account (6 months): free its kept plates |
| Market display vehicles can be pushed around; if it becomes a problem, put them back when they move |
| Once factions exist: cameras for their vehicles (police and EMS with sirens exempt); job vehicles were done in step 3.6 |
| Once police exist (Phase 5): unpaid fines in the MDC, police write fines by hand (`/ticket`) |

**After houses (Phase 4) and factions (Phase 5)**
| Item |
|------|
| Spawn choice on login: last position, house, faction HQ or public spawn |
| Account inactive for 6 months: delete the account and everything it owns (houses, vehicles, businesses, job); the phone number is freed earlier, with the SIM card phone |
| Radio, faction chat, megaphone |
| VIP: discount on ads (10/20/30%) |
| Safe: weapons and drugs as items (once weapons become items, INV-3, and drugs exist) use the same safe and trunk menu (`storage.inc`) |
| Breaking into a house and cracking a safe (Phase 6, crime), with the alarm |
| Business and faction storage: added as a new place in `storage.inc` (the same menu as the trunk and safe) |
| The gun shop as a business once the weapon license exists (LIC-3, police in Phase 5); the interior is picked (Ammu-Nation, int 7) (2026-11-21) |
| The owner places the trucker depot GPS location (the `kamion` point is placed) (2026-12-05) |
| The owner sets up the faction safes (`/izmenifrakciju [id]` → Sef ovde) and leaders (`/makeleader`); the lockers are set, and the LSPD and hospital vehicles are added (2026-12-07) |
| The megaphone (`/m`) comes with police vehicles (the police step) |
| The owner checks the "Krov" passage after a restart (its world is fixed to 1004) and saves the faction safe again (the old one was saved half in the floor); places the taxi locker outside at Unity (2026-12-08) |
| The owner places the safes of the news agency and Armija (the mods have none; the lockers are placed at the spots from the mods) (2026-12-09) |
| The news roof has no wall for lift doors (only the icon stays) (2026-12-09) |
| A jump from a building: the player loses HP but dies only after a teleport and walking; nothing in the code changes HP that way, waiting for exact steps (admin duty, god, how much HP) (2026-12-16) |
| The FBI as a faction (exists in the reference mods, the owner did not ask for it) (2026-12-09) |
| The police: the owner tests; LAW-7 (breathalyzer, tow), LAW-9 (shot reports), LAW-10 (helicopter rope) remain (2026-12-10) |
| Government vehicles, if the government stays (models from the reference mod, spots in the city hall parking) (2026-12-07) |
| Robbing a business (the till) once crime exists (CRIME-2, business wars) (2026-11-21) |
| Faction uniforms: never packed into a bag or put in a wardrobe (`Clothes_CanBag` only knows everyday clothes) |

**After injuries, death and police (Phase 5)**
| Item |
|------|
| Respawn at the hospital after death; admin command to revive a wounded player |
| Hunger at zero: once the hospital and wounding exist, the player can go down wounded instead of HP stopping at 20 |
| 911 calls go to police and EMS (now they go to admins) |
| Weapons are only given through `AC_GivePlayerWeapon` |
| Cell doors in the prison interior open and close (they are now fixed and closed) |
| VIP: `/vheal` must not work while wounded; `/vgoto` and `/vfix` must not work during a chase or while wanted |

**Advanced anti-cheat (Phase 7)**
| Item |
|------|
| Fake kill, connection spam and bots |
| Automatic punishment for teleport and speed once the thresholds are proven in practice |
| C-bug, drive-by, vehicle entry and state change spam, tuning outside a mechanic |

### Approved systems (owner's pick, 2026-10-28)
Map numbers (#) are from the map atlas. Every item is proposed to the owner before it is built. ✅ before an item means it is done (the date is under "Done").

**Phase 2: money, bank, payday, phone, inventory**
| Item | How it works and what it ties into | Map |
|------|------------------------------------|-----|
| Bank loan | Amount depends on level, an instalment is taken on payday; unpaid debt grows and blocks purchases, after X days property is seized | — |
| ✅ ATM and card PIN | No ATM withdrawal without the PIN; 3 wrong PINs block the card for a while | — |
| ✅ Lottery | Tickets are sold until the draw at a set time; part of the money goes to the state treasury | — |
| State treasury donations | Players pay into the state budget (ECO-3, GOV-1), with a top donors list | — |
| ✅ Begging (up to level 4) | Small money from other players, not near the spawn; daily limit per giver and a log, so money is not moved from alt accounts | — |
| ✅ Coin flip and dice bets | Both players confirm the stake, the server holds the money during the roll, the max stake is capped, everything is logged | — |
| ✅ Offer menu between players (vehicles; houses and businesses come with Phase 4) | One command to sell a vehicle, house or business: both players nearby, dialog confirmation, a log against scams | — |
| ✅ Body accessories (glasses, hats, bags) | Shop items in the inventory, worn on the body, the player adjusts the position | — |
| Music: car radio, boombox, music from a link | Radio stations in vehicles, a boombox item that plays to people around it | — |

**Phases 3 and 4: vehicles, property, businesses, jobs**
| Item | How it works and what it ties into | Map |
|------|------------------------------------|-----|
| Speed limiter (`/limit`) | The driver sets a top speed | — |
| ✅ Vehicle inspection | Registration is valid for X days and renewed at the inspection; police check it | — |
| Car wash | Paid vehicle wash | No map; Pay'n'spray is closed (owner's decision 2026-11-02), repair and paint only at the mechanic |
| ❌ Drive-thru (owner 2026-12-05: not needed) | Ordering food from a vehicle at a fast food drive-thru | Drive-thru lanes exist in GTA |
| Bike and scooter rental | A rental point with vehicles, paid per hour, the vehicle disappears when time runs out | Map with 7 small points (LS: Unity Station, city hall, hospital, Downtown, Conference Center; Dillimore) |
| Apartments and cottages | New property types next to houses (PROP-1) | Apartments #1161; weekend settlement #0318–#0328 |
| Farm land | Buy a plot, plant fruit and trees, harvest and sell to businesses (PROP-8) | Farms #1248–#1257, #1451–#1456, #0897–#0899 |
| House upgrades: alarm | The alarm alerts the owner and police on a break-in (the safe and wardrobe were done on 2026-11-18) | — |
| Garages with interiors and upgrades | Garages in several places, upgradable number of slots (PROP-5) | #1118–#1125, #1580, #1876, #0841 |
| Furniture store with preview | The camera shows an object before buying (PROP-4) | No dedicated map |
| Camper trailer | The trailer is towed by a car; when parked it has an interior to enter | Interiors #1367–#1369, trailer dealer #1370 |
| Hotel | A room per day for players without a house; can be a spawn point | #1218–#1225, #1526 |
| Crypto farm | Video cards in a house or basement mine a currency exchanged for money; card count is capped, the rate drops as farms grow | #1348, #2106, #1835, #1650 |
| Jewellery store | Buying and selling gold at a changing price; gold comes from divers and miners | Interior #0407 |
| Casino and betting shop as businesses | Games: blackjack, poker, roulette, dice; bets on events. A croupier job only if it turns out to be needed, the games work without one | Casino #0790, #1828–#1829, #1878; betting #1234–#1235 |
| Club DJ | A club feature, not a separate job: the owner or DJ plays music from a link to everyone in the club | — |
| Mine | Miner job for every player; if the mine is a business, the owner gets a share of each run | #1287–#1288 |
| Jobs: diver, lawn mowing, hunter, mail carrier, port loader, bus driver on lines | The diver finds gold for the jewellery store; the hunter sells meat to restaurants; the mail carrier delivers to houses | Port #0678–#0679 |
| Jobs: construction worker, train driver, scrap metal hauler | Construction carries material on a site; the train driver runs between stations; scrap goes to the junkyard | Construction site #2128–#2130 |
| A job requires a license | Done for the mechanic (car license); applies to every new job: a job that involves driving can be taken only with the license for that vehicle (trucker: truck, fisherman: boat and fishing, delivery: car or motorbike, pilot: flying); without it the job refuses; if the police take the license away, the player keeps the job but cannot do runs until they pass it again (JOB-1, LIC-1) | — |
| Boathouse | Property on the water, a garage for a personal boat: the boat is stored and spawns there; requires a boat license (LIC-2) | Pier #2107–#2112, interior #1805 |

**Phase 5: factions, state, police, EMS**
| Item | How it works and what it ties into | Map |
|------|------------------------------------|-----|
| Medical card | Issued by a hospital doctor (a rank the leader allows) after an RP exam; statuses Healthy, Limited, Unfit; valid for 3 months; required for the weapon license (LIC-3), state factions and some jobs; a drug addict gets "Unfit" until treated. On expiry nothing is taken away: the card is only checked for a new license, faction or job. While the hospital has no players, an admin gives themselves the medic role | — |
| Marriage | `/propose`, a wedding with a witness, `/divorce`; spouses share house keys; the surname does not change, `/stats` shows "married to X" | — |
| Mayor elections | Voting at city hall, from level 3 up | City hall interior (already added) |
| Political parties | Parties field candidates in elections | — |
| Alliances between organisations | Two organisations become allies (shared chat, no attacks on each other's turf) | — |
| Prison service | Guards, opening and closing cells (tied to the Phase 5 cell doors) | Prison (already added) |
| Faction blacklist | Whoever leaves or is kicked from a state faction cannot join state factions for X days (e.g. 30) | — |
| Scheduled faction interviews | Leaders post when and where the faction recruits; players see the list | — |
| Drug test | Police test a player; positive after recent drug use (CRIME-3) | — |
| Seatbelt and helmet: police | Police check the seatbelt and helmet and write a ticket (LAW-5); the seatbelt and helmet themselves are done (VEH-13) | — |
| Police: license penalty points, wheel clamp, door breaching, shield, `/backup` with a marker, tracing the last call | Extends LAW-2 to LAW-8 | — |
| EMS: stretcher, addiction treatment, hospital beds | Extends EMS-1; addiction treatment ties into drugs (CRIME-3) | — |
| Weapon chain through the state warehouse | The army hauls material to police and gang warehouses (ARMY-1, CRIME-4) | Army bases #0995–#0997, #1661–#1663 |
| Hitman agency | Contracts come in by phone; a kill is not a CK without admin approval | — |

**Phase 6: crime**
| Item | How it works and what it ties into | Map |
|------|------------------------------------|-----|
| Team bank robbery | Planning, calling the crew, C4, loading the money; minimum police on duty (CRIME-5) | Bank (added) |
| Store robbery with intimidation | The amount grows while the player keeps the clerk at gunpoint | — |
| Robbing the jewellery store, betting shop and city hall | Same system as the store robbery, bigger loot | Jewellery #0407, betting #1234 |
| Business war | Mafias fight over "protection" of businesses and get a share of income (CRIME-2) | — |
| Gang graffiti on turfs | A gang sprays graffiti on its turf (CRIME-1) | — |
| Scheduled gang fight | A turf attack is announced and the fight starts at a set time | — |
| Selling a turf to another gang | A leader sells a turf to another gang, confirmed by both sides | — |
| Drug lab | Making drugs in a lab (CRIME-3) | #0117–#0118, #0854 |
| Hidden drug shipment | The buyer gets the location where the drugs are hidden | — |
| Car theft on order | "Bring a car of model X", with a marker on the radar (CRIME-8) | — |

**Phase 7: events and the rest**
| Item | How it works and what it ties into | Map |
|------|------------------------------------|-----|
| Event system | An admin starts an event, players sign up with `/join` and get rewards: checkpoint races, drift, derby, 1v1 duels with stats, DM arena, boxing match | Races #0459, #0490; arenas #0846, #0903, #0904, #0914, #0934, #0946, #0953 |
| Gym | Learning fighting styles for money | #0427, #0145, #0011, interior #0973 |
| Shooting range and weapon skills | Each weapon skill grows by practice at the range | #0130, #0805 |
| Safe zones | No damage and no drawing weapons around the spawn, hospital and city hall; police on duty are exempt | — |
| Billboards | A player pays to show text on a billboard for a while | Map with 7 blank screens (LS: Pershing Square and Market) |
| Food stands and drink machines | Buying food and drinks on the street (HEALTH-5) | GTA objects placed around the city |
| House details | Knocking (`/knock`), intercom, elevators in buildings | — |
| Border crossing between cities | A checkpoint at the city exit, can be manned by police or army | #0402, #0641, #1082–#1083, #1884–#1885 |

### Potential (maybe, maybe not)
| Item |
|------|
| Achievements with rewards (e.g. 100 hours played, 50 taxi rides) |
| Weekly activity reward |
| Weapons visible on the back when not in hand (many servers use it) |
| Paid skydiving attraction |
| Airline between cities: a pilot flies, passengers buy tickets |
| House auction: a house seized for unpaid tax or loan goes to auction |
| Market stalls: a player rents a stall and sells their items (central market map #1868–#1871) |
| Basement as a house upgrade (maps #1348, #2106) |
| Cash-in-transit: an armoured vehicle carries money to banks and ATMs and can be robbed |
| Prison work shortens the sentence |
| Football (map #1397–#1398), polls (`/poll`), NPC companion, hidden admins, VIP cosmetics |
| Residence registration as a requirement for some jobs or a loan |
| "Best workers" (rarely used) and debts between players (rarely a system, usually RP) |
| Holiday events (New Year maps and tasks) |
| Doctor's prescription for medicine (needs a doctor always on duty; only makes sense once drugs and EMS exist) |

### Waiting for the owner's decision
| Item |
|------|
| Whether the owner automatically gets VIP perks (now they don't; `/vc` works for moderation) |
| The Infernus trunk does not open visually (the bonnet does, `/gepek` works): most likely the game's Infernus has no moving boot; the owner tries `/v gepek` on another vehicle (Sultan, Premier) (2026-11-19) |
| Vehicles change colour on their own: the owner saw it on personal vehicles before the last changes and will report if it happens again (which vehicle, when, from which colour to which); admin `/veh` now picks the colour once at creation (2026-11-19) |
| Changing clothes from `/inv` also works by the "odeca" point, which is placed outside (1521, -1710): keep it, move the point inside, or wear a bag only at home (2026-11-18) |
| Is the "kiosk" our 24/7 shop or a separate place (dice and coin are now at the 24/7) |
| Should VIP get more furniture per house (now only admin `/setmesta namestaj`) (2026-11-19) |
| A hole where the old boutique by the car market stood (1686, -1186): the code removes nothing there; waiting for the owner's check after fully closing the game (2026-11-24) |

### Any time
| Item |
|------|
| After `/unjail` or when the sentence ends, return the player to where they were before jail (now the airport) |
| The wardrobe as a piece of furniture placed with the mouse (now it works anywhere in the home) |
| Painting furniture with in-game textures |
| When a piece is moved or sold, drop the pieces that stood on it (a TV on a table) |
| Character appearance description (`/examine`), accents (`/accent`) |
| `/try` (randomly "succeeded" or "failed") and `/todo` (action and speech in one message) |
| Picking a skin at registration from a set list per gender instead of a random one |
| `/aka`: every account from the same IP address or serial, with name change history |
| Staff activity: answered reports, punishments and duty hours per admin, with an overview for the owner |
| Selfie camera |
| Report without a player, e.g. `/report I'm stuck` (waiting for the owner's answer) |
| VIP: `/setvip` for an offline player; upgrading without losing remaining days |
| VIP: free name change once a month (Gold) |
| Email and password recovery (with the web panel) |
| Happy hour kept across a server restart (now it is lost); it can use the `server_vars` table like the lottery fund |
| Clothing shop with item pictures (now a list of names) and more accessory models |
| If an accessory sits badly on some skin: a per-skin place fix (fixed, not moved by the player) |
| Thirst next to hunger: a second round badge (blue) beside hunger, once thirst exists |

### Done
| Date | Item |
|------|------|
| 2026-10-21 | open.mp package cleanup, project plan, feature catalog, decisions, economy |
| 2026-10-21 | Git and GitHub repo (sole author skollnik) |
| 2026-10-21 | MySQL (XAMPP) and its guide, plugins (mysql, sscanf, Pawn.CMD, streamer, bcrypt, crashdetect) |
| 2026-10-21 | VS Code: compiling (Ctrl+Shift+B) and starting the server |
| 2026-10-21 | Gamemode skeleton with a database connection; server name in one place in the code |
| 2026-10-21 | Account: register and login (bcrypt), Firstname_Lastname format, name exemptions (`/dozvoliime`, `/zabraniime`), gender, age, random skin, airport spawn, data saving |
| 2026-10-21 | Login additions: last login, lockout after wrong passwords, `/promenilozinku`, camera |
| 2026-10-21 | RP chat (`/s`, `/l`, `/w`, `/me`, `/do`, `/ame`, `/b`, `/o`, `/pm`) and `/pomoc` |
| 2026-10-23 | Unified system message style; protection against `%` in player text |
| 2026-10-23 | Admin and helper system, part 1 (ranks, duty, reports, ask, newbie chat, tools, logs) |
| 2026-10-23 | `/ooc`, `/ado`; players toggle chats themselves |
| 2026-10-23 | Tag above the name for staff on duty, admin duty skin |
| 2026-10-23 | Extra admin commands: `/cc`, `/ao`, `/fixveh`, `/flip`, `/disarm`, `/ann`, `/settime`, `/setweather`, `/gotopos`, `/mypos` |
| 2026-10-23 | Map system (`gamemodes/maps/`); first airport decoration deleted at the owner's request |
| 2026-10-23 | Admin system part 2: kick, ban (temporary, permanent, offline, IP), warn, mute, newbie mute, admin jail, PM spy, ban check, shared-IP alert |
| 2026-10-23 | Mapping guide (deleted 2026-10-27 at the owner's request) |
| 2026-10-24 | Basic anti-cheat: weapons, jetpack, HP, armour, money, teleport, speed, flood, chat colours, `/aclog` |
| 2026-10-24 | HP, armour, weapon, speed and ping shown while an admin spectates |
| 2026-10-24 | Message tag follows who acted ([ADMIN] or [HELPER]) |
| 2026-10-27 | Fixes: flood protection, per-IP lockout, safe delayed kick, limited commands in jail, weapons cleared on death |
| 2026-10-27 | Code refactor (`Account_Name`, `Staff_ParseTarget`, `Staff_CooldownLeft`), comment cleanup |
| 2026-10-27 | Risk review and change checklist (`docs/RISKS.md`) |
| 2026-10-27 | VIP system: Bronze, Silver, Gold, `/vip`, `/vc`, `/vips`, `/setvip`, shorter cooldowns, grant history; prices €3/5/10 approved |
| 2026-10-27 | Anti-cheat fixes: false teleport and armour alerts, wrong weapon kick; `/specoff` message |
| 2026-10-27 | Channels (`/kanali`): toggling every chat and notification, locked while on duty |
| 2026-10-27 | VIP: [VIP] tag above the head, coloured name in OOC chats, `/vtag`, `/vskin`, `/vtime`, `/vweather`, `/vcolor`, `/vfix`, `/vgoto`, `/vheal`, reserved slots |
| 2026-10-28 | First maps: city hall exterior and the parking in front of it, fenced car market, interiors of the city hall, police and prison |
| 2026-10-28 | Pick from the 1–118 list: approved items written under "Approved systems", "maybe" items under "Potential" |
| 2026-10-29 | Bank exterior and interior, BANKA on the theatre next to the bank, maps visible from a distance |
| 2026-10-29 | `/vskin` with skin pictures (shared picture menu for models) |
| 2026-10-29 | Doors (F, `/udji`, `/izadji`) with admin tools; points for counters, ATMs and shops |
| 2026-10-29 | Money with logs, bank, ATM, transfers, `/daj`; every price in `core/economy.inc` |
| 2026-10-29 | Full-hour payday with an AFK check, levels, happy hour, `/stats`; VIP payday bonus and +1 respect for Gold |
| 2026-10-29 | Real time, HUD (clock, date, district), GPS with a checkpoint manager, `/tp` through GPS locations |
| 2026-10-29 | City hall (ID card), `/licna` |
| 2026-10-29 | Inventory (10 slots + VIP), items, dropping and picking up, 24/7 shops |
| 2026-10-29 | Phone: number, calls, SMS, contacts, 911, number choice for Silver and Gold VIP |
| 2026-10-29 | Fixes after the Phase 2 test: HUD date above the clock (it covered the armour bar), ID card in a dialog, door, point and GPS IDs are reused, deleting a door clears its interior, ATM faces the player, F throws away a cigarette or bottle, a repeated message is spam only within 10 s, `/pozovi` no longer mutes, a contact shows as "Name (number)", spectating follows interior and world, loads objects and re-attaches the camera after the player teleports, teleporting while spectating ends it, a clearer message for VIP commands |
| 2026-10-29 | Hunger (HEALTH-5): a bar under the money, food and drinks fill it, at zero HP drops to 20, `/setglad` |
| 2026-10-29 | SIM card phone: phone and SIM bought separately, picking a number, credit and top-up (24/7 and from the bank), a `/telefon` menu, public directory, 30 contacts, SMS from contacts, number freed after 6 months; `/promenibroj` removed |
| 2026-10-29 | Door arrows (picture menu), levels by formula (next level × 4), happy hour counted in paydays; an opened drink does not go back to the inventory |
| 2026-10-29 | Settings (ACC-9): `/podesavanja` with HUD parts and channels (the hunger bar is always shown); the phone ringtone in the `/telefon` menu (5 ringtones, heard nearby too); `/hud` is remembered. Decision: a vehicle is sold only to another player |
| 2026-10-30 | HUD from in-game textures: date on a plate, hunger bar with a burger icon that blinks when the player is hungry, district on a plate with an icon, server logo with ID and player count (can be hidden in `/podesavanja`) |
| 2026-10-30 | Card PIN: set at the bank, asked by ATMs, 3 wrong = blocked for 30 min (the counter unblocks at once) |
| 2026-10-30 | Bets `/kockice` and `/novcic`, begging `/prosim` and `/udeli`, lottery `/loto` (every hour at :30, one ticket per player) |
| 2026-10-30 | Body accessories: clothing shop (`/napravimesto odeca`, `/kupi`), 3 glasses, a bowler, a panama hat, a knit hat, a cap, a backpack and a bag; `/dodaci` (wear/take off, mouse positioning, reset). Dice and coin are bought at a 24/7 and needed for a bet. Begging ends when the player stands up or enters a vehicle. The lottery says "every hour" |
| 2026-10-30 | Bank account: opened at the counter ($100, ID card) with a card and a random PIN, a new PIN $50; without an account, pay, prizes and the starting $3,000 wait at the counter. Body accessories have fixed places (no mouse positioning) |
| 2026-10-30 | New HUD (a logo built from shapes top right, a round hunger badge with a percentage); clock, date, ID and player count bottom right. Opening an account is free. Fixed glasses (they sat inside the head) and the knit hat (it was turned) |
| 2026-10-30 | Backpack moved back and widened; logo without the mark (server name only); `/setrespect` and `/setlevel` no longer cause a multi-level jump |
| 2026-10-30 | Phase 3, step 3.1: personal vehicles (`/v`, parking, leaving 5 min after logout), plates, a key and one copy, engine N, lock Y, lights, bonnet, boot, fuel and gas stations (`/gorivo`), speedometer, `/dajvozilo`, `/obrisivozilo`, `/resetvozila`; VIP `/vcolor` and `/vfix` only on own vehicles; backpack tuned again; accessories no longer stay visible after a server restart |
| 2026-10-30 | Fixes after the 3.1 test: the account is saved to the database again (position, level, bank account, accessories after logout), the HUD no longer doubles after death, the tank fills to the brim, deleted GPS, door and point IDs are given out again (vehicles too), the burger badge moved right, a bigger logo font, done items in "Approved systems" marked with ✅ |
| 2026-10-30 | Vehicle additions: vehicles always in the world (inactive for 14 days are not spawned), the key copy works while the owner is away, the engine starts in 1.5 s, a running vehicle can be driven without a key, registration and technical inspection (`/registruj`, 60 days, a map in Willowfield, `/napravimesto pregled`), admin `/atune`, `/resetvozila [seconds]` with a countdown, `/vinfo`, `/gotoveh`, `/getveh`, `/respawnveh`, `/setgorivo`, `/napravimesto` with a list, every command in `/pomoc` and `/ahelp` |
| 2026-10-31 | Plates at the police station (`/tablice`: first $300, new random $1,500, custom $60,000, Gold VIP half price), mounting next to the vehicle (`/v tablice`), admin `/resettablice`; the inspection now only registers; 42 cameras around Los Santos with their own limits (`/napravikameru`, `/obrisikameru`, `/kamere`), fines to the vehicle owner (`/kazne`, paid at the city hall or police, they block registration) |
| 2026-10-31 | Step 3.2: car market (`/pijaca`, `/kupivozilo`; cash or account, half a tank), vehicle sales and trades (`/ponudi`, 5% tax, at least $1,000), kept plates on a sale, VIP vehicle slot; admin menus (`/aigrac`, `/izmenivozilo`, `/izmeniulaz [id]`, `/izmenimesto`, `/izmenigps`, `/izmenikameru`, `/dodajgps`, `/setvip`), new admin commands (`/proveriinv`, `/dajpredmet`, `/uzmipredmet`, `/kazne [player]`, `/ponistikazne`, `/setlicna`, `/odblokirajpin`, `/givebank`); the vehicle menu in `/v`; camera label 40 m; every command checked in the help |
| 2026-10-31 | Hospital exterior with the park in front of it and the hospital interior |
| 2026-11-02 | 3.2 additions: `/atune` in GTA's menu on the left with the camera on the vehicle, admin custom plates (`/resettablice [id] [plate]`, `/izmenivozilo` menu), free and VIP slots shown in `/v`, GTA shops and Pay'n'spray do not change personal vehicles (the colour no longer changes when plates are mounted) |
| 2026-11-02 | GTA shops (Transfender, Loco Low Co, Wheel Arch Angels) and every Pay'n'spray are closed: vehicles bounce off the door; admins give extra vehicle slots (`/setmesta [player] [0-5]`, also in `/aigrac`); `/atune` offers "Prva strana" on the last page |
| 2026-11-02 | Step 3.3: trunk as inventory (`/gepek`, admin `/proverigepek` and "Isprazni gepek" in `/izmenivozilo`), a 10 l jerry can (filled on foot with `/gorivo`); GTA shops and Pay'n'spray closed with a gate instead of a zone |
| 2026-11-03 | The jerry can keeps its litres (the rest stays, topped up at the pump), any key stops pouring without throwing the player out of a vehicle, a locked vehicle does not open its bonnet or trunk |
| 2026-11-03 | A jerry can is filled with the litres typed (part-full first); step 3.4: driving school (`/skola`, theory and drive, 6 licenses), the polygon by the airport, `/dozvole`, `/pokazidozvole`, a warning for driving without a license, admin `/setdozvola` and `/rutaskole`; glovebox dropped (rarely used) |
| 2026-11-04 | Driving school in El Corona: new materials on the GTA building ("AUTO SKOLA" sign, no mural or tags), a sign above the entrance, fence, raised barrier, lamps, cones, a STOP sign, bench and plants; the San Fierro map and the airport polygon removed; test routes start in the El Corona lot |
| 2026-11-04 | Fence, barrier and lamps around the school lot removed at the owner's request |
| 2026-11-04 | The "AUTO SKOLA" pole sign moved to the pavement closer to the road, a bigger sign above the entrance, cones and the STOP sign removed |
| 2026-11-04 | The driving school back to the common-practice look (blue band and the "AUTO SKOLA" sign above the entrance), the pole sign removed |
| 2026-11-04 | An "Auto skola" label on the test vehicle |
| 2026-11-04 | Test: the player is put in the vehicle only once it has loaded (boat, helicopter and the other vehicles) |
| 2026-11-04 | A longer boat route; the helicopter on open tarmac, no longer hitting the bridge |
| 2026-11-04 | The camera shows the fine's reason again (the message was too long) |
| 2026-11-06 | The plant pot removed from the school lot; only the thin pole's invisible collision stays (part of the GTA building) |
| 2026-11-06 | Seatbelt and helmet (`/pojas`, `/kaciga`): crashes, the windscreen ejection, cameras, the test, the helmet in the clothing shop |
| 2026-11-06 | The helmet goes on while riding; the "AUTO SKOLA" pole sign at the corner of the lot is back |
| 2026-11-19 | 4.4 fixes: a declined trial colour or paintjob at a mechanic is always put back; `/resetvozila` also returns rentals and job vehicles; `/vinfo` and `/kinfo` in a dialog like `/check`; clothes can be put on during admin duty; the safe moves from a menu (25 cm, 15°, always on the floor); furniture and the safe may not stand on the exit; the state also buys back the safe (50%) |
| 2026-11-20 | Business maps: 6 mapped interiors (two 24/7s, a supermarket, a gas station shop, a diner, a gun shop) and the business interior list with the `/enterijerifirmi` preview |
| 2026-11-20 | The owner tested 4.3b and 4.4 (houses, the safe, furniture with collision): everything works |
| 2026-11-21 | Business interiors picked: 24/7, guns, Cluckin' Bell, Ten Green Bottles, Pig Pen, Binco from the game and the mapped Chinese restaurant; the other candidates and 6 maps deleted; no gas station interior |
| 2026-11-21 | The Chinese restaurant dropped; the restaurant is Cluckin' Bell |
| 2026-11-21 | Step 4.5, businesses: 24/7, restaurant, bar, club, clothes, gas station; `/kupifirmu`, `/firma` (till, prices, stock, name, entry fee, closing, sale), `/kupi` in a business, tax per payday, inactivity, `/ponudi`, admin commands |
| 2026-11-23 | An admin's jetpack no longer reports running speed; the restaurant entry is at the door; 11 exterior maps for businesses (a boutique, a cafe, the Idlewood gas station, five markets, three pizzerias) |
| 2026-11-23 | Maps after the review: original signs, a TEMPO board, GTA objects removed (the pizzeria no longer flickers), the Eko gas station; stock per item (up to 100), a bar entry fee, `/setmesta firme` and the business list in `/firma` |
| 2026-11-23 | Tax: taken once the debt passes 1%; the entry fee for the club only; the boutique, market, two pizzerias and the first gas station are back with the GTA objects removed; Tempo, Billa, Konzum and Eko dropped |
| 2026-11-23 | The market, both pizzerias and the first gas station dropped (the floor flickers because of the map itself); the new gas station is the OMV in Temple |
| 2026-11-23 | Gas stations as in the game; the boutique replaced with the SECONDHAND shop and its interior; picking an interior per business (`/izmenifirmu`) |
| 2026-12-05 | Accessories, SEVEN 24 and Balkan Caffe dropped; SECONDHAND became NOVA MODA; McDonald's and pizzeria interiors as in the reference mod, two interiors for the cafe |
| 2026-12-05 | Business interior list cleaned: only 24/7, Well Stacked Pizza, Jay's Diner, Pig Pen and Nova Moda remain; every business on its type's interior |
| 2026-12-05 | McDonald's deleted (the Burger Shot as in the game); three candidates for the cafe's exterior |
| 2026-12-05 | The cafe is the terrace by the city hall; Cafe Central and the other candidates deleted |
| 2026-12-05 | A business with no interior (buying on the spot, within 15 m) and moving a business's exit in `/izmenifirmu` |
| 2026-12-05 | `/kupi` out of range says everywhere it works (business, 24/7, clothes, furniture) instead of only the 24/7 |
| 2026-12-05 | `/setname` changes the owner name on houses and businesses too; house tax every payday (ECO-3); ADM-5 done |
| 2026-12-05 | Trucker (JOB-2): a depot with the map, semis and trailers as in the reference mod, 6 tours, skill 1–5, admin commands `/ture`, `/napravituru`, `/izmenituru`, `/setskill`; stock delivery to businesses dropped (the owner's decision) |
| 2026-12-05 | A shared job skill (`/setskill` with a job pick); the semi and trailer go back to the depot when a tour fails; the eighth semi; the kick with a ban message in the city hall (network limits); the English signs in the city hall deleted; `/tp` by categories |
| 2026-12-05 | Step 5.1, factions: 6 ranks, the leader and admins manage members, duty and uniforms at the locker, `/f` `/r` `/d`, faction vehicles, pay by rank with duty, a budget; LSPD, Bolnica Los Santos and Vlada created |
| 2026-12-06 | A faction vehicle no longer asks for a key (any member starts it) and is driven off duty too; the name in the faction colour on duty (in the TAB list too); uniforms fixed by the faction type, the leader only renames ranks |
| 2026-12-07 | Rank names fixed by the faction type (the leader does not change them); the hospital is "Hitna pomoc"; the faction safe (`/fsef`, placed by an admin, anyone leaves money, the leader takes it); 13 LSPD and 4 ambulance vehicles from the reference mod; the LSPD garage gate and barrier (horn or `/kapija`); `/izmenivozilo` works for faction vehicles too (parking, colour, deletion) |
| 2026-12-08 | `/obrisivozilo` deletes a faction vehicle too; vehicle labels no longer show through the ground; the faction safe is an object as in houses (an admin places and moves it, `/fsef` or F); the police drop the turnstile leaves in the station (F or `/kapija`); the fence around the LSPD yard as in the reference mod |
| 2026-12-08 | The taxi faction (TAXI-1): 7 vehicles at Unity Station, `/fare`, payment on getting in, the 444 call and `/prihvatitaksi`; the faction safe moves with the mouse arrows and rests on the floor by itself; the LSPD roof door from the reference mod; the government stays |
| 2026-12-08 | The government (GOV-1): the city budget, salaries from it, `/porez`, `/budzet`, `/gov`; cameras fine faction vehicles (not for speed with the siren); the taxi is "Taxi" with duty and a uniform; a door exit in another door's interior shares its world; the safe no longer sinks into the floor |
| 2026-12-09 | F at a faction vehicle with someone at the wheel no longer pulls the driver out (a passenger ended a taxi driver's shift that way) |
| 2026-12-09 | The taxi meter every 15 s ($1–50) shown on screen; gang and mafia vehicles without a full tank on respawn; the SAJ (a new type), Novinarska agencija and Armija factions with bases, maps (the SAJ interior, the army base) and vehicles from the reference mods; the "SAJ" door |
| 2026-12-09 | The taxi meter above the speedometer; the safe removed from the SAJ interior map; the SAJ (2) and news (2) gates and the door in the SAJ headquarters; the lifts of the SAJ (garage, roof, headquarters), the news agency (roof) and the army (helicopter deck); the helipad map on the news roof; the army interior (506 objects); the "Novinarska agencija" and "Armija" doors; the garage signs at the army base without broken letters |
| 2026-12-09 | The lift menu from the top down (roof, garage, headquarters); the army passage is called "Stepenice"; the Armija entrance lowered to the floor (in the mod it hangs 5 m in the air); the news and Armija lockers at the spots from the mods; a command menu without `%s` no longer writes a warning to the log (`/dodajgps`) |
| 2026-12-09 | Closed lift doors (18756/18757, as in the reference mod's lift) at the SAJ stops and at the news agency, turned to the nearest wall; the news lift and entrance moved from the open parking deck to the building's wall |
| 2026-12-09 | SAJ lift: roof, headquarters, garage; the lift doors at the news entrance removed; the Armija entrance in front of the warehouse door at the base (2790.5, -2400.1) |
| 2026-12-09 | The news lift with three stops (roof, agency, parking), the parking and agency open to everyone; door 9 removed; HEALTH-1 – 4 closed as in most mods (hospital, 50 HP, no fee) |
| 2026-12-10 | The police (LAW-1 – LAW-6, LAW-8) with command names as in the reference mods: equipment, tazer, cuffs, dragging, putting into a vehicle, wanted, arrests with prison cells and bail, tickets, frisking and taking, the megaphone, the MDC, backup, barriers and spikes; other mods' names removed from the docs and comments |
| 2026-12-10 | A hospital bed after death with a $100 bill; wanted decay; cuffs lock the player in a vehicle, `/drag` takes them out; ticket lapse; the prison countdown on screen; `/pdoprema` on the locker; the agency lift moved to the owner's spot |
| 2026-12-16 | The hospital bed always works (the animation after the spawn, the CRACK library loaded); `/pdoprema` for the army; the SAJ entrance and exit face away from the door |
| 2026-12-16 | The tazer as a silenced pistol; arrests only at the police; arrival turns for the SAJ lift, the station entries and the news lift |
| 2026-11-20 | The safe like an ATM (in front of the owner, facing them, on the floor, `/kuca` → Sef → "Pomeri"), a new model; ColAndreas: furniture cannot go through walls or float, standing pieces drop onto the floor or a table; disk cleanup |
| 2026-11-19 | Steps 4.3b and 4.4: admin `/kinfo` (`/hinfo`); `/setmesta [player] [vozila|kuce|namestaj] [number]` and the slot list in `/kuca`; a wardrobe per house and resident, the stash ("Stare stvari" in `/ormar`) for things from a lost home; the safe as an object placed with the mouse; furniture (the `namestaj` shop, `/namestaj`, 10 categories by picture, sold for 50%, limit 30/50/80) |
| 2026-11-19 | Dropping a little while an interior loads (joining inside a house) no longer locks the doors as if in a fight; falls and drowning do not count as fight damage |
| 2026-11-19 | Jetpack: taken off with the animation cleared (the game then accepts a new one); if a jetpack does not arrive (while falling) the admin is told so instead of "you got it"; taking it off with F ends the power, so the one left on the ground cannot be picked up again. The house limit message no longer offers VIP holders the VIP slot they already have |
| 2026-11-18 | 4.3 fixes: level 5+ admins are no longer kicked for a jetpack (in the air the server only takes it if the power is off, `/jetpack` gives it again when the admin has none); a house sale says exactly what is wrong (safe, garage, parking, seller not at the house); `/izmenikucu` shows the owner in its title; an owner who evicts a tenant gives back the last rent paid; the word "skin" is gone (the item is "Garderoba", the wardrobe picks outfits by picture) |
| 2026-11-18 | Step 4.3: a house safe ($5,000, money and 10/20/30 items, `/sef` or F, logged; sale only when empty), renting rooms (`/iznajmisobu`, `/napustisobu`, rent $0–300 per payday, tenants in `/kuca`), viewing a house for sale for 5 min, clothes in the shop ($500, bag) and a wardrobe (`/ormar`, 3/5/8); vehicles of an inactive owner (30 days) are deleted with 50% of the price paid; admin `/jetpack` (`/rocketman`) and `/god` for level 5+ on duty; trunk and safe share one menu |
| 2026-11-18 | The own-house icon always shows (made on the first spawn); `/respawnveh` and the other admin commands find a vehicle put back into a garage after its destruction; renting rooms is dropped |
| 2026-11-18 | Anti-cheat no longer flags a repair after a mechanic (checks only health and tyres, accepts a late client confirmation) |
| 2026-11-16 | The map shows only houses for sale and your own house; `/gotoveh` for a garage vehicle says where it is and `/getveh` takes it out; an inactive house keeps the 50% (owner's decision) |
| 2026-11-16 | Fixed the full-garage message (`/garaza` and `/v parkiraj`): it now shows taken/total |
| 2026-11-16 | 4.1/4.2 additions: interiors by a reference gamemode's rating (27, existing houses migrated), a movable exit, `/gotokuca`, shorter `/izmenikucu` and `/napravikucu` messages; after death the hospital with 50 HP and no door lock; the house on login (10 min away) and after jail; `Utils_FreeDbId` for every module; garage parking; the garage set from a vehicle; `/getveh` makes no parking; the neon shows right away in tuning; the parking message shows the right distance |
| 2026-11-16 | Steps 4.1 and 4.2: houses (created in game, 18 in-game interiors, buying, the `/kuca` menu, selling to the state for 70% and to a player through `/ponudi`, `/kucaj`, spawning at home, 30-day inactivity with 50% back, map icons) and garages (`/garaza`, 1–3 places); parking 40 m (10 m from someone else's house); `/pomoc` as a list of topics |
| 2026-11-08 | Neon in tuning (six colours, $5,000, Gold VIP half, `/v neon`); the no-parking distance is 25 m |
| 2026-11-08 | Step 3.7: anti-cheat for vehicle repairs (undoes the damage fix, alerts admins), the `/cw` whisper in a vehicle, `/v parkiraj` refuses spots within 8 m of entrances, counters, rentals, the mechanics' parking, the market and the driving school |
| 2026-11-08 | `radionica` is only `/oprema`; a new point type `servis`; labels read "/registruj   /servis" in the same order everywhere; a point's type is changed from a list |
| 2026-11-07 | A new point type `pregledservis` (inspection plus a workshop for repairs and `/servis`), while a plain `pregled` is the inspection alone; the "popravka..." text is removed on a break-off |
| 2026-11-07 | 3.6 additions: an 8 m workshop; a confirmation for `/servis`, a free service for job vehicles; separate `hangar` (aircraft) and `luka` (boats); the `tjuning` spot in front of the workshop; engine repairs at the bonnet; the candidate starts the engine on the test; the lift widened for the tow truck; the doubled `%` in messages fixed; undoing a colour uses the saved colour |
| 2026-11-07 | Step 3.6: a random engine start and the rule for aircraft and boats; repairs by percent ($20/% field up to 60%, $15/% workshop, $50 a tyre, 60% to the mechanic), the mechanic frozen and standing over the engine; the aircraft and boat service (`hangar`) and their inspection; `/tjuning` is now `/tune`, only on the inspection spot, try then pay, the "first page" button fixed; `/servis` on the workshop label and in the dispatcher's reply, priced per percent; labels `[ADMIN]` black, `[MEHANICAR]` grey, `[RENT]` white with the price; camera fines for job vehicles go to the driver; `/vratirent` from the vehicle; 911 and 555 always in the contacts |
| 2026-11-06 | Step 3.5: condition in percent, mileage, engine failure; the job framework and the mechanic (repairs, tuning, paint, the 555 call, towing, the service); rent-a-car on the map; vehicle labels; the inspection needs 900 HP; the job intro text (`/posaoinfo`) |
