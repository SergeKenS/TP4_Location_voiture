/* Squelette pour classe générique ArbreAVL<T>.
 * Lab6 et Lab7 -- Arbres AVL
 * UQAM / Département d'informatique
 * INF3105 - Structures de données et algorithmes
 * http://ericbeaudry.uqam.ca/INF3105/lab7/
 *
 * Lab7 : il y a 4 blocs insérés dans le Lab7 par rapport au lab6
 * Adapté à partir du TP3
 *
 */
#if !defined(_ARBREAVL___H_)
#define _ARBREAVL___H_
#include <cassert>
#include <algorithm>
// ------ Début bloc 1 inséré pour Lab7 ------
#include "pile.h"
// ------ Fin bloc 1 inséré pour Lab7 ------

template <class T>
class ArbreAVL {
  public:
    ArbreAVL();
    ~ArbreAVL();

    // Lab6 / Tâche 2 - Fonctions de base
    bool vide() const;
    bool contient(const T&) const;
    void inserer(const T&);
    void vider();

    // Lab6 / Tâche 3
    void enlever(const T&);

    // Lab6 / Tâche 4
    ArbreAVL& operator = (const ArbreAVL&);
    ArbreAVL(const ArbreAVL&);

    // Fonctions pour certains tests ou diagnostique
    int compter() const;
    int hauteur() const;
    void afficher() const;

    // ------ Début bloc 2 inséré pour Lab7 ------
    // Annonce l'existance d'une classe Iterateur.
    // Cela est nécessaier, car la classe Iterateur doit être définie APRÈS la classe Noeud.
    class Iterateur;
    
    // Fonctions pour obtenir un itérateur (position dans l'arbre)    
    Iterateur debut() const;
    Iterateur fin() const;
    Iterateur rechercher(const T&) const;
    Iterateur rechercherEgalOuSuivant(const T&) const;
    Iterateur rechercherEgalOuPrecedent(const T&) const;

    // Accès aux éléments de l'arbre via un intérateur.
    const T& operator[](const Iterateur&) const;
    T& operator[](const Iterateur&);
    // ------ Fin bloc 2 inséré pour Lab7 ------

  private:
    struct Noeud{
        Noeud(const T&);
        T contenu;
        int equilibre;
        Noeud *gauche,
              *droite;
    };
    Noeud* racine;

    // Fonctions internes
    bool inserer(Noeud*&, const T&);
    bool enlever(Noeud*&, const T&);
    void rotationGaucheDroite(Noeud*&);
    void rotationDroiteGauche(Noeud*&);
    void vider(Noeud*&);
    Noeud* trouverMinimum(Noeud*);

    // Lab6 / Tâche 4
    void copier(const Noeud*, Noeud*&) const;

    // Fonctions internes pour certains tests
    int hauteur(const Noeud*) const;
    int compter(const Noeud*) const;
    void preparer_afficher(const Noeud* n, int profondeur, int& rang, T* elements, int* profondeurs) const;

    // Fonctions auxiliaires pour recherche
    Noeud* rechercherNoeud(const Noeud*, const T&) const;

  // ------ Début bloc 3 inséré pour Lab7 ------
  public:
    // Sera présenté à la semaine #7
    class Iterateur{
      public:
        Iterateur(const ArbreAVL& a);
        Iterateur(const Iterateur& a);
        Iterateur(const ArbreAVL& a, Noeud* c);

        operator bool() const;
        bool operator!() const;
        bool operator==(const Iterateur&) const;
        bool operator!=(const Iterateur&) const;
        
        const T& operator*() const;

        Iterateur& operator++();
        Iterateur operator++(int);
        Iterateur& operator = (const Iterateur&);
      private:
        const ArbreAVL& arbre_associe;
        Noeud* courant;
        Pile<Noeud*> chemin;
        
        void allerAuPlusPetit();
        
      friend class ArbreAVL;
    };
  // ------ Fin bloc 3 inséré pour Lab7 ------
};


//-----------------------------------------------------------------------------

template <class T>
ArbreAVL<T>::Noeud::Noeud(const T& c)
 : contenu(c), equilibre(0), gauche(nullptr), droite(nullptr)
{
}

template <class T>
ArbreAVL<T>::ArbreAVL() 
 : racine(nullptr)
{
}

