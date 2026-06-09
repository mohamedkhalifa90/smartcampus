#ifndef BUREAU_ADMINISTRATIF_HPP
#define BUREAU_ADMINISTRATIF_HPP
using namespace std;
#include <iostream>
#include <string>
#include "Salle.hpp"

class Bureau_administratif : public Salle {
private :
    int nb_bureaux ;
    bool imprimante ;
    string departement ;
public :
    Bureau_administratif(int a,int b,double c,string d,int e,bool f,string g);
    void afficher   ()const override;
    int  getnb_bureaux  ()const;
    bool getimprimante  ()const;
    string getdepartement ()const;
    bool detecter_gaspillage() override;
    double calculer_energie_perdue() override;
};
#endif
