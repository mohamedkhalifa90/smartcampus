#ifndef LABO_INFO_HPP
#define LABO_INFO_HPP
using namespace std;
#include <iostream>
#include <string>
#include "Salle.hpp"

class Labo_info : public Salle {
private :
    int nb_ordinateurs ;
    bool serveur_actif ;
    string  type_labo ;
public :
    Labo_info(int a,int b,double c,string d,int e,bool f,string g);
    void afficher   ()const override;
    int  getnb_ordinateurs  ()const;
    bool getserveur_actif  ()const;
    string gettype_labo ()const;
    bool detecter_gaspillage() override;
    double calculer_energie_perdue() override;
};
#endif
