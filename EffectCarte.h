//
//

#ifndef INC_1_BANG__1_KILL_EFFECTCARTE_H
#define INC_1_BANG__1_KILL_EFFECTCARTE_H

//include e define
#include "Giocatore.h"
#include "Mazzo.h"
#include "Carte.h"

#define DILIGENZA 2
#define WELLSFARGO 3

//subroutine
void Diligenza(Giocatore *giocatore,Mazzo *mazzo,int Tu);
int BersaglioBang(Giocatore *giocatore,int nplayer,int Tu);
int TrovaMancato(Giocatore *giocatore,int Bersaglio);
void Bang(Giocatore *giocatore,Mazzo *mazzoscarti,int Bersaglio,int Tu,int NumCartaScelta);
void Birra(Giocatore *giocatore);
void Saloon(Giocatore *giocatore,int nplayer);
void WellsFargo(Giocatore *giocatore,Mazzo *mazzo,int Tu);


#endif //INC_1_BANG__1_KILL_EFFECTCARTE_H
