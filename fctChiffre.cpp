/**
 * @file    fctChiffre.cpp
 * @brief   Fonctions de chiffrement / dechiffrement du TP cryptologie
 *          (Cesar, cryptanalyse, masque jetable, Vigenere, Cisco type 7)
 * @author  MARTINEZ Tristan
 * @date    14/12/2026
 */
#include <iostream>
#include <iomanip>
#include <string>
#include <cstring>
using namespace std;
#include "fctChiffre.h"

// DecalerLettre : decale une lettre de "decalage" rangs dans l'alphabet (modulo 26).
// Les caracteres qui ne sont pas des lettres (espace...) sont renvoyes inchanges.
// Le resultat est toujours en minuscule (le sujet impose des messages en minuscules).
static char DecalerLettre(char lettre, int decalage)
{
    if (lettre >= 'A' && lettre <= 'Z') lettre = (char)(lettre + ('a' - 'A'));   // majuscule -> minuscule
    if (lettre < 'a' || lettre > 'z') return lettre;  // espace ou autre : non code
    char base = 'a';

    int rang = lettre - base;                         // rang 0 a 25 (code ASCII - code de 'a')
    rang = ((rang + decalage) % 26 + 26) % 26;        // modulo 26, jamais negatif
    return (char)(base + rang);
}

// ChiffreCesarC : chiffre un message avec le chiffre de Cesar (chaines de char)
// Entrees : messageClair (message en clair), cle (decalage de 1 a 25)
// Sortie  : messageChif (message chiffre)
//
// i <- 0
// TANT QUE messageClair[i] n'est pas la fin de chaine ('\0')
//     SI messageClair[i] est une lettre ALORS
//         rang <- code ASCII de la lettre - code ASCII de 'a'      (0 a 25)
//         rang <- (rang + cle) modulo 26
//         messageChif[i] <- 'a' + rang
//     SINON (espace)
//         messageChif[i] <- messageClair[i]                                 (non code)
//     FIN SI
//     i <- i + 1
// FIN TANT QUE
// messageChif[i] <- '\0'
void ChiffreCesarC(const char* const messageClair, char* const messageChif, const int cle)
{
    int i = 0;
    while (messageClair[i] != '\0')
    {
        messageChif[i] = DecalerLettre(messageClair[i], cle % 26);
        i++;
    }
    messageChif[i] = '\0';
}

// DechiffreCesarC : dechiffre un message chiffre avec le chiffre de Cesar
// Entrees : messageChif (message chiffre), cle (decalage de 1 a 25)
// Sortie  : messageClair (message en clair)
//
// i <- 0
// TANT QUE messageChif[i] n'est pas la fin de chaine ('\0')
//     SI messageChif[i] est une lettre ALORS
//         rang <- code ASCII de la lettre - code ASCII de 'a'      (0 a 25)
//         rang <- (rang - cle + 26) modulo 26     (+26 : pas de nombre negatif)
//         messageClair[i] <- 'a' + rang
//     SINON
//         messageClair[i] <- messageChif[i]
//     FIN SI
//     i <- i + 1
// FIN TANT QUE
// messageClair[i] <- '\0'
void DechiffreCesarC(const char* const messageChif, char* const messageClair, const int cle)
{
    int i = 0;
    while (messageChif[i] != '\0')
    {
        // soustraire la cle = ajouter (26 - cle), puis modulo 26 dans DecalerLettre
        messageClair[i] = DecalerLettre(messageChif[i], 26 - (cle % 26));
        i++;
    }
    messageClair[i] = '\0';
}

// ChiffreCesarS : meme algorithme que ChiffreCesarC mais avec des string
// Entrees : messageClair (string), cle (1 a 25)       Retour : message chiffre (string)
//
// messageChif <- chaine vide
// POUR i de 0 a longueur(messageClair) - 1
//     messageChif <- messageChif + lettre decalee de "cle" (espaces inchanges)
// FIN POUR
// RETOURNER messageChif
string ChiffreCesarS(string messageClair, int cle)
{
    string messageChif;
    for (size_t i = 0; i < messageClair.length(); i++)
    {
        messageChif.push_back(DecalerLettre(messageClair[i], cle % 26));
    }
    return messageChif;
}

