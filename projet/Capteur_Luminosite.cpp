#include "Capteur_Luminosite.hpp"
#include <iostream>
#include <cstdlib>
using namespace std;

Capteur_Luminosite::Capteur_Luminosite (int a,string b,string c ,time_t d,double e,double f) :Capteur(a,b,c,d),seuil(e),calibration(f){}
void Capteur_Luminosite ::afficher() const {
    Capteur::afficher();
    cout<<" seuil_lux="<<seuil<<" calibration="<<calibration<<endl;}
double Capteur_Luminosite ::getseuil() const {return seuil ;}
double Capteur_Luminosite ::getcalibration() const { return calibration ;}
double Capteur_Luminosite ::lireDonnee()  {
    return 50 + rand() % 951;
}
