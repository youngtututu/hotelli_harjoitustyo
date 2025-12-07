

#ifndef FUNKTIOT_H
#define FUNKTIOT_H

#include <iostream>
#include <fstream>
#include <string>

using namespace std;


extern int huonemaara;

int vapaat();
void asukasmaara();
void valikko();
void tee_varaus();
void varausHaku();
int luo_numero();
void varausTallennus(const struct Varaus& v);
struct Varaus;

#endif