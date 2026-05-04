#pragma once
#include <iostream>
#include <vector>

#include "TSubstance.h"

// Klasa opisujaca kubek
class TCup {

    std::vector<TSubstance> substances;
    std::vector<double> volumes;

public:
    void add(TSubstance substance, double volume_in_ml); // funkcjonalność wlewania kolejnych substancji
    void add(std::string name, double volume_in_ml); // nowa f. słuząca do dodawania substancji do kubka przy uźyciu nazwy cieczy
    // mozemy zachować tą samą nazwę przy add, bo mają rózne wejscia, więc kompilator sam ogarnie:D
    void addPercVol(std::string name, double percent);  // funkcjonalność dolania cieczy do poziomu określonego procenta objętości
    void addPercMass(std::string name, double percent); // // funkcjonalność dolania cieczy do poziomu określonego procenta masy
    void transfer(TCup* targetCup, double percent); // funkcjonalność przelewania między kubkami
    void show(); // funkcjonalność do wyświetlenia kilku podstawowych informacji o tym co mamy w kubku

private:
    void print_coe_vol();   // obliczanie współczynnika objętościowego udziału
    void print_coe_mass();  // obliczanie współczynnika masowego udziału
    int get_substance_id(std::string name); // wpisujemy nazwę, funkcja znajdzie nam id substancji
    double totalV();    // zliczanie całkowitej objętości w kubku
    double totalM();    // zliczanie całkowitej masy w kubku
};