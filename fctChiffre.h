/// @file fctChiffre.h 
/// @brief STS CIEL Branly Module Cyber sur la cryptographie
/// @details Pour GitHub ClasseRoom
/// @author SD
/// @version 0.2 - Visual Studio 2022
/// @date 30/10/2026

#pragma once
#include <string>
#define MAX 200	// Taille des tableaux de char

/// @brief Chiffrement avec le chiffre de César (lettres en minuscules et espace uniquement)
/// @param[in] messageClair Message en clair
/// @param[out] messageChif Message chiffré
/// @param[in] cle 
void ChiffreCesarC(const char* const messageClair, char* const messageChif, const int cle);

/// @brief Déchiffrement avec le chiffre de Cesar (lettres en minuscules et espace uniquement)
/// @param[in] messageChif Message chiffré
/// @param[out] messageClair Message en clair
/// @param[in] cle 
void DechiffreCesarC(const char* const messageChif, char* const messageClair, const int cle);

/// @brief Chiffrement avec le chiffre de César (lettres en minuscules et espace uniquement)
/// @param[in] messageClair Message en clair
/// @param[in] cle Clé de décalage
/// @return Message chiffré
std::string ChiffreCesarS(std::string messageClair, int cle);

/// @brief Déchiffrement avec le chiffre de César
/// @param[in] messageChif Message chiffré
/// @param[in] cle Clé de décalage
/// @return message en clair
std::string DechiffreCesarS(std::string messageChif, int cle);

/// @brief Décryptage par force brute du code César
/// @param[in] message Message chiffré
void ForceBruteC(const char* const message);

/// @brief Décryptage par analyse fréquentielle du code Cesar
/// @param[in] messageChif Message Chiffré
void AnalyseFreqC(const char* const messageChif);

/// @brief Cryptoanalyse par force brut du chiffre de César 
/// @param[in] message Message chiffré
void ForceBruteS(const std::string message);

/// @brief Cryptoanalyse par analyse fréquentielle du chiffre de César 
/// @param messageChif Message chiffré
void AnalyseFreqS(const std::string messageChif);

/// @brief Chiffrage et déchifffrage symétrique
/// @param[in] messageIn Message en clair
/// @param[in] masque Masque
/// @param[out] messageOut Message chiffré
void MasqueJetable(const char* const messageIn, const char* const masque, char* const messageOut);

/// @brief Chiffrement Vigenère (lettres en minuscules et espace uniquement)
/// @param[in] messageClair Message en clair
/// @param[out] messageChif Message chiffré
/// @param[in] cle (un mot en minuscule)
void ChiffreVigenere(const char* const messageClair, char* const messageChif, const char* const cle);

/// @brief Dechiffrement Vigenère (lettres en minuscules et espace uniquement)
/// @param[in] messageChif  Message chiffré
/// @param[out] messageClair Message en clair
/// @param[in] cle (un mot en minuscule)
void DechiffreVigenere(const char* const messageChif, char* const messageClair , const char* const cle);

/// @brief Dechiffrement code7 CISCO
/// @param[in] mdpChifH Mot de passe saisi en hexadécimal (chaine de caractères)  
/// @param[out] mdpClair Mot de passe en clair
void DechiffreCode7(const char* const mdpChifH, char* const mdpClair);

/////////////////////////////////////

/// @brief Affiche en hexadécimal les valeurs de chaque octet d'un tableau
/// details Les nombres seront affichés toujours avec 2 chiffres et avec un espace entre octet.
/// @param[in] tabChar Tableau d'octets à afficher
void AfficherTabCharEnHexa(const char* const tabChar);


/// @brief Remplie un tableau d'octets avec des valeurs correspondant respectivement à des couples de caractères exprimant un nombre en hexadécimal, contenus dans un autre tableau
/// @details La taille du tableau de sortie est la motié du premier
/// @example  tabH = "0fa532" --> tabO = [0x0f,0xa5,0x32]
/// @param[in] tabH tableau des caractères chiffres en hexadécimale
/// @param[in] vb Diviseur
/// @param[out] tabO tableau des octets
/// @return void
void ConvertirHexChar(const char* const tabH, char* const tabO);
