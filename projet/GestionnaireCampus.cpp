#include "GestionnaireCampus.hpp"
#include "Salle_cours.hpp"
#include "Labo_info.hpp"
#include "amphi.hpp"
#include "Bureau_administratif.hpp"
#include "CapteurPresence.hpp"
#include "Capteur_Luminosite.hpp"
#include "Capteur_Temperature.hpp"
#include <iostream>
#include <ctime>
#include <string>
#include <map>
#include <iomanip>
using namespace std;
GestionnaireCampus* GestionnaireCampus::instance = nullptr;
GestionnaireCampus::GestionnaireCampus(){
    NomCampus="ISIMM" ;
    horaireOuverture = 8 * 3600;  // 8h00
    horaireFermeture = 20 * 3600; // 20h00
    /*tarifsEnergie[]
   */
    }

void GestionnaireCampus::ajouterSalle(unique_ptr<Salle> salle){
    salles.push_back(move(salle)) ;
}
GestionnaireCampus* GestionnaireCampus::getInstance(){
    if (!instance) {
        instance = new GestionnaireCampus();
    }
    return instance ;
}
void GestionnaireCampus::libererInstance() {
    delete instance;
    instance = nullptr;
}
void GestionnaireCampus::peuplerCapteursRealistes() {
    time_t maintenant = time(nullptr);

    for (auto& salle : salles) {
        string nomSalle = salle->getnom();

        if (nomSalle.find("Amphi") != string::npos) {
            salle->ajouterCapteur(make_unique<CapteurPresence>(100, nomSalle, "Actif", maintenant, 8.5, 30.0));
            salle->ajouterCapteur(make_unique<Capteur_Temperature>(101, nomSalle, "Actif", maintenant, 18.0, 26.0));
        }
        else if (nomSalle.find("Labo") != string::npos) {
            salle->ajouterCapteur(make_unique<CapteurPresence>(200, nomSalle, "Actif", maintenant, 7.0, 25.0));
            salle->ajouterCapteur(make_unique<Capteur_Temperature>(201, nomSalle, "Actif", maintenant, 16.0, 24.0));
            salle->ajouterCapteur(make_unique<Capteur_Luminosite>(202, nomSalle, "Actif", maintenant, 300.0, 1.0));
        }
        else if (nomSalle.find("Bureau") != string::npos) {
            salle->ajouterCapteur(make_unique<CapteurPresence>(300, nomSalle, "Actif", maintenant, 9.0, 35.0));
            salle->ajouterCapteur(make_unique<Capteur_Luminosite>(301, nomSalle, "Actif", maintenant, 250.0, 1.0));
        }
        else {
            salle->ajouterCapteur(make_unique<CapteurPresence>(400, nomSalle, "Actif", maintenant, 8.0, 30.0));
            salle->ajouterCapteur(make_unique<Capteur_Temperature>(401, nomSalle, "Actif", maintenant, 18.0, 25.0));
        }
    }
}
void GestionnaireCampus::initialiserCampusTest() {
    salles.clear();
    ajouterSalle(make_unique<amphi>(101, 200, 120.0, "Amphi KANOUN", 3, true, true));
    ajouterSalle(make_unique<Labo_info>(102, 25, 60.0, "Labo Programmation", 20, true, "Informatique"));
    ajouterSalle(make_unique<Salle_cours>(103, 30, 45.0, "A13 - TD Maths", 2, true, "TD"));
    ajouterSalle(make_unique<Bureau_administratif>(104, 5, 25.0, "Bureau Scolarité", 5, true, "Scolarité"));
    ajouterSalle(make_unique<amphi>(105, 150, 100.0, "Amphi 1", 2, false, true));
    ajouterSalle(make_unique<Labo_info>(106, 30, 70.0, "Labo Réseaux", 25, false, "Réseaux"));
    peuplerCapteursRealistes();
}
void GestionnaireCampus::afficherAvecCapteurs() const {
    cout << "=== CAMPUS " << NomCampus << " ===" << endl;
    for (const auto& salle : salles) {
        salle->afficher();
        salle->afficherCapteurs();
        cout << endl;
    }
}
Salle* GestionnaireCampus::trouverSalleParId(int id) const {
    for (const auto& salle : salles) {
        if (salle->getid() == id) {
            return salle.get();
        }
    }
    return nullptr;
}

GestionnaireCampus::~GestionnaireCampus() {}
void GestionnaireCampus::afficherToutesSalles() const{
    cout << "=== TOUTES LES SALLES ===" << endl;
    for (const auto& salle : salles) {
        salle->afficher();
        cout << endl;
    }
}
double GestionnaireCampus::calculerConsoTotale() const {
    double s=0.0 ;
    for ( const auto& x : salles)
        s+=x->calculer_energie_perdue();
    return s;
}
vector<Salle*> GestionnaireCampus::detecterGaspillages() const{
    vector<Salle*> gaspilleuses ;
    for (const auto& x : salles) {
        if (x->detecter_gaspillage())
            gaspilleuses.push_back(x.get());
    }
    return gaspilleuses ;
}
vector<Salle*> GestionnaireCampus::getSallesAvecProblemes() const {
    vector<Salle*> problemes;
    for (const auto& salle : salles) {
        if (!salle->aCapteurActif()) {
            problemes.push_back(salle.get());
        }
    }
    return problemes;
}

void GestionnaireCampus::genererRapportEnergie() const {
    cout << "\n === RAPPORT ENERGETIQUE CAMPUS " << NomCampus << " ===" << endl;
    cout << "=============================================" << endl;
    double consoTotale = calculerConsoTotale();
    auto sallesGaspilleuses = detecterGaspillages();
    double economie = calculerEconomiePotentielle();
    cout << " Consommation totale : " << fixed << setprecision(2) << consoTotale << " kWh" << endl;
    cout << " Cout estime : " << (consoTotale * 0.15) << " DT (0.15DT/kWh)" << endl;
    cout << " Salles gaspilleuses : " << sallesGaspilleuses.size() << "/" << salles.size() << endl;
    cout << " Economie potentielle : " << economie << " DT/an" << endl;
    cout << "\n DETAIL PAR SALLE :" << endl;
    cout << "-------------------" << endl;
    for (const auto& salle : salles) {
        double consoSalle = salle->calculer_energie_perdue();
        bool gaspille = salle->detecter_gaspillage();
        cout << "" << salle->getnom() << " : " << consoSalle << " kWh";
        if (gaspille) {
            cout << "   GASPILLAGE DETECTE";
        }
        cout << endl;
    }
}
double GestionnaireCampus::calculerEconomiePotentielle() const {
    double economie = 0.0;
    for (const auto& salle : salles) {
        if (salle->detecter_gaspillage()) {
            economie += salle->calculer_energie_perdue() * 0.3 * 365 * 0.15;
        }
    }
    return economie;
}
