//
// Created by Oliwier Jaworski on 09/03/2026.
//
#include "TCup.h"
#include <vector>
using namespace std;

void TCup::add(TSubstance substance, double volume_in_ml) {

    for (int i = 0; i < substances.size(); i++) {

        if (substances[i].get_name() == substance.get_name()) {

            volumes[i] = volumes[i] + volume_in_ml / 1e6;
            return;
        }
    }

    substances.push_back(substance);
    // volumes.push_back(volume_in_ml / 1000 / 1000);
    volumes.push_back(volume_in_ml / 1e6);
}

void TCup::add(std::string name, double volume_in_ml) // implementujemy kolejny raz, bo mamy 2 opcje na dodanie do kubka
{
    int _id = get_substance_id(name);

    if (_id >= 0) {
        this->add(substancje[_id], volume_in_ml); // potwierdzenie jakby, ze wywolujemy inna metode z tej samej klasy
    }
}

void TCup::addPercVol(std:: string name, double percent) {

    double perc = percent / 100; // zeby miec np 0,2
    double Vdol;

    double Vob = totalV();
    cout << "Total volume before is " << Vob << "ml\n";

    if (percent > 0 && percent < 100) {
        int _id = get_substance_id(name);

        if (_id >= 0) {
            for (int i = 0; i < substances.size(); i++) {

                if (substances[i].get_name() == substancje[_id].get_name()) {

                    Vdol = (perc*Vob - volumes[i]*1e6) / (1 - perc);
                    volumes[i] = volumes[i] + Vdol/1e6;

                    cout << "Added volume for " << substances[i].get_name() << " is " << Vdol << "ml\n";
                    return;
                }
            }


            // Jeśli jeszcze nie mamy podanej substancji w kubku
            Vdol = (perc * Vob) / (1 - perc);

            substances.push_back(substancje[_id]);
            // volumes.push_back(volume_in_ml / 1000 / 1000);
            volumes.push_back(Vdol / 1e6);
        }
    } else cout << "Wrong input\n";
}


void TCup::addPercMass(std:: string name, double percent) {

    double perc = percent / 100; // zeby miec np 0,2
    double Mdod;        // Masa którą będziemy dodawać

    double Mtot = totalM();
    cout << "\nTotal mass before is " << Mtot << "\n";


    if (percent > 0 && percent < 100) {
        int _id = get_substance_id(name);

        if (_id >= 0) {
            for (int i = 0; i < substances.size(); i++) {

                if (substances[i].get_name() == substancje[_id].get_name()) {

                    Mdod = (perc*Mtot - (substances[i].get_ro() * volumes[i] * 1000)) / (1 - perc);
                    volumes[i] = volumes[i] + Mdod/(1000*substances[i].get_ro());

                    cout << "Added mass for " << substances[i].get_name() << " is " << Mdod << "g\n";
                    return;
                }
            }

            // Jeśli jeszcze nie mamy podanej substancji w kubku
            Mdod = (perc * Mtot) / (1 - perc);

            substances.push_back(substancje[_id]);
            // volumes.push_back(volume_in_ml / 1000 / 1000);
            volumes.push_back(Mdod/(1000*substances[_id].get_ro()));
        }
    } else cout << "Wrong input\n";
}



void TCup::transfer(TCup* targetCup, double percent) {

    double maxCupV = 600;
    double perc = percent / 100;

    double VobTR = targetCup->totalV();
    double Vob = totalV();

    double Vdost = maxCupV - VobTR;
    double Vprzel = Vob * perc;

    if (Vdost >= Vprzel) {
        for (int i = 0; i < substances.size(); i++) {

            targetCup->add(substances[i], volumes[i]*perc*1e6); // dodawanie tej ilości do wskazanego kubka

            // trzeba jeszcze usunąć to co wylaliśmy
            volumes[i] -= volumes[i]*perc;
        }
    } else {
        // wlewamy tylko tyle, ile wejdzie
        double percPrzel = Vdost/Vprzel;
        cout << "\nWe can transfer only " << percPrzel*100 << "% of selected amount, which is " << perc*percPrzel*100 << "% of that cup\n";

        for (int i = 0; i < substances.size(); i++) {

            targetCup->add(substances[i], volumes[i]*perc*percPrzel*1e6);

            volumes[i] -= volumes[i]*perc*percPrzel;
        }
    }
}

int TCup::get_substance_id(string name) {

    int count = substancje.size();
    int _id = -1;   // poczatkowo dajemy -1 jako odpowiednik nie znaleziono, nie ma
    bool run = true; // bool obsługuje wartości true lub false

    while (run) {

        _id += 1;
        string sub_name = substancje[_id].get_name();

        if (sub_name == name) run = false; // jesli znajdziemy, to mozemy przerwac petle while

        if ((_id + 1 == count) and (run == true)) { // jesli dojdziemy do konca i wczesniej nic nie przerwalo

            cout << "Nie znaleziono plynu o podanej nazwie: \"" << name << "\"!\n";
            run = false;    // przerywamy ale bez dopasowania:c
            _id = -1;
        }
    }
    return _id; // zwracamy id szukanej cieczy, lub -1 jesli nie znajdziemy takowej
}


double TCup::totalV() {
    double Vtot = 0;
    for (int j = 0; j < volumes.size(); j++) {
        Vtot = Vtot + volumes[j];
    }
    return Vtot * 1e6;
}

double TCup::totalM() {
    double Mtot = 0;
    for (int i = 0; i < volumes.size(); i++) {
        Mtot = Mtot + volumes[i]*substances[i].get_ro()*1000;
    }
    return Mtot;
}

void TCup::show() {
    cout << "\n";

    int count = substances.size();
    for (int i = 0; i < count; i++) {
        double mass = substances[i].get_ro() * volumes[i] * 1000;   // gramy
        cout << substances[i].get_name()
            << "; volume: " << volumes[i] * 1e6 << "ml"
            << "; mass: " << mass << " g" << endl;
    }

    print_coe_vol();
    print_coe_mass();
    cout << endl;
}

// Współczynniki
void TCup::print_coe_vol() {
    cout << "\n Volume coe: ";

    double VolSum = totalV();

    for (int j = 0; j < volumes.size(); j++) {
        double VolCoe = volumes[j] * 1e6 / VolSum;
        cout << " \nVol Coe for " << substances[j].get_name() << " is " << VolCoe;
    }
}

void TCup::print_coe_mass() {
    cout << "\n Mass coe: ";

    double MassSum = totalM();

    for (int j = 0; j < substances.size(); j++) {
        double MassCoe = substances[j].get_ro() * volumes[j] * 1000 / MassSum;
        cout << " \nMass Coe for " << substances[j].get_name() << " is " << MassCoe;
    }
}