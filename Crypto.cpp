/// @file Crypto.cpp 
/// @brief STS CIEL Branly Module Cyber sur la cryptographie
/// @details Pour GitHub Classroom
/// @author SD
/// @version 0.2 - Visual Studio 2022
/// @date 30/10/2026

#include <iostream>
#include "fctChiffre.h"

using namespace std;

int main()
{
	std::locale::global(std::locale("fr-FR"));		// pour les accents
	// Déclarion des variables
	char choix = '1';
	char masqueC[MAX];		// masque utilisé (chaine de char)
	char mesClairC[MAX];	// message (chaine de char) 
	char mesChifC[MAX];		// message chiffré (chaine de char)
	int cle=0;				// Clé
	size_t tailleMessage=0;	// taille d'un message en string

	// Menu
	cout << "Bonjours et bienvenue, veuillez choisir parmie tout ces programme\n"; int Choix;
	cout << "ChiffreCesarC = 1\n";
	cout << "DechiffreCesarC = 2\n";
	cout << "ForceBruteC = 3\n";
	cin >> Choix;
	if (Choix == 1)
	{
		cout << "entrez le message en clair :\n";
		cin.ignore();
		cin.getline(mesClairC, sizeof(mesClairC));
		cout << "entrez la cle :\n";
		cin >> cle;
		ChiffreCesarC(mesClairC, mesChifC, cle);
		cout << "message chiffre : " << mesChifC << endl;
	}
	else if (Choix == 2 )
	{
		cout << "entrez le message chiffre :\n";
		cin.ignore();
		cin.getline(mesChifC, sizeof(mesChifC));
		cout << "entrez la cle :\n";
		cin >> cle;
		DechiffreCesarC(mesChifC, mesClairC, cle);
		cout << "message dechiffre : " << mesClairC << endl;
	}

	else if (Choix == 3)
	{
		cout << "entrez le message chiffre :\n";
		cin.ignore();
		cin.getline(mesChifC, sizeof(mesChifC));
		ForceBruteC(mesChifC);
	}
		// A completer

	return EXIT_SUCCESS;

}