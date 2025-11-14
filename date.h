/*  INF3105 - Structures de données et algorithmes
 *  UQAM / Département d'informatique
 *  Automne 2025 / TP4
 *  http://ericbeaudry.uqam.ca/INF3105/tp4/
 *  Fichier de départ date.h © Éric Beaudry.
 *
*/
#if !defined(__DATE_H__)
#define __DATE_H__
#include <iostream>

// À compléter. Inspirez-vous de la classe Heure au TP2.
class Date{
  public:
    Date();
    
    bool operator <(const Date& date) const;
    bool operator <=(const Date& date) const;
  
  private:
    // Indice : mettez tout en secondes
    long totalSecondes; // Temps total en secondes depuis le début
    
  friend std::ostream& operator << (std::ostream&, const Date& date);
  friend std::istream& operator >> (std::istream&, Date& date);
};

#endif

