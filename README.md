# Group 16 Project

## Kuvaus
Tämä sovelluksen teko aloitettiin 4 hengen ryhmässä osana OAMK:n tieto- ja viestintätekniikan insinööritutkintoa. Projektin edetessä yksi ryhmäläisistämme jäi pois ja rakensimme sovelluksen loppuun 3 hengen ryhmänä.
Sovelluksella on tarkoitus simuloida ATM-yksikön toimintaa ilman kortin lukijaa.

## Ominaisuudet
Projekti koostuu kolmesta osasta tietokannnasta (MySQL), Backend API (Node.js,Docker,Express.js), Frontend (C++&Qt)

### Tietokanta
Sovellus käyttää relaatiotietokantaa, joka koostuu neljästä pääkokonaisuudesta:
Asiakashallinta: Henkilötietojen tallennus.
Tilihallinta: Saldojen seuranta ja tilityypit.
Kortit ja tunnistautuminen: Korttien linkitys tileihin ja suojatut PIN-koodit.
Tapahtumaloki: Täydellinen audit-logi kaikista tehdyistä transaktioista.

![Mediasisältö (1)](https://github.com/user-attachments/assets/a2dfdc98-a9ff-416a-9b17-795c8b2d8bd0)

### Backend API
Tämä on Node.js-pohjainen taustajärjestelmä (backend), joka on rakennettu Express.js-sovelluskehystä käyttäen. 
Sovellus on suunniteltu toimimaan pankkiautomaattijärjestelmän (ATM) rajapintana, tarjoten yhteyden MySQL-tietokantaan ja turvallisen tavan käsitellä käyttäjätietoja.

#### Ominaisuudet
Express-pohjainen API: Valmiiksi konfiguroidut reitit perussivulle ja käyttäjänhallintaan (/users).
Tietokantaintegraatio: Käyttää mysql2-ajuria viestintään MySQL-tietokannan kanssa.
Tietoturva: Salasanojen suojaus on toteutettu bcryptjs-kirjastolla.
Ympäristöhallinta: Herkät tiedot, kuten tietokantatunnukset ja tokenit, hallitaan .env-tiedoston kautta.
Docker-tuki: Sovellus on paketoitu Docker-konttiin, mikä mahdollistaa helpon käyttöönoton eri ympäristöissä.
Sovellus sisältää create_token.js-skriptin, jota voidaan käyttää kryptografisesti vahvojen salausavaimien luomiseen sovelluksen käyttöön.

### Frontend
Sovelluksen käyttöliittymä on toteutettu C++ kielellä hyödyntäen Qt Framework -ohjelmistokehitysympäristöä.
Frontend vastaa käyttäjän syötteiden validoinnista, tiedon visualisoinnista ja suojatusta kommunikaatiosta Backend API:n kanssa.

#### Ominaisuudet
1. Käyttäjän tunnistautuminen ja validointi
Sovellus käyttää QIntValidator-luokkaa rajoittamaan kortin numeron ja PIN-koodin syötöt vain numeroiksi välillä 0–9999, mikä estää virheelliset merkit jo käyttöliittymätasolla.
Kirjautuminen tapahtuu lähettämällä JSON-muotoinen POST-pyyntö API-palvelimelle.
Sovellus käsittelee virhetilanteet, kuten väärän PIN-koodin (HTTP 401) tai palvelinvirheet (HTTP 500), ja antaa käyttäjälle selkeän palautteen

2. Istunnonhallinta (Session Management)
Frontend toteuttaa Singleton-suunnittelumallin (Session-luokka), joka vastaa JWT-tokenin (JSON Web Token) säilyttämisestä muistissa sovelluksen suorituksen ajan.
Kun kirjautuminen onnistuu, saatu token tallennetaan Bearer-otsikkona, jota käytetään myöhemmissä pyynnöissä käyttäjän tunnistamiseen.

3. Sivunavigointi
Sovellus on jaettu useisiin näkymiin (Login, mainPage, TransactionsPage), joita hallitaan dynaamisesti luomalla ja piilottamalla ikkunoita tarpeen mukaan.
Kun kirjautuminen onnistuu, kirjautumissivu piilotetaan ja pääsivu (mainPage) nostetaan esiin

Tiedosto              Kuvaus
login.cpp / .h,      "Kirjautumislogiikka, API-kutsut ja vastausten käsittely."
mainpage.cpp / .h,    Sovelluksen päänäkymä kirjautumisen jälkeen.
transactionspage.cpp, Tilitapahtumien hakuun ja näyttämiseen tarkoitettu logiikka.
*.ui,                 Qt Designerilla luodut visuaaliset käyttöliittymämääritykset.

##### Käytetyt teknologiat ja moduulit
Qt Widgets: Perinteinen työpöytäsovelluksen käyttöliittymäkomponentisto.
Qt Network: Moduuli, jota käytetään HTTP-liikenteeseen ja asynkronisiin verkkopyyntöihin.
JSON-käsittely: QJsonDocument- ja QJsonObject-luokat vastausten parsimiseen.
CMake & qmake: Tukee molempia projektinhallintatyökaluja.

