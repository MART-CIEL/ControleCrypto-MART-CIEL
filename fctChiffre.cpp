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
    messageChif[0] = '\0';
}

void DechiffreCesarC(const char* const messageChif, char* const messageClair, const int cle)
{
    messageClair[0] = '\0';      // a implementer (commit #4)
}

