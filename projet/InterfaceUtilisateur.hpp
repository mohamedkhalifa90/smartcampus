#ifndef INTERFACEUTILISATEUR_HPP
#define INTERFACEUTILISATEUR_HPP
#include "GestionnaireCampus.hpp"
#include <iostream>
#include <string>
#include <conio.h>
#include <windows.h>
using namespace std ;

class InterfaceUtilisateur {
private :
    GestionnaireCampus* campus;
    void afficherEnTete() const;
    void afficherSeparateur() const;
    void pause() const;
    void effacerEcran() const;

public :
    InterfaceUtilisateur(GestionnaireCampus* campusPtr);

    void exporterRapport() const;
    void afficherMenuPrincipal();
    void executer();
    void afficherRapportComplet();
    void afficherSallesGaspilleuses();
    void afficherDetailsSalle();
    void simulerNouvelleLecture();
    void afficherStatistiques();
    void afficherToutesSalles();

    int demanderChoix(int min, int max) const;
    int demanderIdSalle() const;
};


#endif
