#include "InterfaceUtilisateur.hpp"
#include "Salle_cours.hpp"
#include "Labo_info.hpp"
#include "amphi.hpp"
#include "Bureau_administratif.hpp"
#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
#include <fstream>
#include <ctime>
#include <sstream>
#include <iomanip>

using namespace std;
InterfaceUtilisateur::InterfaceUtilisateur(GestionnaireCampus* campusPtr)
{
    campus = campusPtr ;
}

void InterfaceUtilisateur::afficherEnTete() const{
    cout << "================================================" << endl;
    cout << "          SMART CAMPUS MANAGER - ISIMM" << endl;
    cout << "================================================" << endl;
}
void InterfaceUtilisateur::afficherSeparateur() const{
    cout << "------------------------------------------------" << endl;
}
void InterfaceUtilisateur::pause() const{
    cout << "\nAppuyez sur une touche pour continuer...";
    _getch();
}
void InterfaceUtilisateur::effacerEcran() const {
    system("cls");
}

void InterfaceUtilisateur::afficherMenuPrincipal(){
    effacerEcran() ;
    afficherEnTete() ;
     cout << "\n MENU PRINCIPAL" << endl;
    afficherSeparateur();
    cout << "1.  Rapport energetique complet" << endl;
    cout << "2.  Salles gaspilleuses" << endl;
    cout << "3.  Toutes les salles" << endl;
    cout << "4.  Details d'une salle" << endl;
    cout << "5.  Nouvelle simulation" << endl;
    cout << "6.  Statistiques campus" << endl;
    cout << "7.  Exporter rapport"<<endl;
    cout << "8.  Quitter" << endl;
    afficherSeparateur();

}
void InterfaceUtilisateur::executer(){
    int choix = 0;

    do {
        afficherMenuPrincipal();
        choix = demanderChoix(1, 8);

        switch (choix) {
            case 1:
                afficherRapportComplet();
                break;
            case 2:
                afficherSallesGaspilleuses();
                break;
            case 3:
                afficherToutesSalles();
                break;
            case 4:
                afficherDetailsSalle();
                break;
            case 5:
                simulerNouvelleLecture();
                break;
            case 6:
                afficherStatistiques();
                break;
            case 7:
                exporterRapport();
                break;
            case 8:
                cout << "\n Au revoir !" << endl;
                break;
        }
    } while (choix != 8);
}

