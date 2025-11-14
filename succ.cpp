/*  INF3105 - Structures de données et algorithmes *
 *  UQAM - Département d'informatique              *
 *  Automne 2025 - TP4                             *
 *  Auteur(s):                                     *
 *                                                 *
 *                                                 */

#include "succ.h"

// Initialiser le compteur statique
int Periode::compteur = 0;

Succursale::Succursale()
    : nom(""), position(PointST(0.0, 0.0)), nbVoituresTotal(0), nbPlacesTotal(0)
{
}

Succursale::Succursale(const string& nom, const PointST& position, int nbVoitures, int nbPlaces)
    : nom(nom), position(position), nbVoituresTotal(nbVoitures), nbPlacesTotal(nbPlaces)
{
}

bool Succursale::voitureDisponible(const Date& debut, const Date& fin) const
{
    // Compter les voitures disponibles à la date de début
    int nbVoituresDispo = compterVoituresDisponibles(debut);
    
    // Compter les réservations qui partent pendant la période [debut, fin]
    int nbReservations = compterChevauchements(reservationsVoitures, debut, fin);
    
    // Il y a une voiture disponible si le nombre de réservations qui chevauchent
    // est inférieur au nombre de voitures disponibles
    return nbReservations < nbVoituresDispo;
}

bool Succursale::placeDisponible(const Date& debut, const Date& fin, bool considererDepart) const
{
    // Pour vérifier si une place est disponible pour [debut, fin], on utilise la même logique que voitureDisponible :
    // 1. Compter le nombre de places disponibles à 'debut'
    // 2. Compter le nombre de réservations actives qui chevauchent [debut, fin]
    // 3. Vérifier que nbReservationsActives < nbPlacesDispo
    
    // Compter les places disponibles à 'debut'
    int nbPlacesDispo = compterPlacesDisponibles(debut);
    
    // Si on considère le départ, une voiture qui part à 'debut' libère une place
    if(considererDepart)
    {
        nbPlacesDispo++;
    }
    
    // Compter les réservations de places qui chevauchent [debut, fin]
    int nbReservationsActives = compterChevauchements(reservationsPlaces, debut, fin);
    
    // Il y a une place disponible si le nombre de réservations actives
    // est strictement inférieur au nombre de places disponibles
    return nbReservationsActives < nbPlacesDispo;
}

void Succursale::reserverVoiture(const Date& debut, const Date& fin)
{
    Periode nouvellePeriode(debut, fin);
    reservationsVoitures.inserer(nouvellePeriode);
}

void Succursale::reserverPlace(const Date& debut, const Date& fin)
{
    Periode nouvellePeriode(debut, fin);
    reservationsPlaces.inserer(nouvellePeriode);
}

void Succursale::ajouterVoitureArrivee(const Date& dateArrivee)
{
    // Enregistrer qu'une voiture arrive à cette succursale (devient disponible)
    arriveesVoitures.inserer(dateArrivee);
}

void Succursale::ajouterPlaceArrivee(const Date& dateArrivee)
{
    // Cette fonction n'est peut-être pas nécessaire, mais on la garde pour la cohérence
    // Une place devient disponible quand une voiture part, pas quand elle arrive
}

int Succursale::compterChevauchements(const ArbreAVL<Periode>& arbre, const Date& debut, const Date& fin) const
{
    Periode periodeDemandee(debut, fin);
    int compteur = 0;
    
    // Parcourir toutes les réservations et compter celles qui chevauchent
    // MAIS : on ne compte que les réservations qui commencent à ou après 'debut'
    // car les réservations qui ont déjà commencé utilisent des voitures qui ne sont plus disponibles
    ArbreAVL<Periode>::Iterateur iter = arbre.debut();
    while(iter != arbre.fin())
    {
        Periode periode = *iter;
        // Ne compter que les réservations qui commencent à ou après 'debut'
        // (periode.debut >= debut) équivaut à !(periode.debut < debut)
        if(!(periode.debut < debut) && periode.chevauche(periodeDemandee))
        {
            compteur++;
        }
        ++iter;
    }
    
    return compteur;
}

int Succursale::compterVoituresDisponibles(const Date& date) const
{
    // Nombre de voitures initiales
    int total = nbVoituresTotal;
    
    // Ajouter les voitures qui arrivent avant ou à cette date
    // (une voiture qui arrive à cette date exacte est disponible)
    ArbreAVL<Date>::Iterateur iter = arriveesVoitures.debut();
    while(iter != arriveesVoitures.fin())
    {
        Date dateArrivee = *iter;
        if(dateArrivee <= date)
        {
            total++;
        }
        ++iter;
    }
    
    // Soustraire les voitures qui partent avant cette date
    // (une voiture qui part à cette date exacte est encore disponible à cette date)
    ArbreAVL<Periode>::Iterateur iterRes = reservationsVoitures.debut();
    while(iterRes != reservationsVoitures.fin())
    {
        Periode periode = *iterRes;
        // Si la période de départ commence avant cette date, la voiture est déjà partie
        if(periode.debut < date)
        {
            total--;
        }
        ++iterRes;
    }
    
    return total > 0 ? total : 0;  // Ne pas retourner un nombre négatif
}

int Succursale::compterPlacesDisponibles(const Date& date) const
{
    // Nombre de places initiales
    int total = nbPlacesTotal;
    
    // Ajouter les places libérées par les départs (voitures qui partent avant ou à cette date)
    // Une voiture qui part à cette date libère une place immédiatement
    ArbreAVL<Periode>::Iterateur iterRes = reservationsVoitures.debut();
    while(iterRes != reservationsVoitures.fin())
    {
        Periode periode = *iterRes;
        // Si la période de départ commence avant ou à cette date, la place est libérée
        if(periode.debut <= date)
        {
            total++;
        }
        ++iterRes;
    }
    
    // Soustraire les places occupées par les arrivées (voitures qui arrivent avant ou à cette date)
    // On compte les réservations de places qui se terminent avant ou à cette date
    ArbreAVL<Periode>::Iterateur iterPlaces = reservationsPlaces.debut();
    while(iterPlaces != reservationsPlaces.fin())
    {
        Periode periode = *iterPlaces;
        // Si la période se termine avant ou à cette date, la place est occupée
        if(periode.fin <= date)
        {
            total--;
        }
        ++iterPlaces;
    }
    
    return total > 0 ? total : 0;  // Ne pas retourner un nombre négatif
}