// DechiffreCesarS : meme algorithme que DechiffreCesarC mais avec des string
// Entrees : messageChif (string), cle (1 a 25)        Retour : message en clair (string)
//
// messageClair <- chaine vide
// POUR i de 0 a longueur(messageChif) - 1
//     messageClair <- messageClair + lettre decalee de (26 - cle) (espaces inchanges)
// FIN POUR
// RETOURNER messageClair
string DechiffreCesarS(string messageChif, int cle)
{
    string messageClair;
    for (size_t i = 0; i < messageChif.length(); i++)
    {
        messageClair.push_back(DecalerLettre(messageChif[i], 26 - (cle % 26)));
    }
    return messageClair;
}

// ForceBruteS : attaque par force brute sur le chiffre de Cesar
// Entree : message (message chiffre)
//
// POUR cle de 1 a 25
//     messageClair <- DechiffreCesarS(message, cle)     (equivalent a chiffrer avec 26 - cle)
//     Afficher cle et messageClair
// FIN POUR
// L'utilisateur lit les 25 propositions et repere celle qui a du sens.
void ForceBruteS(const string message)
{
    for (int cle = 1; cle <= 25; cle++)
    {
        cout << "cle " << setw(2) << cle << " : " << DechiffreCesarS(message, cle) << endl;
    }
}

// AnalyseFreqS : analyse frequentielle d'un message chiffre par Cesar (texte en francais)
// Entree : messageChif (message chiffre)
//
// Declarer occurrences[26] <- 0 et total <- 0
// POUR chaque caractere c du message
//     SI c est une lettre ALORS
//         occurrences[rang de c] <- occurrences[rang de c] + 1
//         total <- total + 1
//     FIN SI
// FIN POUR
// POUR chaque lettre de l'alphabet (rang de 0 a 25)
//     frequence <- 100 * occurrences[rang] / total
//     En francais la lettre la plus frequente est 'e' : si cette lettre codait 'e'
//     alors cle <- (rang - rang de 'e' + 26) modulo 26
//     Afficher lettre, frequence et cle
// FIN POUR
// SUPPLEMENT : lettre la plus frequente du message
//     cleProbable <- (rang de la lettre la plus frequente - rang de 'e' + 26) modulo 26
//     Afficher la cle probable et DechiffreCesarS(messageChif, cleProbable)
void AnalyseFreqS(const string messageChif)
{
    int occurrences[26] = { 0 };
    int total = 0;

    for (size_t i = 0; i < messageChif.length(); i++)
    {
        char c = messageChif[i];
        if (c >= 'A' && c <= 'Z') c = (char)(c + ('a' - 'A'));   // passage en minuscule
        if (c >= 'a' && c <= 'z')
        {
            occurrences[c - 'a']++;
            total++;
        }
    }
    if (total == 0)
    {
        cout << "Aucune lettre a analyser." << endl;
        return;
    }

    int rangMax = 0;
    cout << "Lettre | Frequence (%) | Cle si cette lettre code un 'e'" << endl;
    for (int rang = 0; rang < 26; rang++)
    {
        double frequence = 100.0 * occurrences[rang] / total;
        int cle = (rang - ('e' - 'a') + 26) % 26;
        cout << "   " << (char)('a' + rang) << "   |    "
             << fixed << setprecision(2) << setw(6) << frequence
             << "     | " << cle << endl;
        if (occurrences[rang] > occurrences[rangMax]) rangMax = rang;
    }

    int cleProbable = (rangMax - ('e' - 'a') + 26) % 26;
    cout << endl << "Lettre la plus frequente : " << (char)('a' + rangMax) << endl;
    cout << "Cle probable : " << cleProbable << endl;
    cout << "Message en clair probable : " << DechiffreCesarS(messageChif, cleProbable) << endl;
}