template <class T>
ArbreAVL<T>::ArbreAVL(const ArbreAVL<T>& autre)
 : racine(nullptr)
{
    copier(autre.racine, racine);
}

template <class T>
ArbreAVL<T>::~ArbreAVL()
{
    vider(racine);
}

template <class T>
bool ArbreAVL<T>::contient(const T& element) const
{
    return rechercherNoeud(racine, element) != nullptr;
}

template <class T>
void ArbreAVL<T>::inserer(const T& element)
{
    inserer(racine, element);
}

template <class T>
bool ArbreAVL<T>::inserer(Noeud*& noeud, const T& element)
{
    if(noeud==nullptr)
    {
        noeud = new Noeud(element);
        return true;
    }
    if(element < noeud->contenu){
        if(inserer(noeud->gauche, element))
        {
            noeud->equilibre++;
            if(noeud->equilibre == 0)
                return false;
            if(noeud->equilibre == 1)
                return true;
            assert(noeud->equilibre==2);
            if(noeud->gauche->equilibre == -1)
                rotationDroiteGauche(noeud->gauche);
            rotationGaucheDroite(noeud);
        }
        return false;
    }
    else if(noeud->contenu < element){
        if(inserer(noeud->droite, element))
        {
            noeud->equilibre--;
            if(noeud->equilibre == 0)
                return false;
            if(noeud->equilibre == -1)
                return true;
            assert(noeud->equilibre==-2);
            if(noeud->droite->equilibre == 1)
                rotationGaucheDroite(noeud->droite);
            rotationDroiteGauche(noeud);
        }
        return false;
    }

    // element == noeud->contenu
    noeud->contenu = element;  // Mise à jour
    return false;
}

template <class T>
void ArbreAVL<T>::rotationGaucheDroite(Noeud*& racinesousarbre)
{
    // Rotation simple droite (ou rotation gauche-droite double)
    // Le nœud gauche devient la nouvelle racine
    Noeud* nouveauRacine = racinesousarbre->gauche;
    int equilibreNouveauRacine = nouveauRacine->equilibre;
    int equilibreAncienRacine = racinesousarbre->equilibre;
    
    // Calcul des nouveaux facteurs d'équilibre après rotation
    int hauteurGaucheNouveau;
    if(equilibreNouveauRacine > 0)
        hauteurGaucheNouveau = equilibreNouveauRacine;
    else
        hauteurGaucheNouveau = 0;
    int nouveauEquilibreAncien = -hauteurGaucheNouveau - 1 + equilibreAncienRacine;
    int nouveauEquilibreNouveau = equilibreNouveauRacine;
    if(nouveauEquilibreAncien < 0)
        nouveauEquilibreNouveau += nouveauEquilibreAncien;
    nouveauEquilibreNouveau -= 1;

    // Effectuer la rotation
    nouveauRacine->equilibre = nouveauEquilibreNouveau;
    racinesousarbre->equilibre = nouveauEquilibreAncien;
    racinesousarbre->gauche = nouveauRacine->droite;
    nouveauRacine->droite = racinesousarbre;
    racinesousarbre = nouveauRacine;
}

template <class T>
void ArbreAVL<T>::rotationDroiteGauche(Noeud*& racinesousarbre)
{
    // Rotation simple gauche (ou rotation droite-gauche double)
    // Le nœud droit devient la nouvelle racine
    Noeud* nouveauRacine = racinesousarbre->droite;
    int equilibreNouveauRacine = nouveauRacine->equilibre;
    int equilibreAncienRacine = racinesousarbre->equilibre;
    
    // Calcul des nouveaux facteurs d'équilibre après rotation
    int hauteurDroiteNouveau;
    if(equilibreNouveauRacine < 0)
        hauteurDroiteNouveau = equilibreNouveauRacine;
    else
        hauteurDroiteNouveau = 0;
    int nouveauEquilibreAncien = hauteurDroiteNouveau + 1 + equilibreAncienRacine;
    int nouveauEquilibreNouveau = equilibreNouveauRacine;
    if(nouveauEquilibreAncien > 0)
        nouveauEquilibreNouveau += nouveauEquilibreAncien;
    nouveauEquilibreNouveau += 1;

    // Effectuer la rotation
    nouveauRacine->equilibre = nouveauEquilibreNouveau;
    racinesousarbre->equilibre = nouveauEquilibreAncien;
    racinesousarbre->droite = nouveauRacine->gauche;
    nouveauRacine->gauche = racinesousarbre;
    racinesousarbre = nouveauRacine;
}

