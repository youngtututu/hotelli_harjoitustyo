#include "funktiot.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>

// huoneiden kokonaismäärä on constantti
const int huoneet = 40;
int varatut = 0;
int varaus_numero;

// varausrakenteen määrittely
// käytetään vectoria tallentamaan varaukset muistiin
struct Varaus
{
    string nimi;
    string sukunimi;
    string sahkoposti;
    int puhelin;
    int varaus_numero;
    int huonenumero;
    int varaus_paivat;
    int lisapalvelut;
    double varaus_hinta;
    int aamiainen;
    int spa;
    int kantaAsiakas;
};

vector<Varaus> varaukset;


// tarkistetaan että syöte sisältää vain kirjaimia
string syoteTarkistus1(const string& kysymys)
{
    string syote;
    
    while (true)
    {
        cout << kysymys;
        cin >> syote;
        bool ok = true;
        for (char c : syote)
        {
            if (!isalpha(c)) ok = false;
        }
        if (ok) return syote;
        else cout << "Virheellinen syöte. Yritä uudelleen." << endl;
    }
}

// tarkistetaan että syöte on kokonaisluku
int syoteTarkistus2(const string& kysymys)
{
    int syote;

    cout << kysymys;
    while (true)
    {
        if (cin >> syote)
        {
            return syote;
        }
        cin.clear(); 
        cin.ignore(1000, '\n'); 
        cout << "Virheellinen syöte. Yritä uudelleen." << endl; 
    }
     
}

// tarkistetaan että syöte on joko 0 tai 1
int syoteTarkistus3(const string& kysymys)
{
    int syote;

    cout << kysymys;
    while (true)
    {
        if (cin >> syote)
        {
            if (syote == 0 || syote == 1)
            return syote;
        }
        cin.clear(); 
        cin.ignore(1000, '\n'); 
        cout << "Virheellinen syöte. Yritä uudelleen." << endl; 
    }
     
}

// lasketaan vapaat huoneet
int vapaat()
{
    return huoneet - varatut;
}

// luodaan satunnainen varausnumero
int luo_numero()
{   
    varaus_numero = rand() % 90000 + 10000;
    return varaus_numero;
}

// arvotaan vapaa huonenumero
// varmistetaan että huonenumero on vapaa
int numArvonta()
{   
    if (varatut < huoneet)
    {
        return rand() % (huoneet - varatut) + 1;
    }
    else
    {
        return -1;
    }
}

// lasketaan yhteen varauksen hinta
void hintaLaskuri(Varaus& v)
{
    // arvotaan perushinta väliltä 80-100
    double perusHinta = rand() % 21 + 80;
    double hinta = perusHinta * v.varaus_paivat;

    if (v.aamiainen == 1)
    {
        hinta += 19 * v.varaus_paivat;
    }
    if (v.spa == 1)
    {
        hinta += 45 * v.varaus_paivat;
    }
    if (v.kantaAsiakas == 1)
    {
        hinta = hinta * 0.9; 
    }
    v.varaus_hinta = hinta;
}

// tallennetaan varaus tiedostoon
void varausTallennus(const Varaus& v)
{
    ofstream f("asukkaat.txt" , ios::app);

    if (!f)
    {
        cerr << "Tiedostoa ei voida avata!" << endl;
        return;
    }

    // tallennetaan varauksen tiedot tiedostoon käyttäen puolipistettä erottimena
    f << v.nimi << "; " << v.sukunimi << "; " << v.sahkoposti << "; "
      << v.puhelin << "; " << v.varaus_numero << "; " << "Huone: " << v.huonenumero << "; "
      << v.varaus_paivat << " päivää" << ";" << endl;

    f.close();
    
}

