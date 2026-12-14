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
    cin.ignore();   // supprime le retour chariot reste dans le tampon apres cin
    if (choix == 1)
    {
        cout << "Message en clair : ";
        cin.getline(mesClairC, sizeof(mesClairC));
        ChiffreCesarC(mesClairC, mesChifC, cle);
        cout << "Message chiffre : " << mesChifC << endl;
    }
    else
    {
        cout << "Message chiffre : ";
        cin.getline(mesChifC, sizeof(mesChifC));
        DechiffreCesarC(mesChifC, mesClairC, cle);
        cout << "Message en clair : " << mesClairC << endl;
    }
}

// Scenario : chiffrer / dechiffrer avec le code Cesar (string)
static void TestCesarS()
{
    string mesClairS, mesChifS;
    int cle, choix;

    cout << "Cle de codage (entre 1 et 25) : ";
    cin >> cle;
    cout << "1 = Chiffrer, 2 = Dechiffrer : ";
    cin >> choix;
    cin.ignore();
    if (choix == 1)
    {
        cout << "Message en clair : ";
        getline(cin, mesClairS);
        cout << "Message chiffre : " << ChiffreCesarS(mesClairS, cle) << endl;
    }
    else
    {
        cout << "Message chiffre : ";
        getline(cin, mesChifS);
        cout << "Message en clair : " << DechiffreCesarS(mesChifS, cle) << endl;
    }
}

// Scenario : attaque par force brute
static void TestForceBrute()
{
    string mesChifS;
    cout << "Message chiffre : ";
    getline(cin, mesChifS);
    ForceBruteS(mesChifS);
}

// Scenario : analyse frequentielle
static void TestAnalyseFreq()
{
    string mesChifS;
    cout << "Message chiffre (texte francais assez long) : ";
    getline(cin, mesChifS);
    AnalyseFreqS(mesChifS);
}

int main()
{
    int choix;
    do
    {
        cout << endl << "===== TP Cryptologie =====" << endl;
        cout << "1 - Cesar (tableaux de char)" << endl;
        cout << "2 - Cesar (string)" << endl;
        cout << "3 - Cryptanalyse : force brute" << endl;
        cout << "4 - Cryptanalyse : analyse frequentielle" << endl;
        cout << "0 - Quitter" << endl << "Choix : ";
        cin >> choix;
        cin.ignore();
        switch (choix)
        {
        case 1: TestCesarC(); break;
        case 2: TestCesarS(); break;
        case 3: TestForceBrute(); break;
        case 4: TestAnalyseFreq(); break;
        }
    } while (choix != 0 && cin);
    return 0;
}