template <class T>
bool ArbreAVL<T>::vide() const
{
    return racine == nullptr;
}

template <class T>
void ArbreAVL<T>::vider(){
  vider(racine);
}

template <class T>
void ArbreAVL<T>::vider(Noeud*& noeud)
{
    if(noeud != nullptr)
    {
        vider(noeud->gauche);
        vider(noeud->droite);
        delete noeud;
        noeud = nullptr;
    }
}

template <class T>
void ArbreAVL<T>::copier(const Noeud* source, Noeud*& noeud) const
{
    if(source == nullptr)
    {
        noeud = nullptr;
        return;
    }
    noeud = new Noeud(source->contenu);
    noeud->equilibre = source->equilibre;
    copier(source->gauche, noeud->gauche);
    copier(source->droite, noeud->droite);
}

template <class T>
int  ArbreAVL<T>::hauteur() const{
    return hauteur(racine);
}

template <class T>
int  ArbreAVL<T>::compter() const{
    return compter(racine);
}

template <class T>
int  ArbreAVL<T>::hauteur(const Noeud* n) const{
    if(n==nullptr)
        return 0;
    return 1 + std::max(hauteur(n->gauche), hauteur(n->droite));
}

template <class T>
int ArbreAVL<T>::compter(const Noeud* n) const{
    if(n==nullptr)
        return 0;
    return compter(n->gauche) + compter(n->droite) + 1;
}

template <class T>
ArbreAVL<T>& ArbreAVL<T>::operator=(const ArbreAVL& autre) {
    if(this==&autre)
        return *this;
    vider();
    copier(autre.racine, racine);
    return *this;
}

template <class T>
typename ArbreAVL<T>::Noeud* ArbreAVL<T>::rechercherNoeud(const Noeud* n, const T& e) const
{
    if(n == nullptr)
        return nullptr;
    if(e < n->contenu)
        return rechercherNoeud(n->gauche, e);
    if(n->contenu < e)
        return rechercherNoeud(n->droite, e);
    return const_cast<Noeud*>(n); // Élément trouvé
}

// ------ Optionnel Lab 6 -----
template <class T>
void ArbreAVL<T>::enlever(const T& element)
{
    enlever(racine, element);
}

template <class T>
bool ArbreAVL<T>::enlever(Noeud*& noeud, const T& element)
{
    if(noeud == nullptr)
    {
        // Élément non trouvé
        return false;
    }
    
    bool hauteurDiminuee = false;
    
    if(element < noeud->contenu)
    {
        // Chercher dans le sous-arbre gauche
        hauteurDiminuee = enlever(noeud->gauche, element);
        if(hauteurDiminuee)
        {
            noeud->equilibre--;
            if(noeud->equilibre == -1)
                return false; // Hauteur inchangée
            if(noeud->equilibre == 0)
                return true; // Hauteur diminuée
            // noeud->equilibre == -2, besoin de rééquilibrage
            if(noeud->droite->equilibre == 1)
                rotationGaucheDroite(noeud->droite);
            rotationDroiteGauche(noeud);
            return noeud->equilibre != 0;
        }
        return false;
    }
    else if(noeud->contenu < element)
    {
        // Chercher dans le sous-arbre droit
        hauteurDiminuee = enlever(noeud->droite, element);
        if(hauteurDiminuee)
        {
            noeud->equilibre++;
            if(noeud->equilibre == 1)
                return false; // Hauteur inchangée
            if(noeud->equilibre == 0)
                return true; // Hauteur diminuée
            // noeud->equilibre == 2, besoin de rééquilibrage
            if(noeud->gauche->equilibre == -1)
                rotationDroiteGauche(noeud->gauche);
            rotationGaucheDroite(noeud);
            return noeud->equilibre != 0;
        }
        return false;
    }
    else
    {
        // Élément trouvé, le supprimer
        if(noeud->gauche == nullptr && noeud->droite == nullptr)
        {
            // Cas 1 : Feuille
            delete noeud;
            noeud = nullptr;
            return true; // Hauteur diminuée
        }
        else if(noeud->gauche == nullptr)
        {
            // Cas 2 : Un seul enfant (droit)
            Noeud* temp = noeud;
            noeud = noeud->droite;
            delete temp;
            return true; // Hauteur diminuée
        }
        else if(noeud->droite == nullptr)
        {
            // Cas 2 : Un seul enfant (gauche)
            Noeud* temp = noeud;
            noeud = noeud->gauche;
            delete temp;
            return true; // Hauteur diminuée
        }
        else
        {
            // Cas 3 : Deux enfants
            // Trouver le successeur (minimum du sous-arbre droit)
            Noeud* successeur = trouverMinimum(noeud->droite);
            // Remplacer le contenu
            noeud->contenu = successeur->contenu;
            // Supprimer le successeur
            hauteurDiminuee = enlever(noeud->droite, successeur->contenu);
            if(hauteurDiminuee)
            {
                noeud->equilibre++;
                if(noeud->equilibre == 1)
                    return false;
                if(noeud->equilibre == 0)
                    return true;
                // noeud->equilibre == 2, besoin de rééquilibrage
                if(noeud->gauche->equilibre == -1)
                    rotationDroiteGauche(noeud->gauche);
                rotationGaucheDroite(noeud);
                return noeud->equilibre != 0;
            }
            return false;
        }
    }
}

