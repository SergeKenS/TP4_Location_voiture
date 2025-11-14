/*  INF3105 - Structures de données et algorithmes
 *  UQAM / Département d'informatique
 *  Automne 2025 / TP4
 *  Test pour ArbreAVL
 *
 */
#include <iostream>
#include <cassert>
#include "arbreavl.h"
#include "pile.h"

using namespace std;

int main() {
    cout << "=== Test de la classe ArbreAVL ===" << endl << endl;
    
    // Test 1 : Création et vérification d'un arbre vide
    cout << "Test 1 : Arbre vide" << endl;
    ArbreAVL<int> arbre1;
    assert(arbre1.vide() == true);
    assert(arbre1.compter() == 0);
    assert(arbre1.hauteur() == 0);
    cout << "✓ Arbre vide créé correctement" << endl << endl;
    
    // Test 2 : Insertion d'éléments
    cout << "Test 2 : Insertion d'éléments" << endl;
    arbre1.inserer(50);
    arbre1.inserer(30);
    arbre1.inserer(70);
    arbre1.inserer(20);
    arbre1.inserer(40);
    arbre1.inserer(60);
    arbre1.inserer(80);
    
    assert(arbre1.vide() == false);
    assert(arbre1.compter() == 7);
    cout << "✓ " << arbre1.compter() << " éléments insérés" << endl;
    cout << "  Hauteur de l'arbre : " << arbre1.hauteur() << endl << endl;
    
    // Test 3 : Vérification de présence
    cout << "Test 3 : Vérification de présence" << endl;
    assert(arbre1.contient(50) == true);
    assert(arbre1.contient(30) == true);
    assert(arbre1.contient(70) == true);
    assert(arbre1.contient(20) == true);
    assert(arbre1.contient(40) == true);
    assert(arbre1.contient(60) == true);
    assert(arbre1.contient(80) == true);
    assert(arbre1.contient(99) == false);
    assert(arbre1.contient(10) == false);
    cout << "✓ Tous les éléments présents sont trouvés" << endl;
    cout << "✓ Les éléments absents ne sont pas trouvés" << endl << endl;
    
    // Test 4 : Parcours avec itérateur (début à fin)
    cout << "Test 4 : Parcours avec itérateur" << endl;
    ArbreAVL<int>::Iterateur iter = arbre1.debut();
    int compteur = 0;
    int valeurs[] = {20, 30, 40, 50, 60, 70, 80};
    int i = 0;
    
    while(iter != arbre1.fin()) {
        assert(*iter == valeurs[i]);
        cout << "  Élément " << compteur + 1 << " : " << *iter << endl;
        ++iter;
        ++compteur;
        ++i;
    }
    assert(compteur == 7);
    cout << "✓ Parcours in-order correct (" << compteur << " éléments)" << endl << endl;
    
    // Test 5 : Recherche avec itérateur
    cout << "Test 5 : Recherche avec itérateur" << endl;
    ArbreAVL<int>::Iterateur iter50 = arbre1.rechercher(50);
    assert(iter50 != arbre1.fin());
    assert(*iter50 == 50);
    cout << "✓ Élément 50 trouvé : " << *iter50 << endl;
    
    ArbreAVL<int>::Iterateur iter99 = arbre1.rechercher(99);
    assert(iter99 == arbre1.fin());
    cout << "✓ Élément 99 non trouvé (itérateur à fin)" << endl << endl;
    
    // Test 6 : Recherche égal ou suivant
    cout << "Test 6 : Recherche égal ou suivant" << endl;
    ArbreAVL<int>::Iterateur iter45 = arbre1.rechercherEgalOuSuivant(45);
    assert(iter45 != arbre1.fin());
    assert(*iter45 == 50); // 50 est le suivant de 45
    cout << "✓ Élément >= 45 trouvé : " << *iter45 << endl;
    
    ArbreAVL<int>::Iterateur iter25 = arbre1.rechercherEgalOuSuivant(25);
    assert(iter25 != arbre1.fin());
    assert(*iter25 == 30); // 30 est le suivant de 25
    cout << "✓ Élément >= 25 trouvé : " << *iter25 << endl;
    
    ArbreAVL<int>::Iterateur iter100 = arbre1.rechercherEgalOuSuivant(100);
    assert(iter100 == arbre1.fin()); // Aucun élément >= 100
    cout << "✓ Aucun élément >= 100 (itérateur à fin)" << endl << endl;
    
    // Test 7 : Recherche égal ou précédent
    cout << "Test 7 : Recherche égal ou précédent" << endl;
    ArbreAVL<int>::Iterateur iter55 = arbre1.rechercherEgalOuPrecedent(55);
    assert(iter55 != arbre1.fin());
    assert(*iter55 == 50); // 50 est le précédent de 55
    cout << "✓ Élément <= 55 trouvé : " << *iter55 << endl;
    
    ArbreAVL<int>::Iterateur iter35 = arbre1.rechercherEgalOuPrecedent(35);
    assert(iter35 != arbre1.fin());
    assert(*iter35 == 30); // 30 est le précédent de 35
    cout << "✓ Élément <= 35 trouvé : " << *iter35 << endl;
    
    ArbreAVL<int>::Iterateur iter10 = arbre1.rechercherEgalOuPrecedent(10);
    assert(iter10 == arbre1.fin()); // Aucun élément <= 10
    cout << "✓ Aucun élément <= 10 (itérateur à fin)" << endl << endl;
    
    // Test 8 : Copie d'arbre
    cout << "Test 8 : Copie d'arbre" << endl;
    ArbreAVL<int> arbre2 = arbre1;
    assert(arbre2.compter() == arbre1.compter());
    assert(arbre2.contient(50) == true);
    assert(arbre2.contient(30) == true);
    
    // Modifier l'arbre original ne doit pas affecter la copie
    arbre1.inserer(90);
    assert(arbre1.compter() == 8);
    assert(arbre2.compter() == 7); // La copie ne doit pas être modifiée
    cout << "✓ Copie créée correctement" << endl;
    cout << "✓ Modification de l'original n'affecte pas la copie" << endl << endl;
    
    // Test 9 : Opérateur d'assignation
    cout << "Test 9 : Opérateur d'assignation" << endl;
    ArbreAVL<int> arbre3;
    arbre3 = arbre1;
    assert(arbre3.compter() == arbre1.compter());
    assert(arbre3.contient(90) == true);
    cout << "✓ Assignation réussie" << endl << endl;
    
    // Test 10 : Vider l'arbre
    cout << "Test 10 : Vider l'arbre" << endl;
    arbre3.vider();
    assert(arbre3.vide() == true);
    assert(arbre3.compter() == 0);
    cout << "✓ Arbre vidé correctement" << endl << endl;
    
    // Test 11 : Test avec beaucoup d'éléments (test de l'équilibre AVL)
    cout << "Test 11 : Insertion de nombreux éléments (test équilibre AVL)" << endl;
    ArbreAVL<int> arbre4;
    for(int i = 1; i <= 100; i++) {
        arbre4.inserer(i);
    }
    assert(arbre4.compter() == 100);
    int hauteurMax = arbre4.hauteur();
    cout << "✓ 100 éléments insérés" << endl;
    cout << "  Hauteur : " << hauteurMax << endl;
    // Pour un arbre AVL avec 100 éléments, la hauteur devrait être <= log2(100) * 1.44 ≈ 10
    assert(hauteurMax <= 10);
    cout << "✓ Hauteur raisonnable pour un arbre AVL équilibré" << endl << endl;
    
    // Test 12 : Parcours complet avec itérateur
    cout << "Test 12 : Parcours complet de 100 éléments" << endl;
    ArbreAVL<int>::Iterateur iterParcours = arbre4.debut();
    int prev = 0;
    int count = 0;
    while(iterParcours != arbre4.fin()) {
        assert(*iterParcours > prev); // Vérifie l'ordre croissant
        prev = *iterParcours;
        ++iterParcours;
        ++count;
    }
    assert(count == 100);
    cout << "✓ Parcours in-order correct de tous les éléments" << endl << endl;
    
    cout << "=== Tous les tests sont passés avec succès ! ===" << endl;
    return 0;
}

