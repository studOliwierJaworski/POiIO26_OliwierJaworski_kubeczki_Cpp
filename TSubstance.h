//
// Created by Oliwier Jaworski on 09/03/2026.
//
#pragma once
#include <iostream>

// Klasa opisująca właściwosći pojedynczej substancji
class TSubstance {

    // Nazwa i gęstość są cechami obiektu
    std::string name;
    double ro;  // podawane w kg/m3

public:
    TSubstance(std::string name, double ro);    // Konstruktor - wykonywany przy wywołaniu na początku

    std::string get_name();
    double get_ro();
};

extern std::vector<TSubstance> substancje; // deklaracja zmiennej - informacja o istnieniu tylko, bez powoływania do zycia