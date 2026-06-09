#ifndef CAPTEUR_PRESENCE_HPP
#define CAPTEUR_PRESENCE_HPP
using namespace std;
#include "Capteur.hpp"
#include <string>
#include <ctime>
class CapteurPresence : public Capteur {
private :
    double sensibilite ;
    double delai_retour ;
public :
    CapteurPresence(int a,string b,string c ,time_t d,double e,double f);
    void afficher() const override;
    double getsensibilite() const ;
    double getdelai_retour() const ;
    double lireDonnee() override ;
};
#endif
