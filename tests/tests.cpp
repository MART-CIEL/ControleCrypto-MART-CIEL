#include <gtest/gtest.h>
#include "../fctChiffre.h"
#include <string>

using namespace std;

/*
TEST(ManualTest, ToujoursVrai) {
    ASSERT_TRUE(true) << "Les tests peuvent commencer !"; // Un test qui réussit toujours
}
*/

TEST(TestsCrypto, ChiffreCesarC) {
    char mesChifC[100];	
    ChiffreCesarC("ce message est secret", mesChifC, 3);
    EXPECT_STREQ(mesChifC, "fh phvvdjh hvw vhfuhw") << " ********** Le message chiffre n'est pas celui attendu, cle=3 !";
    ChiffreCesarC("ce message est secret", mesChifC, 19);
    EXPECT_STREQ(mesChifC, "vx fxlltzx xlm lxvkxm") << " ********** Le message chiffre n'est pas celui attendu cle=19 !";
}

TEST(TestsCrypto, DeChiffreCesarC) {
    char mesClairC[100];
    DechiffreCesarC("fh phvvdjh hvw vhfuhw", mesClairC, 3);
    EXPECT_STREQ(mesClairC, "ce message est secret") << " * *********Le message dechiffre n'est pas celui attendu, cle=3 !";
    DechiffreCesarC("vx fxlltzx xlm lxvkxm", mesClairC, 19);
    EXPECT_STREQ(mesClairC, "ce message est secret") << " ********** Le message dechiffre n'est pas celui attendu cle=19 !";
}

TEST(TestsCrypto, ChiffreCesarS) {
    string mesChifS;
    mesChifS = ChiffreCesarS("ce message est secret", 3);
    EXPECT_EQ(mesChifS, "fh phvvdjh hvw vhfuhw") << " ********** Le message chiffre n'est pas celui attendu, cle=3 !";
    mesChifS = ChiffreCesarS("ce message est secret", 19);
    EXPECT_EQ(mesChifS, "vx fxlltzx xlm lxvkxm") << " ********** Le message chiffre n'est pas celui attendu cle=19 !";
}

TEST(TestsCrypto, DeChiffreCesarS) {
    string mesClairS;
    mesClairS = DechiffreCesarS("fh phvvdjh hvw vhfuhw", 3);
    EXPECT_EQ(mesClairS, "ce message est secret") << " * *********Le message dechiffre n'est pas celui attendu, cle=3 !";
    mesClairS = DechiffreCesarS("vx fxlltzx xlm lxvkxm", 19);
    EXPECT_EQ(mesClairS, "ce message est secret") << " ********** Le message dechiffre n'est pas celui attendu cle=19 !";
}

TEST(TestsCrypto, MasqueJetable) {
    char mesChifC[100];
    char masqueC[] = { 12, -100, 23, -5, 88, -22, 0 };
    char resultat[] = { 95, -7, 116, -119, 61, -98,0 };
    MasqueJetable("Secret", masqueC, mesChifC);
    EXPECT_STREQ(mesChifC, resultat) << " ********** Le message chiffre n'est pas celui attendu !";
    MasqueJetable(mesChifC, masqueC, mesChifC);
    EXPECT_STREQ(mesChifC, "Secret") << " ********** Le message dechiffre n'est pas celui attendu !";
}

TEST(TestsCrypto, ChiffreVigenere) {
    char mesChifC[100];
    ChiffreVigenere("bonjour", mesChifC, "abc");
    EXPECT_STREQ(mesChifC, "cqqkqxs") << " ********** Le message chiffre n'est pas celui attendu !";
    ChiffreVigenere("ce message est secret", mesChifC, "serge");
    EXPECT_STREQ(mesChifC, "vj tjlxsnj jka ljuyjm") << " ********** Le message chiffre n'est pas celui attendu !";
}

TEST(TestsCrypto, DechiffreCode7) {
    char mesClairC[100];
    DechiffreCode7("0822454B05", mesClairC);
    EXPECT_STREQ(mesClairC, "ciel") << " ********** Le mot de passe n est pas celui attendu !";
    DechiffreCode7("08314D5D1A0E0A0516", mesClairC);
    EXPECT_STREQ(mesClairC, "password") << " ********** Le mot de passe n est pas celui attendu !";
}

TEST(ManualTest, ToujoursFaux) {

    EXPECT_TRUE(false) << "Les tests sont termines." << endl << "Changer ce dernier test pour valider le build "; // Un test qui réussit jamais pour voir les messages des tests
    FAIL() << " ";
}


int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    int result = RUN_ALL_TESTS();
    
    cout << "Tous les tests sont termines." << endl;

    return result;
}
