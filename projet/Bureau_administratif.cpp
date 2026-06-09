#include "Bureau_administratif.hpp"
#include "CapteurPresence.hpp"
#include "Capteur_Luminosite.hpp"
#include <iostream>
using namespace std;
Bureau_administratif::Bureau_administratif(int a, int b, double c, string d, int e, bool f, string g)
    : Salle(a, b, c, d), nb_bureaux(e), imprimante(f), departement(g) {}
void Bureau_administratif::afficher  ()const{
Salle::afficher();
cout<<"nombres des bureaux :"<<nb_bureaux<<endl ;
cout<<" presence d'imprimante:"<<imprimante<<endl ;
cout<<" nom du departement :"<<departement<<endl ;
}
int Bureau_administratif::getnb_bureaux ()const{ return nb_bureaux ;}
bool Bureau_administratif::getimprimante  ()const{return imprimante ;}
string Bureau_administratif::getdepartement ()const{return departement ;}
bool Bureau_administratif::detecter_gaspillage(){//  LOGIQUE : Bureau gaspille si lumière allumée sans personne
auto capteurs = getCapteurs();
    bool presenceDetectee = false;
    bool lumiereAllumee = false;

    for (auto capteur : capteurs) {
        if (auto capteurPresence = dynamic_cast<CapteurPresence*>(capteur)) {
            if (capteurPresence->lireDonnee() > 0.5) {
                presenceDetectee = true;
            }
        }
        if (auto capteurLumiere = dynamic_cast<Capteur_Luminosite*>(capteur)) {
            if (capteurLumiere->lireDonnee() > 300) { // Lumière artificielle détectée
                lumiereAllumee = true;
            }
        }
    }

    return lumiereAllumee && !presenceDetectee;
}

double Bureau_administratif::calculer_energie_perdue(){
double energie = 0.0;

    // Imprimante : 50W
    if (imprimante) energie += 0.05;

    // Éclairage bureau
    energie += 0.15;

    // Ordinateurs de bureau
    energie += nb_bureaux * 0.1;

    return energie * 10; // 10 heures d'utilisation quotidienne
}

