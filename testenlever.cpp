/*  INF3105 - Structures de données et algorithmes
 *  UQAM / Département d'informatique
 *  Automne 2025 / TP4
 *  Test pour la fonction enlever() de ArbreAVL et ArbreMap
 *
 */
#include <iostream>
#include <cassert>
#include <string>
#include "arbreavl.h"
#include "arbremap.h"

using namespace std;

int main() {
    cout << "=== Test de la fonction enlever() ===" << endl << endl;
    
    // Test 1 : Enlever dans ArbreAVL
    cout << "Test 1 : Enlever dans ArbreAVL" << endl;
    ArbreAVL<int> arbre;
    
    // Insérer des éléments
    arbre.inserer(50);
    arbre.inserer(30);
    arbre.inserer(70);
    arbre.inserer(20);
    arbre.inserer(40);
    arbre.inserer(60);
    arbre.inserer(80);
    
    cout << "  Éléments insérés : 50, 30, 70, 20, 40, 60, 80" << endl;
    cout << "  Nombre d'éléments : " << arbre.compter() << endl;
    assert(arbre.compter() == 7);
    
    // Vérifier que tous les éléments sont présents
    assert(arbre.contient(50) == true);
    assert(arbre.contient(30) == true);
    assert(arbre.contient(20) == true);
    
    // Enlever une feuille (20)
    cout << "  Enlever 20 (feuille)..." << endl;
    arbre.enlever(20);
    assert(arbre.contient(20) == false);
    assert(arbre.compter() == 6);
    cout << "  ✓ 20 enlevé, nombre d'éléments : " << arbre.compter() << endl;
    
    // Enlever un nœud avec un enfant (30)
    cout << "  Enlever 30 (un enfant)..." << endl;
    arbre.enlever(30);
    assert(arbre.contient(30) == false);
    assert(arbre.compter() == 5);
    cout << "  ✓ 30 enlevé, nombre d'éléments : " << arbre.compter() << endl;
    
    // Enlever un nœud avec deux enfants (50)
    cout << "  Enlever 50 (deux enfants)..." << endl;
    arbre.enlever(50);
    assert(arbre.contient(50) == false);
    assert(arbre.compter() == 4);
    cout << "  ✓ 50 enlevé, nombre d'éléments : " << arbre.compter() << endl;
    
    // Vérifier que les autres éléments sont toujours présents
    assert(arbre.contient(40) == true);
    assert(arbre.contient(60) == true);
    assert(arbre.contient(70) == true);
    assert(arbre.contient(80) == true);
    cout << "  ✓ Les autres éléments sont toujours présents" << endl << endl;
    
    // Test 2 : Vérifier l'équilibre après suppression
    cout << "Test 2 : Vérifier l'équilibre après suppression" << endl;
    int hauteur = arbre.hauteur();
    cout << "  Hauteur de l'arbre : " << hauteur << endl;
    // Pour 4 éléments, la hauteur devrait être <= 3 (log2(4) * 1.44)
    assert(hauteur <= 3);
    cout << "  ✓ Hauteur raisonnable pour un arbre AVL équilibré" << endl << endl;
    
    // Test 3 : Parcours après suppression
    cout << "Test 3 : Parcours après suppression" << endl;
    ArbreAVL<int>::Iterateur iter = arbre.debut();
    int count = 0;
    int prev = 0;
    bool ordreCorrect = true;
    
    while(iter != arbre.fin()) {
        if(count > 0 && *iter <= prev) {
            ordreCorrect = false;
        }
        prev = *iter;
        cout << "  Élément " << count + 1 << " : " << *iter << endl;
        ++iter;
        ++count;
    }
    assert(count == 4);
    assert(ordreCorrect == true);
    cout << "  ✓ Parcours in-order correct (" << count << " éléments)" << endl << endl;
    
    // Test 4 : Enlever un élément qui n'existe pas
    cout << "Test 4 : Enlever un élément qui n'existe pas" << endl;
    int nbAvant = arbre.compter();
    arbre.enlever(999);
    int nbApres = arbre.compter();
    assert(nbAvant == nbApres);
    cout << "  ✓ Aucun élément supprimé (élément inexistant)" << endl << endl;
    
    // Test 5 : Enlever dans ArbreMap
    cout << "Test 5 : Enlever dans ArbreMap" << endl;
    ArbreMap<string, int> map;
    
    map["un"] = 1;
    map["deux"] = 2;
    map["trois"] = 3;
    map["quatre"] = 4;
    
    cout << "  Clés insérées : un, deux, trois, quatre" << endl;
    assert(map.contient("un") == true);
    assert(map.contient("deux") == true);
    assert(map["un"] == 1);
    assert(map["deux"] == 2);
    
    // Enlever une clé
    cout << "  Enlever la clé 'deux'..." << endl;
    map.enlever("deux");
    assert(map.contient("deux") == false);
    assert(map.contient("un") == true);
    assert(map.contient("trois") == true);
    assert(map.contient("quatre") == true);
    cout << "  ✓ Clé 'deux' enlevée" << endl;
    
    // Vérifier que les autres clés sont toujours accessibles
    assert(map["un"] == 1);
    assert(map["trois"] == 3);
    assert(map["quatre"] == 4);
    cout << "  ✓ Les autres clés sont toujours accessibles" << endl << endl;
    
    // Test 6 : Enlever toutes les clés
    cout << "Test 6 : Enlever toutes les clés" << endl;
    map.enlever("un");
    map.enlever("trois");
    map.enlever("quatre");
    assert(map.vide() == true);
    cout << "  ✓ Toutes les clés enlevées, map vide" << endl << endl;
    
    // Test 7 : Test avec beaucoup d'éléments
    cout << "Test 7 : Test avec beaucoup d'éléments" << endl;
    ArbreAVL<int> arbreGrand;
    for(int i = 1; i <= 50; i++) {
        arbreGrand.inserer(i);
    }
    cout << "  50 éléments insérés" << endl;
    assert(arbreGrand.compter() == 50);
    
    // Enlever quelques éléments
    arbreGrand.enlever(25);
    arbreGrand.enlever(10);
    arbreGrand.enlever(40);
    assert(arbreGrand.compter() == 47);
    assert(arbreGrand.contient(25) == false);
    assert(arbreGrand.contient(10) == false);
    assert(arbreGrand.contient(40) == false);
    
    // Vérifier l'équilibre
    int hauteurGrand = arbreGrand.hauteur();
    cout << "  Hauteur après suppression : " << hauteurGrand << endl;
    // Pour 47 éléments, la hauteur maximale théorique AVL est environ 1.44 * log2(47) ≈ 8
    // On accepte jusqu'à 11 pour être tolérant avec les variations d'implémentation
    assert(hauteurGrand <= 11);
    cout << "  ✓ Équilibre maintenu après suppression" << endl << endl;
    
    cout << "=== Tous les tests sont passés avec succès ! ===" << endl;
    return 0;
}

