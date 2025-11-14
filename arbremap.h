/* Squelette pour classe générique ArbreMap<K, V>.
 * Lab8 -- Dictionnaires et Arbres binaires de recherche
 * UQAM / Département d'informatique
 * INF3105 - Structures de données et algorithmes
 * http://ericbeaudry.uqam.ca/INF3105/lab8/
 *
 */
#if !defined(__ARBREMAP_H__)
#define __ARBREMAP_H__
#include "arbreavl.h"

template <class K, class V>
class ArbreMap {

  public:
    bool contient(const K&) const;

    void enlever(const K&);
    void vider();
    bool vide() const;

    const V& operator[] (const K&) const;
    V& operator[] (const K&);

  private:
    // Structure pour stocker une paire clé-valeur
    struct Entree {
        K cle;
        V valeur;
        
        Entree(const K& c, const V& v) : cle(c), valeur(v) {}
        
        // Comparaison basée uniquement sur la clé
        bool operator <(const Entree& autre) const {
            return cle < autre.cle;
        }
    };
    
    // Arbre AVL qui stocke les entrées (triées par clé)
    ArbreAVL<Entree> entrees;
};

template <class K, class V>
void ArbreMap<K,V>::vider(){
    entrees.vider();
}

template <class K, class V>
bool ArbreMap<K,V>::vide() const{
    return entrees.vide();
}

template <class K, class V>
void ArbreMap<K,V>::enlever(const K& c)
{
    // Créer une entrée temporaire avec la clé pour chercher dans l'arbre
    Entree entreeTemp(c, V());
    entrees.enlever(entreeTemp);
}

template <class K, class V>
bool ArbreMap<K,V>::contient(const K& c) const
{
    // Créer une entrée temporaire avec la clé pour chercher dans l'arbre
    Entree entreeTemp(c, V());
    return entrees.contient(entreeTemp);
}

template <class K, class V>
const V& ArbreMap<K,V>::operator[] (const K& c)  const
{
    // Créer une entrée temporaire pour chercher
    Entree entreeTemp(c, V());
    typename ArbreAVL<Entree>::Iterateur iter = entrees.rechercher(entreeTemp);
    
    // Si la clé existe, retourner sa valeur
    if(iter != entrees.fin()) {
        return entrees[iter].valeur;
    }
    
    // Si la clé n'existe pas, on ne peut pas retourner de référence
    // Cette version const ne peut pas créer d'élément
    assert(false && "Clé non trouvée dans ArbreMap const");
    static V valeurParDefaut;
    return valeurParDefaut;
}

template <class K, class V>
V& ArbreMap<K,V>::operator[] (const K& c) 
{
    // Créer une entrée temporaire pour chercher
    Entree entreeTemp(c, V());
    typename ArbreAVL<Entree>::Iterateur iter = entrees.rechercher(entreeTemp);
    
    // Si la clé existe, retourner sa valeur
    if(iter != entrees.fin()) {
        return entrees[iter].valeur;
    }
    
    // Si la clé n'existe pas, créer une nouvelle entrée avec valeur par défaut
    Entree nouvelleEntree(c, V());
    entrees.inserer(nouvelleEntree);
    
    // Chercher à nouveau pour obtenir l'itérateur vers la nouvelle entrée
    iter = entrees.rechercher(entreeTemp);
    return entrees[iter].valeur;
}


#endif
