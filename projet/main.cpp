#include "GestionnaireCampus.hpp"
#include "InterfaceUtilisateur.hpp"
#include <iostream>
using namespace std;

int main() {
    // Renomme la variable pour éviter les conflits
    GestionnaireCampus* gestionnaireCampus = GestionnaireCampus::getInstance();

    gestionnaireCampus->initialiserCampusTest();

    InterfaceUtilisateur interfaceee(gestionnaireCampus);
    interfaceee.executer();

    GestionnaireCampus::libererInstance();

    return 0;
}
