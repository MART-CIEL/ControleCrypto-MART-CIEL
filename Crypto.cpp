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

// AfficherOctets : affiche en hexa "taille" octets d'un tableau (2 chiffres, un espace entre octets)
static void AfficherOctets(const char tab[], int taille)
{
    for (int i = 0; i < taille; i++)
    {
        cout << hex << setw(2) << setfill('0') << (int)(unsigned char)tab[i] << " ";
    }
    cout << dec << setfill(' ');
}

// GenererMasque : remplit le masque avec "taille" octets aleatoires
static void GenererMasque(char masqueC[], int taille)
{
    random_device graine;
    mt19937 generateur(graine());
    uniform_int_distribution<int> octet(1, 255);
    for (int i = 0; i < taille; i++) masqueC[i] = (char)octet(generateur);
    masqueC[taille] = 0;
}

// Scenario : masque jetable (message en ASCII, masque et message chiffre en hexa)
static void TestMasqueJetable()
{
    char mesClairC[MAX];     // message en clair
    char mesChifC[MAX];      // message chiffre
    char masqueC[MAX];       // masque jetable
    int choix;

    cout << "1 = Chiffrer, 2 = Dechiffrer : ";
    cin >> choix;
    cin.ignore();
    if (choix == 1)
    {
        cout << "Message en clair : ";
        cin.getline(mesClairC, sizeof(mesClairC) / 2);
        int tailleMessage = (int)strlen(mesClairC);
        char aleatoire;
        cout << "Generer le masque aleatoirement (o/n) ? ";
        cin >> aleatoire;
        if (aleatoire == 'o')
        {
            GenererMasque(masqueC, tailleMessage);
            cout << "Masque genere (a conserver) : ";
            AfficherOctets(masqueC, tailleMessage);
            cout << endl;
        }
        else
        {
            unsigned int valOctet;
            cout << "Entrez le masque en hexa soit " << tailleMessage << " nombres separes par un espace : ";
            for (int numLet = 0; numLet < tailleMessage; numLet++)
            {
                cin >> hex >> valOctet;              // la saisie est comprise comme de l'hexadecimal
                masqueC[numLet] = (char)valOctet;    // affecte au bon octet du masque
            }
            masqueC[tailleMessage] = 0;
            cin >> dec;
        }
        MasqueJetable(mesClairC, masqueC, mesChifC);
        cout << "Message chiffre en hexa : ";
        AfficherOctets(mesChifC, tailleMessage);
        cout << endl;
    }
    else
    {
        int taille;
        unsigned int valOctet;
        cout << "Nombre d'octets du message chiffre : ";
        cin >> taille;
        if (taille < 1 || taille >= MAX) { cout << "Taille invalide." << endl; return; }
        cout << "Message chiffre en hexa (" << taille << " nombres separes par un espace) : ";
        for (int i = 0; i < taille; i++) { cin >> hex >> valOctet; mesChifC[i] = (char)valOctet; }
        cout << "Masque en hexa (" << taille << " nombres separes par un espace) : ";
        for (int i = 0; i < taille; i++) { cin >> hex >> valOctet; masqueC[i] = (char)valOctet; }
        cin >> dec;
        mesChifC[taille] = 0;
        masqueC[taille] = 0;
        MasqueJetable(mesChifC, masqueC, mesClairC);
        cout << "Message en clair : " << mesClairC << endl;
    }
}

// Scenario : chiffre de Vigenere
static void TestVigenere()
{
    char message[MAX], resultat[MAX], cle[MAX];
    int choix;

    cout << "1 = Chiffrer, 2 = Dechiffrer : ";
    cin >> choix;
    cin.ignore();
    cout << "Cle (mot en minuscules) : ";
    cin.getline(cle, sizeof(cle));
    cout << "Message : ";
    cin.getline(message, sizeof(message));
    if (choix == 1)
    {
        ChiffreVigenere(message, resultat, cle);
        cout << "Message chiffre : " << resultat << endl;
    }
    else
    {
        DechiffreVigenere(message, resultat, cle);
        cout << "Message en clair : " << resultat << endl;
    }
}

// Scenario : retrouver un mot de passe CISCO type 7
static void TestCode7()
{
    char mdpChifH[MAX];      // mot de passe chiffre saisi (caracteres hexa)
    char mdpClair[MAX];      // mot de passe en clair

    cout << "Mot de passe chiffre (type 7) : ";
    cin.getline(mdpChifH, sizeof(mdpChifH));
    DechiffreCode7(mdpChifH, mdpClair);
    cout << "Mot de passe en clair : " << mdpClair << endl;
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
        cout << "5 - Masque jetable (Vernam)" << endl;
        cout << "6 - Vigenere" << endl;
        cout << "7 - Mot de passe CISCO type 7" << endl;
        cout << "0 - Quitter" << endl << "Choix : ";
        cin >> choix;
        cin.ignore();
        switch (choix)
        {
        case 1: TestCesarC(); break;
        case 2: TestCesarS(); break;
        case 3: TestForceBrute(); break;
        case 4: TestAnalyseFreq(); break;
        case 5: TestMasqueJetable(); break;
        case 6: TestVigenere(); break;
        case 7: TestCode7(); break;
        }
    } while (choix != 0 && cin);
    return 0;
}
