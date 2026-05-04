//
// Created by Oliwier Jaworski on 09/03/2026.
//
#include <iostream>
#include <vector>
#include "TSubstance.h"
#include "TCup.h"

using namespace std;

int main() {

    cout << "Hello World!\n";

    TCup kubek1;
    cout << " Kubek 1\n";
    kubek1.add(substancje[0], 100);
    kubek1.add(substancje[1], 50);
    kubek1.add("oliwa", 40);
    kubek1.add("woda", 150);
    kubek1.addPercVol("oliwa", 40);
    kubek1.show();

    TCup kubek2;
    cout << "\n Kubek 2\n";
    kubek2.add(substancje[0], 120);
    kubek2.add("oliwa", 40);
    kubek2.addPercMass("oliwa", 35);
    kubek2.show();

    // Transfer i wyświetlenie nowych stanów kubeczków
    kubek2.transfer(&kubek1,80);
    kubek1.show();
    kubek2.show();
}