void InterfaceUtilisateur::afficherRapportComplet(){
    effacerEcran();
    afficherEnTete();
    cout << "\n RAPPORT ENERGETIQUE COMPLET" << endl;
    afficherSeparateur();
    campus->genererRapportEnergie();
    pause();
}
void InterfaceUtilisateur::afficherSallesGaspilleuses(){
    effacerEcran();
    afficherEnTete();
    cout << "\n SALLES GASPILLEUSES" << endl;
    afficherSeparateur();

    auto gaspilleuses = campus->detecterGaspillages();

    if (gaspilleuses.empty()) {
        cout << " Aucune salle gaspilleuse detectee !" << endl;
    } else {
        cout << "!!!  " << gaspilleuses.size() << " salle(s) gaspilleuse(s) detectee(s) :" << endl;
        afficherSeparateur();

        for (size_t i = 0; i < gaspilleuses.size(); i++) {
            auto salle = gaspilleuses[i];
            cout << i+1  << salle->getnom() << " (ID: " << salle->getid() << ")" << endl;
            cout << "    Consommation : " << salle->calculer_energie_perdue() << " kWh" << endl;
            cout << "    Cout estime : " << (salle->calculer_energie_perdue() * 0.15) << " DT/jour" << endl;

        string nomSalle = salle->getnom();
        if (nomSalle.find("Labo") != string::npos) {
                cout << "    Probleme : Serveur/ordinateurs allumes sans utilisation" << endl;
            } else if (nomSalle.find("Amphi") != string::npos) {
                cout << "   Probleme : Systeme sonorisation sur-utilise" << endl;
            } else if (nomSalle.find("Bureau") != string::npos) {
                cout << "    Probleme : <<Eclairage/equipements allumes sans presence" << endl;
            } else if (nomSalle.find("TD") != string::npos || nomSalle.find("TP") != string::npos) {
                cout << "    Probleme : Videoprojecteur/eclairage allume inutilement" << endl;
            } else {
                cout << "    Probleme : Equipements energivores detectes" << endl;
            }
            cout << endl;
        }
    }

    pause();
}
void InterfaceUtilisateur::afficherDetailsSalle(){

    effacerEcran();
    afficherEnTete();
    cout << "\n DETAILS D'UNE SALLE" << endl;
    afficherSeparateur();

    cout << "IDs des salles disponibles : 101, 102, 103, 104, 105, 106" << endl;
    int id = demanderIdSalle();

    Salle* salle = campus->trouverSalleParId(id);

    if (salle) {
        effacerEcran();
        afficherEnTete();
        cout << "\n DETAILS - " << salle->getnom() << endl;
        afficherSeparateur();

        salle->afficher();
        cout << endl;
        salle->afficherCapteurs();

        cout << "\n INFORMATIONS ENERGETIQUES :" << endl;
        afficherSeparateur();
        cout << " Consommation : " << salle->calculer_energie_perdue() << " kWh/jour" << endl;
        cout << " Cout estime : " << (salle->calculer_energie_perdue() * 0.15) << " DT/jour" << endl;
        cout << " Gaspillage : " << (salle->detecter_gaspillage() ? "OUI " : "NON ") << endl;
        cout << " Capteurs actifs : " << (salle->aCapteurActif() ? "OUI " : "NON ") << endl;

    } else {
        cout << " Aucune salle trouvee avec l'ID " << id << endl;
    }
    pause();
}
void InterfaceUtilisateur::simulerNouvelleLecture(){
    effacerEcran();
    afficherEnTete();
    cout << "\n NOUVELLE SIMULATION" << endl;
    afficherSeparateur();

    cout << " Actualisation des donnees des capteurs..." << endl;

    campus->initialiserCampusTest();

    cout << "Donnees actualisees avec succes !" << endl;
    cout << "Les capteurs ont effectue de nouvelles lectures." << endl;

    pause();
}
void InterfaceUtilisateur::afficherStatistiques(){
effacerEcran();
    afficherEnTete();
    cout << "\n STATISTIQUES DU CAMPUS" << endl;
    afficherSeparateur();

    double consoTotale = campus->calculerConsoTotale();
    auto gaspilleuses = campus->detecterGaspillages();
    auto problemes = campus->getSallesAvecProblemes();
    double economie = campus->calculerEconomiePotentielle();

    cout << " Nombre total de salles : " << 6 << endl;
    cout << " Consommation totale : " << consoTotale << " kWh/jour" << endl;
    cout << " Cout quotidien : " << (consoTotale * 0.15) << " DT" << endl;
    cout << " Cout annuel : " << (consoTotale * 0.15 * 365) << " DT" << endl;
    cout << " Salles gaspilleuses : " << gaspilleuses.size() << endl;
    cout << " Salles sans surveillance : " << problemes.size() << endl;
    cout << " Economie potentielle : " << economie << " DT/an" << endl;

    cout << "\n REPARTITION PAR TYPE :" << endl;
    afficherSeparateur();
    cout << " Amphitheatres : 2 salles" << endl;
    cout << " Laboratoires : 2 salles" << endl;
    cout << " Salles de cours : 1 salle" << endl;
    cout << " Bureaux : 1 salle" << endl;

    pause();
}
void InterfaceUtilisateur::afficherToutesSalles(){
    effacerEcran();
    afficherEnTete();
    cout << "\n TOUTES LES SALLES DU CAMPUS" << endl;
    afficherSeparateur();

    campus->afficherToutesSalles();
    pause();
}

int InterfaceUtilisateur::demanderChoix(int min, int max) const{
    int choix;
    while (true) {
        cout << "Votre choix [" << min << "-" << max << "] : ";
        cin >> choix;

        if (cin.fail() || choix < min || choix > max) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Choix invalide !!! Veuillez reessayer." << endl;
        } else {
            cin.ignore();
            return choix;
        }
    }
}
int InterfaceUtilisateur::demanderIdSalle() const{
    int id;
    cout << "Entrez l'ID de la salle : ";
    cin >> id;
    cin.ignore();
    return id;
}

