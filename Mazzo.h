//
//

#ifndef INC_1_BANG__1_KILL_MAZZO_H

#define INC_1_BANG__1_KILL_MAZZO_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "Carte.h"


//---------------------------------------------------------------------------------------------------------------------------------------------------------
//Costanti

#define COMPONENTICARTA 4                                    /** l'ho usato per verificare che leggesse i 4 valori del file mazzobang **/
#define min 0

//---------------------------------------------------------------------------------------------------------------------------------------------------------
//strutture

typedef enum{MAZZO_PESCA,MAZZO_SCARTI,MAZZO_MANO_GIOCATORE,MAZZO_CARTE_GIOCATE}TipoMazzo;

typedef struct
{
    TipoMazzo tipoMazzo;
    int Numerocarte;                                                                      /** tipo di mazzi e numero di carte in quel tipo di mazzi **/
    Carta *carte;                                                                       /** array dinamico di carte **/
}Mazzo;

//--------------------------------------------------------------------------------------------------------------------------------------------------------
//Subroutine

Mazzo *Creamazzopesca(Mazzo *mazzo); /**funzione che mi consente di caricare un array dinamico di carte per creare il mazzo di pesca**/
void Mischiamazzo(Mazzo *mazzo);    /**come dice il nome mischia il mazzo , per farlo scambia i valori di due posizioni i e j **/
void PescaScarta(Mazzo *Mazzopesca,Mazzo *Mazzopuntato);
void ScartaCartaUsata(Mazzo *ManoGiocatore,Mazzo *MazzoScarti,int I_Carta);
void StampaMazzoCarte(Mazzo *mazzo);

//---------------------------------------------------------------------------------------------------------------------------------------------------------

#endif //INC_1_BANG__1_KILL_MAZZO_H
