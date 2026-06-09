#include "Capteur_Temperature.hpp"
#include <iostream>
#include <cstdlib>
using namespace std;

Capteur_Temperature::Capteur_Temperature (int a,string b,string c ,time_t d,double e,double f) :Capteur(a,b,c,d),mintemp(e),maxtemp(f){}
void Capteur_Temperature ::afficher() const {
    Capteur::afficher();
    cout<<" min_temperature_acceptable="<<mintemp<<" max_temperature_acceptable="<<maxtemp<<endl;}
double Capteur_Temperature ::getmintemp() const {return mintemp ;}
double Capteur_Temperature ::getmaxtemp() const { return maxtemp ;}
double Capteur_Temperature ::lireDonnee()  {
    return 15 + rand() % 21;
}

