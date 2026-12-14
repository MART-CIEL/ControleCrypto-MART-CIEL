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

