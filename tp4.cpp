/*  INF3105 - Structures de données et algorithmes
 *  UQAM / Département d'informatique
 *  Automne 2025 / TP4
 *  http://ericbeaudry.uqam.ca/INF3105/tp4/
 *
 *  Auteurs:
 *
 */
#include <fstream>
#include <iostream>
#include <string>
#include "succ.h"
#include "pointst.h"
#include "arbremap.h"
#include "date.h"
using namespace std;

int tp4(istream& entree){
    // Map pour stocker les succursales par nom
    ArbreMap<string, Succursale> succursales;
    
    // Arbre pour stocker les noms des succursales (pour pouvoir les parcourir)
    ArbreAVL<string> nomsSuccursales;
    
    int id=1;
    while(entree){
        std::string commande;
        entree >> commande >> ws;
        if(!entree) break;
        cout << id << " : ";
       
        if(commande=="creer"){
            string nom;
            PointST p;            
            int nbVoitures=0, nbPlacesLibres=0;
            entree >> nom >> p >> nbVoitures >> nbPlacesLibres;
            
            // Créer la succursale et l'ajouter au map
            Succursale nouvelleSuccursale(nom, p, nbVoitures, nbPlacesLibres);
            succursales[nom] = nouvelleSuccursale;
            
            // Ajouter le nom à l'arbre pour pouvoir le parcourir plus tard
            nomsSuccursales.inserer(nom);
            
            cout << "Creee"  << endl;
        }else if(commande=="reserver"){
            string origine, destination;
            Date debut, fin;
            entree >> origine >> debut >> destination >> fin;
            bool ok = false;
            
            // Vérifier que les succursales existent
            if(succursales.contient(origine) && succursales.contient(destination))
            {
                // Obtenir des références aux succursales
                Succursale& succOrigine = succursales[origine];
                Succursale& succDestination = succursales[destination];
                
                // Vérifier les disponibilités
                bool voitureDispo = succOrigine.voitureDisponible(debut, fin);
                bool placeDispo = succDestination.placeDisponible(debut, fin);
                
                if(voitureDispo && placeDispo)
                {
                    // Faire la réservation
                    succOrigine.reserverVoiture(debut, fin);
                    succDestination.reserverPlace(debut, fin);
                    
                    // Enregistrer qu'une voiture arrive à la destination
                    succDestination.ajouterVoitureArrivee(fin);
                    
                    ok = true;
                }
            }
            
            cout << (ok ? "Acceptee" : "NonDispo") << endl;
        }else if(commande=="suggerer"){
            PointST origine, destination;
            Date debut, fin;
            entree >> origine >> debut >> destination >> fin;
            
            string meilleureOrigine = "";
            string meilleureDestination = "";
            double distanceMinOrigine = -1.0;
            double distanceMinDestination = -1.0;
            
            // Parcourir toutes les succursales pour trouver les meilleures
            // (la plus proche avec voiture disponible et la plus proche avec place disponible)
            ArbreAVL<string>::Iterateur iter = nomsSuccursales.debut();
            while(iter != nomsSuccursales.fin())
            {
                string nom = *iter;
                
                    // Vérifier la succursale d'origine (voiture disponible à partir de date_debut)
                    if(succursales.contient(nom))
                    {
                        // Vérifier disponibilité à partir de date_debut (période très courte)
                        if(succursales[nom].voitureDisponible(debut, debut))
                        {
                            double dist = distance(origine, succursales[nom].getPosition());
                            if(distanceMinOrigine < 0 || dist < distanceMinOrigine)
                            {
                                distanceMinOrigine = dist;
                                meilleureOrigine = nom;
                            }
                        }
                        
                        // Vérifier la succursale de destination (place disponible à partir de date_fin)
                        if(succursales[nom].placeDisponible(fin, fin))
                    {
                        double dist = distance(destination, succursales[nom].getPosition());
                        if(distanceMinDestination < 0 || dist < distanceMinDestination)
                        {
                            distanceMinDestination = dist;
                            meilleureDestination = nom;
                        }
                    }
                }
                ++iter;
            }
            
            // Afficher le résultat
            if(meilleureOrigine != "" && meilleureDestination != "")
            {
                cout << meilleureOrigine << " " << meilleureDestination << endl;
            }
            else
            {
                cout << "Impossible" << endl;
            }
        }else{
            cout << "Commande '" << commande << "' invalide!" << endl;
            return 2;
        }
        char pointvigule=0;
        entree >> pointvigule >> ws;
        if(pointvigule!=';'){
            cout << "Fichier d'entrée invalide!" << endl;
            return 3;
        }
        id++;
    }
    return 0;
}
// syntaxe d'appel : ./tp4 [nomfichier.txt]
//   ==> argc=2 argv[0]="./tp4", argv[1]="nomfichier.txt"
int main(int argc, const char** argv){
    // Gestion de l'entrée :
    //  - lecture depuis un fichier si un argument est spécifié;
    //  - sinon, lecture depuis std::cin.
    if(argc>1){
         std::ifstream entree_fichier(argv[1]);
         if(entree_fichier.fail()){
             std::cerr << "Erreur d'ouverture du fichier '" << argv[1] << "'" << std::endl;
             return 1;
         }
         return tp4(entree_fichier);
    }else
         return tp4(std::cin);        

    return 0;
}