// ForceBruteC : attaque par force brute (version tableau de char)
// Entree : message (message chiffre)
//
// POUR cle de 1 a 25
//     afficher cle et le message dechiffre avec cette cle
// FIN POUR
// (meme algorithme que ForceBruteS : on convertit le message en string)
void ForceBruteC(const char* const message)
{
    ForceBruteS(string(message));
}

// AnalyseFreqC : analyse frequentielle (version tableau de char)
// Entree : messageChif (message chiffre)
//
// (meme algorithme que AnalyseFreqS : on convertit le message en string)
void AnalyseFreqC(const char* const messageChif)
{
    AnalyseFreqS(string(messageChif));
}

// AfficherTabCharEnHexa : affiche en hexadecimal chaque octet d'une chaine (jusqu'au '\0'),
// toujours sur 2 chiffres, avec un espace entre les octets
void AfficherTabCharEnHexa(const char* const tabChar)
{
    for (int i = 0; tabChar[i] != '\0'; i++)
    {
        cout << hex << setw(2) << setfill('0') << (int)(unsigned char)tabChar[i] << " ";
    }
    cout << dec << setfill(' ');
}

// AfficherOctets : comme AfficherTabCharEnHexa mais avec la taille explicite
// (utile quand un octet vaut 0, ce qui arrive avec un XOR)
static void AfficherOctets(const char tab[], int taille)
{
    for (int i = 0; i < taille; i++)
    {
        cout << hex << setw(2) << setfill('0') << (int)(unsigned char)tab[i] << " ";
    }
    cout << dec << setfill(' ');
}

// HexVersValeur : valeur (0 a 15) d'un caractere hexadecimal '0'-'9', 'a'-'f', 'A'-'F'
static unsigned char HexVersValeur(char c)
{
    if (c >= '0' && c <= '9') return (unsigned char)(c - '0');
    if (c >= 'a' && c <= 'f') return (unsigned char)(c - 'a' + 10);
    if (c >= 'A' && c <= 'F') return (unsigned char)(c - 'A' + 10);
    return 0;
}

// ConvertirHexChar : convertit une chaine de chiffres hexa en octets (2 caracteres -> 1 octet)
// exemple : "0fa532" -> [0x0f, 0xa5, 0x32]. Le tableau de sortie a la moitie de la taille.
void ConvertirHexChar(const char* const tabH, char* const tabO)
{
    int nbOctets = (int)strlen(tabH) / 2;
    for (int i = 0; i < nbOctets; i++)
    {
        tabO[i] = (char)(HexVersValeur(tabH[2 * i]) * 16 + HexVersValeur(tabH[2 * i + 1]));
    }
}

// MasqueJetable : chiffre (ou dechiffre, c'est la meme operation) avec le masque jetable
// Entrees : messageIn (message), masque (cle au moins aussi longue que le message)
// Sortie  : messageOut (resultat)
//
// taille <- longueur de messageIn (limitee a la longueur du masque)
// POUR i de 0 a taille - 1
//     messageOut[i] <- messageIn[i] XOR masque[i]
// FIN POUR
// messageOut[taille] <- 0
void MasqueJetable(const char* const messageIn, const char* const masque, char* const messageOut)
{
    int taille = (int)strlen(messageIn);
    if ((int)strlen(masque) < taille) taille = (int)strlen(masque);
    for (int i = 0; i < taille; i++)
    {
        messageOut[i] = messageIn[i] ^ masque[i];
    }
    messageOut[taille] = 0;
}

