#ifndef SALLE_HPP
#define SALLE_HPP
using namespace std;
#include <iostream>
#include <string>
#include <memory>
#include <vector>
#include "Capteur.hpp"

class Salle {
protected :
    int id ;
    int capacite ;
    double superficie ;
    string nom ;
    vector<unique_ptr<Capteur>> capteurs;
public :
    Salle(int a,int b,double c,string d);
    virtual void afficher () const ;
    int getid ()const;
    int getcapacite ()const ;
    double getsuperficie() const;
    string getnom() const ;
    void setnom(string a );
    virtual bool detecter_gaspillage() =0;
    virtual double calculer_energie_perdue() =0;
    virtual ~Salle()=default ;
    void ajouterCapteur(unique_ptr<Capteur> capteur);
    vector<Capteur*> getCapteurs() const;
    bool aCapteurActif() const;
    void afficherCapteurs() const;
};
#endif

