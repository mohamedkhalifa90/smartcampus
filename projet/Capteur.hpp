#ifndef CAPTEUR_HPP
#define CAPTEUR_HPP
using namespace std;
#include <iostream>
#include <string>
#include <ctime>
class Capteur {
protected :
    int id ;
    string localisation ;
    string etat ;
    time_t derniere_lecture ;
public :
    Capteur (int a,string b,string c ,time_t d) ;
    virtual void afficher ()const;
    int getid() const ;
    string getlocalistaion()const;
    string getetat() const;
    time_t getderniere_lecture()const ;
    void setetat(string a );
    void setderniere_lecture(time_t a);
    virtual double lireDonnee() = 0;
    virtual ~Capteur()= default;
};
#endif