template <class T>
typename ArbreAVL<T>::Noeud* ArbreAVL<T>::trouverMinimum(Noeud* n)
{
    if(n == nullptr)
        return nullptr;
    while(n->gauche != nullptr)
        n = n->gauche;
    return n;
}

//-----------------------------

// Code fourni pour afficher l'arbre.
// L'opérateur ostream& << const T&  doit être défini.
#include <iostream>
template <class T>
void ArbreAVL<T>::afficher() const{
    std::cout << "Contenu de l'arbre AVL (";
    int n = compter();
    std::cout << n << " noeuds) :\n";
    T* elements = new T[n];
    int* profondeurs = new int[n];
    n=0;
    preparer_afficher(racine, 0, n, elements, profondeurs);
    for(int p=0;;p++){
        bool derniereprofondeur = true;
        for(int i=0;i<n;i++){
            if(profondeurs[i]==p){
                std::cout << elements[i];
                derniereprofondeur = false;
            }
            std::cout << '\t';
        }
        std::cout << '\n';
        if(derniereprofondeur) break;
    }
    delete[] elements;
    delete[] profondeurs;
    std::cout << "--------------" << std::endl;
}

template <class T>
void ArbreAVL<T>::preparer_afficher(const Noeud* n, int profondeur, int& rang, T* elements, int* profondeurs) const{
    if(n==nullptr) return;
    preparer_afficher(n->gauche, profondeur+1, rang, elements, profondeurs);
    elements[rang] = n->contenu;
    profondeurs[rang] = profondeur;
    rang++;
    preparer_afficher(n->droite, profondeur+1, rang, elements, profondeurs);
}


// ------ Début bloc 4 inséré pour Lab7 ------
template <class T>
typename ArbreAVL<T>::Iterateur ArbreAVL<T>::debut() const
{
    Iterateur iter(*this);
    iter.allerAuPlusPetit();
    return iter;
}

template <class T>
typename ArbreAVL<T>::Iterateur ArbreAVL<T>::fin() const
{
    return Iterateur(*this);
}

template <class T>
typename ArbreAVL<T>::Iterateur ArbreAVL<T>::rechercher(const T& e) const
{
    Noeud* n = rechercherNoeud(racine, e);
    if(n != nullptr)
        return Iterateur(*this, n);
    return fin();
}

template <class T>
typename ArbreAVL<T>::Iterateur ArbreAVL<T>::rechercherEgalOuSuivant(const T& e) const
{
    Iterateur iter(*this);
    Noeud* n = racine;
    Noeud* meilleur = nullptr;
    
    while(n != nullptr)
    {
        if(e < n->contenu)
        {
            meilleur = n;
            n = n->gauche;
        }
        else if(n->contenu < e)
        {
            n = n->droite;
        }
        else
        {
            // Élément égal trouvé
            return Iterateur(*this, n);
        }
    }
    
    if(meilleur != nullptr)
        return Iterateur(*this, meilleur);
    return fin();
}