// tehdään varaus
void tee_varaus()
{
    Varaus uusi_varaus; // luodaan uusi varausrakenne
    cout << vapaat() << " huonetta on saatavilla." << endl;
    cout << "-----------------------------" << endl;
    uusi_varaus.nimi = syoteTarkistus1("Anna nimesi: ");
    uusi_varaus.sukunimi = syoteTarkistus1("Anna sukunimesi: ");
    cout << "Anna sähköpostiosoitteesi: ";
    cin >> uusi_varaus.sahkoposti;
    uusi_varaus.puhelin = syoteTarkistus2("Anna puhelinnumerosi: ");
    uusi_varaus.varaus_paivat = syoteTarkistus2("Kuinka moneksi päiväksi haluat varata huoneen? ");
    uusi_varaus.aamiainen = syoteTarkistus3("Haluatko lisätä aamiaisen varaukseesi? (1 = Kyllä, 0 = Ei): ");
    uusi_varaus.spa = syoteTarkistus3("Haluatko lisätä spa-palvelut varaukseesi? (1 = Kyllä, 0 = Ei): ");
    uusi_varaus.kantaAsiakas = syoteTarkistus3("Onko sinulla kanta-asiakkuutta? (1 = Kyllä, 0 = Ei): ");
    uusi_varaus.huonenumero = numArvonta() + 30; // huonenumero arvotaan väliltä 31-70
    cout << "-----------------------------" << endl;
    cout << "Sinulle on varattu huone numero: " << uusi_varaus.huonenumero << endl; 
    cout << "-----------------------------" << endl;
    uusi_varaus.varaus_numero = luo_numero();
    uusi_varaus.varaus_numero = varaus_numero;
    hintaLaskuri(uusi_varaus);
    
    cout << "Varaushintasi on: " << uusi_varaus.varaus_hinta << " euroa." << endl;
    cout << "-----------------------------" << endl;
    // näytetään valitut lisäpalvelut
    for (uusi_varaus.lisapalvelut = 0; uusi_varaus.lisapalvelut < 3; uusi_varaus.lisapalvelut++)
    {
        if (uusi_varaus.lisapalvelut == 0 && uusi_varaus.aamiainen == 1)
        {
            cout << "- Aamiainen lisätty varaukseesi." << endl;
        }
        else if (uusi_varaus.lisapalvelut == 1 && uusi_varaus.spa == 1)
        {
            cout << "- Spa-palvelut lisätty varaukseesi." << endl;
        }
        else if (uusi_varaus.lisapalvelut == 2 && uusi_varaus.kantaAsiakas == 1)
        {
            cout << "- Kanta-asiakasalennus on voimassa." << endl;
        }
    }
    // tallennetaan varaus muistiin ja tiedostoon
    varaukset.push_back(uusi_varaus);
    varausTallennus(uusi_varaus);
    varatut++; // huoneiden varausmäärää kasvatetaan yhdellä, koska varaus on tehty
    cout << "-----------------------------" << endl;
    cout << "Varaus on tehty onnistuneesti! Varausnumerosi: " << varaus_numero << endl;
}

// haetaan varaus tiedostosta varausnumerolla
void varausHaku()
{
    ifstream f("asukkaat.txt");
    if (!f)
    {
        cerr << "Tiedostoa ei voida avata!" << endl;
        return;
    }

    // pyydetään käyttäjältä varaustunnus
    int haettu_numero;
    cout << "Anna varausnumerosi: ";
    cin >> haettu_numero;
    string line;
    bool loytyi = false;

    // etsitään varausta tiedostosta käyttäen varaustunnusta
    while (getline(f, line))
    {
        // tarkistetaan löytyikö rivi, jossa on haettu tunnus
        if (line.find(to_string(haettu_numero)) != string::npos)
        {
            cout << "Varaus löytyi: " << line << endl;
            loytyi = true;
            break;
        }
    }
    
    // jos varausta ei löytynyt, tulostetaan viesti
    if (!loytyi)
    {
        cout << "Varausta ei löytynyt." << endl;
    }
    f.close();

    return;
}

/* Lasketaan varattujen huoneiden määrä tiedostosta, päivitetään muuttuja varatut.
Tiedostossa jokainen rivi vastaa yhtä varausta, joten luetaan tiedosto rivi riviltä ja lasketaan rivit */

void asukasmaara()
{
    ifstream f("asukkaat.txt");

    if (!f)
    {
        cerr << "Tiedostoa ei voida avata!" << endl;
        return;
    }

    string line;
    while (getline(f, line))
    {
       if (!line.empty())
        varatut++;
    }


    f.close();
}


// käytetään switch-case rakennetta valikon hallintaan
void valikko ()
{
    int valinta1;
    while (true)
    {
        cin >> valinta1;
        switch (valinta1)
        {
            case 1:
                cout << "-----------------------------" << endl;
                cout << "Tehdään varaus" << endl;
                tee_varaus();
                cout << "-----------------------------" << endl;
                cout << "Valitse 1, 2, 3 tai 0 siirtyäksesi valikon osioihin." << endl;

                break;
            case 2:
                cout << "Hae oma varauksesi tunnuksella" << endl;
                cout << "-----------------------------" << endl;
                varausHaku();
                cout << "-----------------------------" << endl;
                cout << "Valitse 1, 2, 3 tai 0 siirtyäksesi valikon osioihin." << endl;
                break;
            case 3:
                cout << "-----------------------------" << endl;
                cout << "Avaan osion 'Yhteystiedot'" << endl;
                cout << "........" << endl;
                cout << "-----------------------------" << endl;
                cout << "Hotelli 'Huvila'" << endl;
                cout << "Osoite: Paperitehtaanraitti, 33250, Tampere" << endl;
                cout << "Sähköposti: fedor.savchuk@hotmail.com" << endl;
                cout << "Puhelin: +358 41 5701054" << endl;
                cout << "-----------------------------" << endl;
                cout << "Valitse 1, 2, 3 tai 0 siirtyäksesi valikon osioihin." << endl;
                break;
            case 0:
                cout << "-----------------------------" << endl;
                cout << "Kiitos käynnistä! Nähdään myöhemmin." << endl;
                return; 
            default:
                cout << "Jokin meni pieleen! Kokeile uudestaan." << endl;
                continue;
        }
    }
}

