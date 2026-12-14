/**
 * @file    Crypto.cpp
 * @brief   Programme principal du TP cryptologie : menu et scenarios de test
 * @author  MARTINEZ Tristan
 * @date    14/12/2026
 */
#include <iostream>
#include <string>
#include <cstring>
#include <random>
#include <iomanip>
using namespace std;
#include "fctChiffre.h"

// Scenario : chiffrer / dechiffrer avec le code Cesar (tableaux de char)
static void TestCesarC()
{
    char mesClairC[MAX];     // message en clair (chaine de char)
    char mesChifC[MAX];      // message chiffre (chaine de char)
    int cle, choix;

    cout << "Cle de codage (entre 1 et 25) : ";
    cin >> cle;
    cout << "1 = Chiffrer, 2 = Dechiffrer : ";
    cin >> choix;

    if (choix == 1)
    {
        cout << "Message en clair : ";
        cin >> mesClairC;
        ChiffreCesarC(mesClairC, mesChifC, cle);
        cout << "Message chiffre : " << mesChifC << endl;
    }
    else
    {
        cout << "Message chiffre : ";
        cin >> mesChifC;
        DechiffreCesarC(mesChifC, mesClairC, cle);
        cout << "Message en clair : " << mesClairC << endl;
    }
}

int main()
{
    int choix;
    do
    {
        cout << endl << "===== TP Cryptologie =====" << endl;
        cout << "1 - Cesar (tableaux de char)" << endl;
        cout << "0 - Quitter" << endl << "Choix : ";
        cin >> choix;
        cin.ignore();
        switch (choix)
        {
        case 1: TestCesarC(); break;
        }
    } while (choix != 0 && cin);
    return 0;
}