template <class T>
typename ArbreAVL<T>::Iterateur ArbreAVL<T>::rechercherEgalOuPrecedent(const T& e) const
{
    Iterateur iter(*this);
    Noeud* n = racine;
    Noeud* meilleur = nullptr;
    
    while(n != nullptr)
    {
        if(n->contenu < e)
        {
            meilleur = n;
            n = n->droite;
        }
        else if(e < n->contenu)
        {
            n = n->gauche;
        }
        else
        {
            // Élément égal trouvé
            return Iterateur(*this, n);
        }
    }
    
    if(meilleur != nullptr)
        return Iterateur(*this, meilleur);
    return fin();
}

template <class T>
const T& ArbreAVL<T>::operator[](const Iterateur& iterateur) const
{
    assert(&iterateur.arbre_associe == this);
    assert(iterateur.courant);
    return iterateur.courant->contenu;
}

template <class T>
T& ArbreAVL<T>::operator[](const Iterateur& iterateur)
{
    assert(&iterateur.arbre_associe == this);
    assert(iterateur.courant);
    return iterateur.courant->contenu;
}


//-----------------------
template <class T>
ArbreAVL<T>::Iterateur::Iterateur(const ArbreAVL& a)
 : arbre_associe(a), courant(nullptr)
{
}

template <class T>
ArbreAVL<T>::Iterateur::Iterateur(const ArbreAVL<T>& a, Noeud* c)
 : arbre_associe(a), courant(c)
{
    // Construire le chemin depuis la racine jusqu'à c
    Noeud* n = a.racine;
    while(n != nullptr && n != c)
    {
        chemin.empiler(n);
        if(c->contenu < n->contenu)
            n = n->gauche;
        else
            n = n->droite;
    }
}

template <class T>
ArbreAVL<T>::Iterateur::Iterateur(const ArbreAVL<T>::Iterateur& a)
: arbre_associe(a.arbre_associe)
{
    courant = a.courant;
    chemin = a.chemin;
}

template <class T>
void ArbreAVL<T>::Iterateur::allerAuPlusPetit()
{
    courant = arbre_associe.racine;
    if(courant == nullptr)
        return;
    
    // Vider la pile
    while(!chemin.vide())
        chemin.depiler();
    
    // Aller au plus petit élément (le plus à gauche)
    while(courant->gauche != nullptr)
    {
        chemin.empiler(courant);
        courant = courant->gauche;
    }
}

// Pré-incrément
template <class T>
typename ArbreAVL<T>::Iterateur& ArbreAVL<T>::Iterateur::operator++()
{
    if(courant == nullptr)
        return *this;
    
    // Si on a un fils droit, aller au plus petit du sous-arbre droit
    if(courant->droite != nullptr)
    {
        chemin.empiler(courant);
        courant = courant->droite;
        while(courant->gauche != nullptr)
        {
            chemin.empiler(courant);
            courant = courant->gauche;
        }
    }
    else
    {
        // Remonter jusqu'à trouver un nœud dont on vient de la gauche
        Noeud* parent = nullptr;
        while(!chemin.vide())
        {
            parent = chemin.depiler();
            if(parent->gauche == courant)
            {
                courant = parent;
                return *this;
            }
            courant = parent;
        }
        // On a fini le parcours
        courant = nullptr;
    }
    return *this;
}

// Post-incrément
template <class T>
typename ArbreAVL<T>::Iterateur ArbreAVL<T>::Iterateur::operator++(int)
{
    Iterateur copie(*this);
    operator++();
    return copie;
}

template <class T>
ArbreAVL<T>::Iterateur::operator bool() const
{
    return courant!=nullptr;
}

template <class T>
bool ArbreAVL<T>::Iterateur::operator!() const{
    return courant==nullptr;
}

template <class T>
bool ArbreAVL<T>::Iterateur::operator==(const Iterateur& o) const{
    assert(&arbre_associe==&o.arbre_associe);
    return courant==o.courant;
}

template <class T>
bool ArbreAVL<T>::Iterateur::operator!=(const Iterateur& o) const{
    assert(&arbre_associe==&o.arbre_associe);
    return courant!=o.courant;
}

template <class T>
const T& ArbreAVL<T>::Iterateur::operator *() const
{
    assert(courant!=nullptr);
    return courant->contenu;
}

template <class T>
typename ArbreAVL<T>::Iterateur& ArbreAVL<T>::Iterateur::operator = (const Iterateur& autre){
    assert(&arbre_associe==&autre.arbre_associe);
    courant = autre.courant;
    chemin = autre.chemin;
    return *this;
}
// ------ Fin bloc 4 inséré pour Lab7 ------

#endif
