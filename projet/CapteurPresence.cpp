#include "CapteurPresence.hpp"
#include <iostream>
#include <cstdlib>
using namespace std;

CapteurPresence::CapteurPresence(int a,string b,string c ,time_t d,double e,double f) :Capteur(a,b,c,d),sensibilite(e),delai_retour(f){}
void CapteurPresence::afficher() const {
    Capteur::afficher();
    cout<<" sensibilite="<<sensibilite<<" delai_retour="<<delai_retour<<endl;}
double CapteurPresence::getsensibilite() const {return sensibilite ;}
double CapteurPresence::getdelai_retour() const { return delai_retour ;}
double CapteurPresence::lireDonnee()  {
    return (rand() % 2 == 0) ? 0.0 : 1.0;
}
