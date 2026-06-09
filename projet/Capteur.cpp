#include "Capteur.hpp"
#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
using namespace std;

Capteur::Capteur(int a,string b,string c ,time_t d){
    id=a;
    localisation=b;
    etat=c;
    derniere_lecture=d;
}
void Capteur::afficher() const {
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%d/%m/%Y %H:%M:%S", localtime(&derniere_lecture));
    cout << "+--------------- CAPTEUR ---------------+" << endl;
    cout << "| ID              : " << setw(20) << left << id << "|" << endl;
    cout << "| Localisation    : " << setw(20) << left << localisation << "|" << endl;
    cout << "| Etat            : " << setw(20) << left << etat << "|" << endl;
    cout << "| Derniere lecture: " << setw(20) << left << buffer << "|" << endl;
    cout << "+---------------------------------------+" << endl;
    }
int Capteur::getid()const {return id;}
string Capteur::getetat() const { return etat ;}
string Capteur::getlocalistaion() const {return localisation ;}
time_t Capteur::getderniere_lecture() const {
    return derniere_lecture;  }
void Capteur::setderniere_lecture(time_t a){ derniere_lecture=a;}
void Capteur::setetat(string a){etat=a;}
