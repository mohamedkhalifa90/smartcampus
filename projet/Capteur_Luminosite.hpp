#ifndef CAPTEUR_LUMINOSITE_HPP
#define CAPTEUR_LUMINOSITE_HPP
using namespace std;

#include "Capteur.hpp"
#include <string>
#include <ctime>
class Capteur_Luminosite : public Capteur {
private :
    double seuil ;
    double calibration ;
public :
    Capteur_Luminosite(int a,string b,string c ,time_t d,double e,double f);
    void afficher() const ;
    double getseuil() const ;
    double getcalibration() const ;
    double lireDonnee() override ;

};
#endif
