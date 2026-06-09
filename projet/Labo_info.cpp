#include "Labo_info.hpp"
#include "CapteurPresence.hpp"
#include <iostream>
using namespace std;
Labo_info::Labo_info(int a,int b,double c,string d,int e,bool f, string g):Salle(a,b,c,d),nb_ordinateurs(e),serveur_actif(f),type_labo(g){}
void Labo_info::afficher  ()const{
Salle::afficher();
cout<<"nombres des ordinateurs :"<<nb_ordinateurs<<endl ;
cout<<"serveur_actif:"<<serveur_actif<<endl ;
cout<<"type_labo :"<<type_labo<<endl ;
}
int Labo_info::getnb_ordinateurs ()const{ return nb_ordinateurs ;}
bool Labo_info::getserveur_actif  ()const{return serveur_actif ;}
string Labo_info::gettype_labo  ()const{return type_labo ;}
bool Labo_info::detecter_gaspillage(){
    auto capteurs = getCapteurs();
    bool presenceDetectee = false;
    for (auto capteur : capteurs) {
        if (auto capteurPresence = dynamic_cast<CapteurPresence*>(capteur)) {
            if (capteurPresence->lireDonnee() > 0.5) { // Présence détectée
                presenceDetectee = true;
                break;
            }
        }
    } // Gaspillage si serveur actif mais personne dans le labo
    return ( serveur_actif && !presenceDetectee);
}
double Labo_info::calculer_energie_perdue() {
    double energie = 0.0;

    // Serveur : 500W
    if (serveur_actif) energie += 0.5; // kWh

    // Ordinateurs : 80W chacun
    energie += nb_ordinateurs * 0.08;

    // Éclairage de base
    energie += 0.2;

    return energie * 24; // Consommation quotidienne
}


