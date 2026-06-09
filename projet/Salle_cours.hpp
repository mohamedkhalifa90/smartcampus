#ifndef SALLE_COURS_HPP
#define SALLE_COURS_HPP
using namespace std;
#include <iostream>
#include <string>
#include "Salle.hpp"

class Salle_cours : public Salle {
private :
    int nb_tableaux ;
    bool  video_projecteur ;
    string type_cours ;
public :
    Salle_cours(int a,int b,double c,string d,int e,bool f,string g);
    void afficher () const override ;
    int  getnb_tableaux ()const ;
    bool getvideo_projecteur () const ;
    string gettype_cours ()const;
    bool detecter_gaspillage() override;
    double calculer_energie_perdue() override;
};
#endif