// ChiffreVigenere : chiffre avec le chiffre de Vigenere (cle = un mot en minuscules)
// Chaque lettre de la cle donne le decalage : a -> 1, b -> 2, c -> 3 ...
//
// i <- 0 ; j <- 0 (position dans la cle)
// TANT QUE messageClair[i] n'est pas la fin de chaine
//     SI messageClair[i] est une lettre ALORS
//         decalage <- (cle[j] - 'a') + 1
//         messageChif[i] <- lettre decalee de "decalage" (modulo 26)
//         j <- (j + 1) modulo longueur(cle)       (on reapplique la cle)
//     SINON
//         messageChif[i] <- messageClair[i]       (espace non code, la cle n'avance pas)
//     FIN SI
//     i <- i + 1
// FIN TANT QUE
// messageChif[i] <- '\0'
void ChiffreVigenere(const char* const messageClair, char* const messageChif, const char* const cle)
{
    int tailleCle = (int)strlen(cle);
    int i = 0, j = 0;
    while (messageClair[i] != '\0')
    {
        char c = messageClair[i];
        if (((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) && tailleCle > 0)
        {
            int decalage = (cle[j] - 'a') + 1;
            messageChif[i] = DecalerLettre(c, decalage);
            j = (j + 1) % tailleCle;
        }
        else
        {
            messageChif[i] = c;
        }
        i++;
    }
    messageChif[i] = '\0';
}

// DechiffreVigenere : meme algorithme que ChiffreVigenere mais le decalage est soustrait
// (on ajoute 26 - decalage avant le modulo 26 pour eviter les nombres negatifs)
void DechiffreVigenere(const char* const messageChif, char* const messageClair, const char* const cle)
{
    int tailleCle = (int)strlen(cle);
    int i = 0, j = 0;
    while (messageChif[i] != '\0')
    {
        char c = messageChif[i];
        if (((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) && tailleCle > 0)
        {
            int decalage = (cle[j] - 'a') + 1;
            messageClair[i] = DecalerLettre(c, 26 - (decalage % 26));
            j = (j + 1) % tailleCle;
        }
        else
        {
            messageClair[i] = c;
        }
        i++;
    }
    messageClair[i] = '\0';
}

// DechiffreCode7 : retrouve le mot de passe en clair a partir d'un mot de passe CISCO type 7
//
// Declaration et initialisation de la table du masque type 7
// Declaration des tableaux : mot de passe en caractere hexa, en octet, en clair
// Saisie du mot de passe chiffre (faite dans Crypto.cpp : il arrive en parametre)
// Extraction de la longueur du mot de passe
// Extraction de la graine (seed)
// Affichage du seed
// Conversion du mot de passe saisie (chaine de caractere) en une suite d'octet correspondant
// Reaffichage du mot de passe chiffre a partir du tableau d'octet
// POUR TOUS les elements du tableau d'octets sauf le premier
//     realiser un XOR entre les octets de ce tableau et la table de code avec le
//     decalage egale au seed
// Affichage du tableau resultat = mot de passe en clair
void DechiffreCode7(const char* const mdpChifH, char* const mdpClair)
{
    // Table du masque type 7 (26 octets)
    char tabcCode7[] = { 0x64, 0x73, 0x66, 0x64, 0x3b, 0x6b, 0x66, 0x6f, 0x41, 0x2c,
                         0x2e, 0x69, 0x79, 0x65, 0x77, 0x72, 0x6b, 0x6c, 0x64, 0x4a,
                         0x4b, 0x44, 0x48, 0x53, 0x55, 0x42 };
    char mdpOctets[MAX];     // mot de passe chiffre en octets

    mdpClair[0] = '\0';
    int longueur = (int)strlen(mdpChifH);
    if (longueur < 4 || longueur % 2 != 0 || longueur > 2 * 26 + 2)
    {
        cout << "Mot de passe type 7 invalide (2 chiffres de seed + 2 caracteres hexa par lettre)." << endl;
        return;
    }

    // le seed est ecrit en decimal dans les deux premiers caracteres
    int seed = (mdpChifH[0] - '0') * 10 + (mdpChifH[1] - '0');
    cout << "Seed : " << seed << endl;

    ConvertirHexChar(mdpChifH, mdpOctets);
    int nbOctets = longueur / 2;
    cout << "Mot de passe chiffre en octets : ";
    AfficherOctets(mdpOctets, nbOctets);
    cout << endl;

    for (int i = 1; i < nbOctets; i++)
    {
        mdpClair[i - 1] = mdpOctets[i] ^ tabcCode7[(seed + i - 1) % 26];
    }
    mdpClair[nbOctets - 1] = '\0';
}
