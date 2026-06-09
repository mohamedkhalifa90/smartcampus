#ifndef GESTIONNAIRECAMPUS_HPP
#define GESTIONNAIRECAMPUS_HPP
#include "Salle.hpp"
#include "CapteurPresence.hpp"
#include "Capteur_Luminosite.hpp"
#include "Capteur_Temperature.hpp"
#include <vector>
#include <memory>
#include <ctime>
#include<string>
#include <map>
using namespace std;
class GestionnaireCampus {
private :
    static GestionnaireCampus* instance ;
    string NomCampus ;
    vector<unique_ptr<Salle>> salles;
    map<string, double> tarifsEnergie;
    time_t horaireOuverture;
    time_t horaireFermeture;
    void peuplerCapteursRealistes();
public :
    GestionnaireCampus();
    void initialiserCampusTest();
    Salle* trouverSalleParId(int id) const;
    void afficherAvecCapteurs() const;
    void ajouterSalle(unique_ptr<Salle> salle);
    void afficherToutesSalles() const;
    static  GestionnaireCampus* getInstance();
    static void libererInstance();
    GestionnaireCampus(const GestionnaireCampus&) = delete;
    GestionnaireCampus& operator=(const GestionnaireCampus&) = delete;
    ~GestionnaireCampus();
    double calculerConsoTotale() const;
    vector<Salle*> detecterGaspillages() const;
    void genererRapportEnergie() const;
    vector<Salle*> getSallesAvecProblemes() const;
    double calculerEconomiePotentielle() const;
};
#endif
