#ifndef CAPTEUR_TEMPERATURE_HPP
#define CAPTEUR_TEMPERATURE_HPP
using namespace std;
#include "Capteur.hpp"
#include <string>
#include <ctime>
class Capteur_Temperature : public Capteur {
private :
    double mintemp ;
    double maxtemp ;
public :
    Capteur_Temperature(int a,string b,string c ,time_t d,double e,double f);
    void afficher() const ;
    double getmintemp() const ;
    double getmaxtemp() const ;
    double lireDonnee() override ;
};
#endif
