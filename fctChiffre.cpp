#include "fctChiffre.h"
#include <cstring>  // Pour strlen
#include<iostream>
using namespace std;


//POUR chaque caratère du message en clair
//	déterminé le code 0-25 du caractère
//	ajouter la clé et prendre modulo 26
//	déterminer le caractère au message chiffré
//ajouter le caractère nul de fin chaine
//retourné le message chiffré

void ChiffreCesarC(const char* const messageClair, char* const messageChif, const int cle)
{
	int i = 0;
	// TANT QUE l'on a pas atteint la fin de la chaine ou la fin du tableau
	while (messageClair[i] != 0 && i < MAX - 1)
	{
		// SI le caractère est un espace ALORS ne pas le chiffrer
		if (messageClair[i] != 0x20)
			// Décaler le code ASCII du code de 'a' puis ajouter la clé de chiffrement puis faire modulo de 26
			messageChif[i] = (messageClair[i] - 'a' + cle) % 26 + 'a';
		else
			messageChif[i] = 0x20;
		i++;
	}
	messageChif[i] = 0; //fin de chaine
}

void DechiffreCesarC(const char* const messageChif, char* const messageClair, const int cle)
{
	// reprend le message  chiffré et applique la clé de déchiffrement donnée, on lui ajoute également 26 pour ne pas avoir de chiffre négatif
	ChiffreCesarC(messageChif, messageClair, 26 - cle); 

}
//Déclarer un tableau messageClair de taille MAX
//Pour chaque clé dans la liste des clés posées
//Faire l’opération souhaitée sur messageClair
//Fin
void ForceBruteC(const char* const message)
{


}

void AnalyseFreqC(const char* const messageChif)
{
	// A completer

}

string ChiffreCesarS(const string messageClair, const int cle)
{
	// Supplément
	return string();

}

string DechiffreCesarS(const string messageChif, const int cle)
{
	// Supplément
	return string();
}

void ForceBruteS(const string message)
{
	// Supplément

}

void AnalyseFreqS(const string messageChif)
{
	// Supplément

}

void MasqueJetable(const char* const messageIn, const char* const masque, char* const messageOut)
{
	// A completer

}

void ChiffreVigenere(const char* const messageClair, char* const messageChif, const char* const cle)
{
	// A completer

}

void DechiffreVigenere(const char* const messageChif, char* const messageClair, const char* const cle)
{
	// A completer

}

void DechiffreCode7(const char* const mdpChifH, char* const mdpClair)
{
	// A completer

}

/////////////////////////////////////////////////////////////

void AfficherTabCharEnHexa(const char* const tabChar)
{
	for (unsigned int ind = 0; ind < strlen(tabChar); ind++)
	{
		if ((unsigned char)tabChar[ind] < 0x10) cout << 0;
		cout << hex << (unsigned int)(unsigned char)tabChar[ind] << " ";
	}
	cout << endl;
}

void ConvertirHexChar(const char* const tabH, char* const tabO)
{
	for (unsigned int ind = 0; ind < strlen(tabH) / 2; ind++)
	{
		tabO[ind] = 16 * ((tabH[2 * ind] >= 'A') ? (tabH[2 * ind] - 'A' + 10) : (tabH[2 * ind] - '0')) +
			((tabH[2 * ind + 1] >= 'A') ? (tabH[2 * ind + 1] - 'A' + 10) : (tabH[2 * ind + 1] - '0'));
	}
	tabO[strlen(tabH) / 2] = 0;
	return;
}


