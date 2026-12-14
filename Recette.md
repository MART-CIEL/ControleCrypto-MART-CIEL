# Recette et reponses du TP cryptologie

> Nom : MARTINEZ Tristan  - Date : 14/12/2026

## 6.2 Chiffrement de "ciel" avec la cle 22

| Message en clair      | c  | i | e | l  |
|-----------------------|----|---|---|----|
| Codage 0-25           | 2  | 8 | 4 | 11 |
| Decalage et modulo 26 | 24 | 4 | 0 | 7  |
| Message chiffre       | Y  | E | A | H  |

(2+22 = 24 ; 8+22 = 30 -> 30-26 = 4 ; 4+22 = 26 -> 0 ; 11+22 = 33 -> 7)

## 6.3 Fiche de test fonctionnel : code de Cesar

| Action | Parametres d'entree | Resultat attendu | Resultat obtenu | C/NC |
|--------|---------------------|------------------|-----------------|------|
| L'utilisateur entre la cle | 22 | X | cle 22 acceptee | C |
| L'utilisateur choisit chiffrer / dechiffrer | Chiffrer (1) | X | mode chiffrement | C |
| L'utilisateur entre le message et obtient le message chiffre | ciel | yeah (YEAH) | yeah | C |
| L'utilisateur choisit chiffrer / dechiffrer | Dechiffrer (2) | X | mode dechiffrement | C |
| L'utilisateur entre le message chiffre et obtient le message en clair | Yeah | ciel | ciel | C |

Test complementaire avec espaces : cle 3, "bonjour tout le monde" -> "erqmrxu wrxw oh prqgh" (espaces conserves).

**Conclusion du test (6.3)** : le programme chiffre "ciel" en "yeah" et dechiffre "Yeah" en "ciel" avec la cle 22.
Les resultats obtenus sont conformes aux resultats attendus (calcul a la main du 6.2) ; les espaces sont
conserves et le resultat est toujours en minuscules. Le test est conforme.

## 7.2 Fiche de test fonctionnel : cryptanalyse

Force brute

| Action | Parametres d'entree | Resultat attendu | Resultat obtenu | C/NC |
|--------|---------------------|------------------|-----------------|------|
| L'utilisateur entre le message chiffre | yeah | Les messages pour toutes les cles | 25 lignes "cle k : ...", la cle 22 donne "ciel" | C |

Analyse frequentielle

| Action | Parametres d'entree | Resultat attendu | Resultat obtenu | C/NC |
|--------|---------------------|------------------|-----------------|------|
| L'utilisateur entre le message chiffre | Texte de l'annexe 12.2 chiffre avec la cle 7 | Frequence et cle pour chaque lettre | Tableau des 26 lettres ; la lettre la plus frequente est "l" (19,08 %) -> cle 7 | C |

**Conclusion du test (7.3)** : la force brute retrouve toujours le message (seulement 25 cles possibles).
L'analyse frequentielle retrouve la cle sur un texte long ; elle est peu fiable sur un message court
(trop peu de lettres pour que "e" domine).

## 8 Masque jetable

XOR = addition sans retenue en base 2 :

    Message en clair : 0110 0111
    Cle (masque)     : 1010 1100
    Message chiffre  : 1100 1011

| a | b | a XOR b |
|---|---|---------|
| 0 | 0 | 0 |
| 0 | 1 | 1 |
| 1 | 0 | 1 |
| 1 | 1 | 0 |

Algorithme de chiffrage : pour chaque octet i, chiffre[i] = clair[i] XOR masque[i].

Le dechiffrage est la meme operation (A XOR B XOR B = A) :

| Message clair | Masque | Message chiffre | Masque | Message clair ? |
|---|---|---|---|---|
| 0 | 0 | 0 | 0 | 0 |
| 0 | 1 | 1 | 1 | 0 |
| 1 | 0 | 1 | 0 | 1 |
| 1 | 1 | 0 | 1 | 1 |

Boucle de saisie du masque (cf. Crypto.cpp) :

    cin >> hex >> valOctet;
    masqueC[numLet] = (char)valOctet;

Fiche de test fonctionnel :

| Action | Parametres d'entree | Resultat attendu | Resultat obtenu | C/NC |
|--------|---------------------|------------------|-----------------|------|
| L'utilisateur entre un message en clair et un masque | ok ; f1 2a | 9e 41 | 9e 41 | C |
| L'utilisateur entre le message chiffre et le masque precedent | 9e 41 ; f1 2a | ok | ok | C |

(0x6f XOR 0xf1 = 0x9e ; 0x6b XOR 0x2a = 0x41)

## 9 Vigenere

Algorithme : pour chaque lettre du message, decalage = rang de la lettre de la cle + 1 (a=1, b=2, c=3...),
la cle est reappliquee en boucle. Exemple : "bonjour" avec la cle "abc" -> "cqqkqxs".

