#ifndef AMPHI_HPP
#define AMPHI_HPP
using namespace std;
#include <iostream>
#include <string>
#include "Salle.hpp"

class amphi : public Salle {
private :
    int nb_entrees;
    bool est_gradin ;
    bool systeme_sonorisation ;
public :
    amphi(int a,int b,double c,string d,int e,bool f,bool g);
    void afficher() const override;
    int  getnb_entrees  ()const;
    bool getest_gradin   ()const;
    bool getsysteme_sonorisation ()const;
    bool detecter_gaspillage() override;
    double calculer_energie_perdue() override;
};

#endif
