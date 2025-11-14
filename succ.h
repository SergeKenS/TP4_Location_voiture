/*  INF3105 - Structures de données et algorithmes *
 *  UQAM - Département d'informatique              *
 *  Automne 2025 - TP4                             *
 *  Auteur(s):                                     *
 *                                                 *
 *                                                 */

#if !defined(__SUCC_H__)
#define __SUCC_H__
#include <string>
#include "arbreavl.h"
#include "arbremap.h"
#include "date.h"
#include "pointst.h"

using namespace std;

// Structure pour représenter une période de réservation
struct Periode {
    Date debut;
    Date fin;
    int id;  // Identifiant unique pour distinguer les périodes identiques
    static int compteur;  // Compteur global pour générer des IDs uniques
    
    Periode(const Date& d, const Date& f) : debut(d), fin(f), id(compteur++) {}
    
    // Comparaison basée sur la date de début, puis fin, puis id
    bool operator <(const Periode& autre) const {
        if(debut < autre.debut)
            return true;
        if(autre.debut < debut)
            return false;
        // Si même début, comparer par fin
        if(fin < autre.fin)
            return true;
        if(autre.fin < fin)
            return false;
        // Si même début et fin, comparer par id pour garantir l'unicité
        return id < autre.id;
    }
    
    // Vérifier si deux périodes se chevauchent
    bool chevauche(const Periode& autre) const {
        // Deux périodes se chevauchent si elles ont un intervalle commun
        // Une période [debut, fin] chevauche [autre.debut, autre.fin] si :
        // - debut < autre.fin ET autre.debut < fin
        // Note: Si une période se termine exactement où l'autre commence, elles ne se chevauchent pas
        return debut < autre.fin && autre.debut < fin;
    }
};

class Succursale{
  public:
    // Constructeur par défaut (nécessaire pour ArbreMap)
    Succursale();
    
    // Constructeur
    Succursale(const string& nom, const PointST& position, int nbVoitures, int nbPlaces);
    
    // Getters
    string getNom() const { return nom; }
    PointST getPosition() const { return position; }
    
    // Vérifier si une voiture est disponible pour une période
    bool voitureDisponible(const Date& debut, const Date& fin) const;
    
    // Vérifier si une place est disponible pour une période
    // Si considererDepart est true, on considère qu'une voiture qui part à 'debut' libère une place
    bool placeDisponible(const Date& debut, const Date& fin, bool considererDepart = true) const;
    
    // Réserver une voiture (part de cette succursale)
    void reserverVoiture(const Date& debut, const Date& fin);
    
    // Réserver une place (voiture arrive à cette succursale)
    void reserverPlace(const Date& debut, const Date& fin);
    
    // Enregistrer qu'une voiture arrive à cette succursale (devient disponible)
    void ajouterVoitureArrivee(const Date& dateArrivee);
    
    // Enregistrer qu'une place devient disponible (voiture part)
    void ajouterPlaceArrivee(const Date& dateArrivee);
 
  private:
    string nom;
    PointST position;
    int nbVoituresTotal;
    int nbPlacesTotal;
    
    // Arbres AVL pour stocker les périodes de réservation
    ArbreAVL<Periode> reservationsVoitures;  // Voitures qui partent
    ArbreAVL<Periode> reservationsPlaces;  // Places occupées (voitures qui arrivent)
    
    // Arbres AVL pour stocker les dates d'arrivée de voitures (deviennent disponibles)
    ArbreAVL<Date> arriveesVoitures;
    
    // Fonction pour compter les réservations qui chevauchent une période
    int compterChevauchements(const ArbreAVL<Periode>& arbre, const Date& debut, const Date& fin) const;
    
    // Fonction pour compter les voitures disponibles à une date (initiales + arrivées - départs)
    int compterVoituresDisponibles(const Date& date) const;
    
    // Fonction pour compter les places disponibles à une date (initiales + départs - arrivées)
    int compterPlacesDisponibles(const Date& date) const;
};

#endif