void InterfaceUtilisateur::exporterRapport() const {
    effacerEcran();
    afficherEnTete();
    cout << "\n EXPORT DU RAPPORT CAMPUS" << endl;
    afficherSeparateur();

    // 🎯 CRÉER LE NOM DE FICHIER AVEC TIMESTAMP
    time_t maintenant = time(nullptr);
    struct tm* tempsLocal = localtime(&maintenant);

    char nomFichier[100];
    strftime(nomFichier, sizeof(nomFichier),
             "Rapport_Campus_ISIMM_%Y%m%d_%H%M%S.txt", tempsLocal);

    // 🎯 OUVRIR LE FICHIER
    ofstream fichier(nomFichier);

    if (!fichier.is_open()) {
        cout << " Erreur : Impossible de creer le fichier " << nomFichier << endl;
        pause();
        return;
    }

    // 🎯 ÉCRIRE L'EN-TÊTE DU RAPPORT
    fichier << "==================================================" << endl;
    fichier << "        RAPPORT CAMPUS ISIMM - SMART CAMPUS" << endl;
    fichier << "==================================================" << endl;
    fichier << "Genere le : " << ctime(&maintenant);
    fichier << "==================================================" << endl << endl;

    // 🎯 STATISTIQUES GLOBALES
    double consoTotale = campus->calculerConsoTotale();
    auto gaspilleuses = campus->detecterGaspillages();
    auto problemes = campus->getSallesAvecProblemes();
    double economie = campus->calculerEconomiePotentielle();

    fichier << " STATISTIQUES GLOBALES" << endl;
    fichier << "------------------------" << endl;
    fichier << "• Nombre total de salles : 6" << endl;
    fichier << "• Consommation totale : " << fixed << setprecision(2) << consoTotale << " kWh/jour" << endl;
    fichier << "• Cout quotidien : " << (consoTotale * 0.15) << " DT" << endl;
    fichier << "• Cout annuel : " << (consoTotale * 0.15 * 365) << " DT" << endl;
    fichier << "• Salles gaspilleuses : " << gaspilleuses.size() << "/6" << endl;
    fichier << "• Salles sans surveillance : " << problemes.size() << "/6" << endl;
    fichier << "• Economie potentielle : " << economie << " DT/an" << endl << endl;

    // 🎯 DÉTAIL PAR SALLE
    fichier << " DETAIL PAR SALLE" << endl;
    fichier << "-------------------" << endl;

    for (int id = 101; id <= 106; id++) {
        Salle* salle = campus->trouverSalleParId(id);
        if (salle) {
            fichier << "Salle " << id << " - " << salle->getnom() << endl;
            fichier << "  • Capacite : " << salle->getcapacite() << " personnes" << endl;
            fichier << "  • Superficie : " << salle->getsuperficie() << " m²" << endl;
            fichier << "  • Consommation : " << salle->calculer_energie_perdue() << " kWh/jour" << endl;
            fichier << "  • Cout estime : " << (salle->calculer_energie_perdue() * 0.15) << " DT/jour" << endl;
            fichier << "  • Gaspillage : " << (salle->detecter_gaspillage() ? "OUI" : "NON") << endl;
            fichier << "  • Capteurs actifs : " << (salle->aCapteurActif() ? "OUI" : "NON") << endl;

            // Détail des capteurs
            auto capteurs = salle->getCapteurs();
            if (!capteurs.empty()) {
                fichier << "  • Capteurs installes : " << capteurs.size() << endl;
                for (auto capteur : capteurs) {
                    fichier << "    - ID " << capteur->getid() << " : "
                           << capteur->getetat() << " → Donnee: "
                           << capteur->lireDonnee() << endl;
                }
            }
            fichier << endl;
        }
    }

    // 🎯 SALLES GASPILLEUSES (DÉTAIL)
    if (!gaspilleuses.empty()) {
        fichier << " SALLES GASPILLEUSES - ANALYSE DETAILLEE" << endl;
        fichier << "-----------------------------------------" << endl;

        for (size_t i = 0; i < gaspilleuses.size(); i++) {
            auto salle = gaspilleuses[i];
            fichier << i+1 << ". " << salle->getnom() << " (ID: " << salle->getid() << ")" << endl;
            fichier << "   • Consommation : " << salle->calculer_energie_perdue() << " kWh/jour" << endl;
            fichier << "   • Cout supplementaire : " << (salle->calculer_energie_perdue() * 0.3 * 0.15) << " DT/jour" << endl;

            // Type de problème selon le nom de la salle
            string nomSalle = salle->getnom();
            if (nomSalle.find("Labo") != string::npos) {
                fichier << "   • Problème : Serveur/ordinateurs allumes sans utilisation optimale" << endl;
            } else if (nomSalle.find("Amphi") != string::npos) {
                fichier << "   • Probleme : Systeme sonorisation/eclairage sur-utilise" << endl;
            } else if (nomSalle.find("Bureau") != string::npos) {
                fichier << "   • Probleme : Eclairage/equipements allumes sans presence" << endl;
            } else {
                fichier << "   • Probleme : Equipements energivores detectes" << endl;
            }
            fichier << endl;
        }
    }

    // 🎯 RECOMMANDATIONS
    fichier << " RECOMMANDATIONS" << endl;
    fichier << "------------------" << endl;
    fichier << "1. Optimiser l'eclairage avec des detecteurs de presence" << endl;
    fichier << "2. Programmer l'extinction automatique des equipements" << endl;
    fichier << "3. Sensibiliser le personnel aux economies d'energie" << endl;
    fichier << "4. Maintenance réguliere des systèmes de climatisation" << endl;
    fichier << "5. Etude d'optimisation pour les salles les plus consommatrices" << endl << endl;

    fichier << "==================================================" << endl;
    fichier << "           FIN DU RAPPORT - ISIMM CAMPUS" << endl;
    fichier << "==================================================" << endl;

    // 🎯 FERMER LE FICHIER
    fichier.close();

    cout << " Rapport exporte avec succes !" << endl;
    cout << "Fichier : " << nomFichier << endl;
    cout << " Emplacement : Dans le dossier de votre projet" << endl;
    cout << " Format : Fichier texte lisible" << endl << endl;

    cout << " CONTENU DU RAPPORT :" << endl;
    cout << "  * Statistiques globales du campus" << endl;
    cout << "  * Detail complet de chaque salle" << endl;
    cout << "  * Analyse des salles gaspilleuses" << endl;
    cout << "  * Recommandations d'optimisation" << endl;

    pause();
}
