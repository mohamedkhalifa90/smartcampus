#include "amphi.hpp"
#include <iostream>
#include "CapteurPresence.hpp"
using namespace std;
amphi::amphi(int a,int b,double c,string d,int e,bool f, bool g):Salle(a,b,c,d),nb_entrees(e),est_gradin(f),systeme_sonorisation(g){}
void amphi::afficher  ()const{
Salle::afficher();
cout<<"nombres des entrees :"<<nb_entrees<<endl ;
cout<<" est_gradin:"<<est_gradin<<endl ;
cout<<" systeme_sonorisation :"<<systeme_sonorisation<<endl ;
}
int amphi::getnb_entrees ()const{ return nb_entrees ;}
bool amphi::getest_gradin  ()const{return est_gradin ;}
bool amphi::getsysteme_sonorisation ()const{return systeme_sonorisation ;}
bool amphi::detecter_gaspillage(){ //  LOGIQUE : Amphi gaspille si système sonorisation allumé pour peu de personnes
    auto capteurs = getCapteurs();
    int presenceCount = 0;

    for (auto capteur : capteurs) {
        if (auto capteurPresence = dynamic_cast<CapteurPresence*>(capteur)) {
            if (capteurPresence->lireDonnee() > 0.5) {
                presenceCount++;
            }
        }
    }

    // Gaspillage si système sonorisation allumé pour moins de 10% de capacité
    return systeme_sonorisation && (presenceCount < (capacite * 0.1));
}
double amphi::calculer_energie_perdue(){
double energie = 0.0;

    // Système sonorisation : 200W
    if (systeme_sonorisation) energie += 0.2;

    // Éclairage amphi
    energie += 0.5;

    // Projecteur vidéo
    energie += 0.3;

    return energie * 8; // 8 heures d'utilisation quotidienne
}


