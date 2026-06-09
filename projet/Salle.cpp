#include "Salle.hpp"
#include <iostream>
using namespace std;
Salle::Salle(int a,int b,double c,string d){
    id=a;
    capacite=b;
    superficie=c;
    nom=d;}
void Salle::afficher  ()const{
cout<<"+---------------Salle--------------+"<<endl ;
cout<<"| identifiant de la salle(ID) :"<<id<<endl ;
cout<<"| nom de la salle              :"<<nom<<endl ;
cout<<"| capacite de la salle        :"<<capacite<<endl ;
cout<<"| superficie de la salle(m**2) :"<<superficie<<endl ;
cout << "| nombre de capteurs           :" << capteurs.size() << endl;
cout<<"+----------------------------------+"<<endl;
}
int Salle::getid ()const{ return id ;}
int Salle::getcapacite  ()const{return capacite ;}
double Salle::getsuperficie ()const{return superficie ;}
string Salle::getnom  ()const{return nom ;}
void Salle::setnom(string a ){nom=a;}
void Salle::ajouterCapteur(unique_ptr<Capteur> capteur){
    capteurs.push_back(move(capteur));
    }
vector<Capteur*> Salle::getCapteurs() const {
    vector<Capteur*> resultat;
    for (const auto& capteur : capteurs) {
        resultat.push_back(capteur.get());
    }
    return resultat;
}
bool Salle::aCapteurActif() const {
    for (const auto& capteur : capteurs) {
        if (capteur->getetat() == "Actif") {
            return true;
        }
    }
    return false;
}
void Salle::afficherCapteurs() const {
    if (capteurs.empty()) {
        cout << "Aucun capteur dans cette salle" << endl;
        return;
    }

    cout << "=== CAPTEURS DE " << nom << " ===" << endl;
    for (const auto& capteur : capteurs) {
        capteur->afficher();
        cout << "---" << endl;
    }
}

