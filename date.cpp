/*  INF3105 - Structures de données et algorithmes
 *  UQAM / Département d'informatique
 *  Automne 2025 / TP4
 *  http://ericbeaudry.uqam.ca/INF3105/tp4/
 *  Fichier de départ date.cpp © Éric Beaudry.
 *
*/
#include "date.h"
#include <cstdio>
#include <iomanip>
#include <assert.h>

Date::Date()
{
  totalSecondes = 0;
}

bool Date::operator <(const Date& d) const{
    return totalSecondes < d.totalSecondes;
}

bool Date::operator <=(const Date& d) const{
    return totalSecondes <= d.totalSecondes;
}

std::ostream& operator << (std::ostream& os, const Date& d){
    // Conversion des secondes en jours, heures, minutes
    long secondesRestantes = d.totalSecondes;
    
    int jours = secondesRestantes / 86400;  // 86400 = 24 * 60 * 60 secondes par jour
    secondesRestantes = secondesRestantes % 86400;
    
    int heures = secondesRestantes / 3600;  // 3600 = 60 * 60 secondes par heure
    secondesRestantes = secondesRestantes % 3600;
    
    int minutes = secondesRestantes / 60;   // 60 secondes par minute
    
    char chaine[40];
    sprintf(chaine, "%dj_%02dh%02dm", jours, heures, minutes);
    os << chaine;
    return os;
}

std::istream& operator >> (std::istream& is, Date& d){
    int jours, heures, minutes;
    char j, m, h, underscore;
    is >> jours >> j >> underscore >> heures >> h >> minutes >> m;
    assert(j=='j');
    assert(underscore=='_');
    assert(h=='h' && m=='m');

    // Conversion en secondes totales
    d.totalSecondes = jours * 86400L + heures * 3600L + minutes * 60L;

    return is;
}

