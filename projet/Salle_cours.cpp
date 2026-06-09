#include "Salle_cours.hpp"
#include "CapteurPresence.hpp"

#include <iostream>
using namespace std;
Salle_cours::Salle_cours(int a,int b,double c,string d,int e,bool f, string g):Salle(a,b,c,d),nb_tableaux(e),video_projecteur(f),type_cours(g){}
void Salle_cours::afficher  ()const{
Salle::afficher();
cout<<"nombres des tableaux :"<<nb_tableaux<<endl ;
cout<<" presence de video projecteur:"<<video_projecteur<<endl ;
cout<<" type de cours :"<<type_cours<<endl ;
}
int Salle_cours::getnb_tableaux ()const{ return nb_tableaux ;}
bool Salle_cours::getvideo_projecteur  ()const{return video_projecteur ;}
string Salle_cours::gettype_cours  ()const{return type_cours ;}
bool Salle_cours::detecter_gaspillage() {
    //  LOGIQUE : Salle gaspille si vidéoprojecteur allumé sans personne
    auto capteurs = getCapteurs();
    bool presenceDetectee = false;

    for (auto capteur : capteurs) {
        if (auto capteurPresence = dynamic_cast<CapteurPresence*>(capteur)) {
            if (capteurPresence->lireDonnee() > 0.5) {
                presenceDetectee = true;
                break;
            }
        }
    }

    return video_projecteur && !presenceDetectee;
}

double Salle_cours::calculer_energie_perdue() {
    double energie = 0.0;

    // Vidéoprojecteur : 300W
    if (video_projecteur) energie += 0.3;

    // Éclairage salle
    energie += 0.25;

    return energie * 6; // 6 heures d'utilisation quotidienne
}

