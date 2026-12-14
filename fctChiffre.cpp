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

