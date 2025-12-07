// Fedor Savchuk

#include <iostream>
#include <locale>
#include <ctime>
#include "funktiot.h"

using namespace std;


int main()
{
    setlocale(LC_ALL, "FI-fi");

    // satunnaislukugeneraattorin alustus, jotta saadaan eri tuloksia
    srand(static_cast<unsigned int>(time(0)));

    //aika ja päivämäärä
    time_t now = time(0);

    // lasketaan asukasmaara 
    asukasmaara();

    cout << "----------------------------------------------" << endl;
    cout << "Tevetuloa Huvila hotellin varausjärjestelmään!" << endl;
    cout << "Tällä hetkellä meillä on saatavilla " << vapaat() << " huonetta." << endl;
    cout << "----------------------------------------------" << endl;
    cout << ctime(&now) << endl;

    cout << "Päävalikko:" << endl;
    cout << "1 - Tee varaus" << endl;
    cout << "2 - Löydä oma varauksesi" << endl;
    cout << "3 - Yhteystiedot" << endl;
    cout << "0 - Poistu ohjelmasta" << endl;
    cout << "Voit siirtyä valikon osioihin painamalla 1, 2, 3 tai 0." << endl;
    // kutsutaan valikko funktiota
    valikko();

    return 0;
} 