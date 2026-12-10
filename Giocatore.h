//
//

#ifndef INC_1_BANG__1_KILL_GIOCATORE_H
#define INC_1_BANG__1_KILL_GIOCATORE_H

//librerie
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "Mazzo.h"
#include "Carte.h"

//-----------------------------------------------------------------------------------
//define
#define MAX_LUNGHEZZA_NOME_UTENTE 50
#define VITESCERIFFO 5
#define VITENORMALI 4

#define MINIMOPLAYER 4
#define MASSIMOPLAYER 7

#define MORTO 0

#define RISPSI 's'
//Controlli
#define CHARMIN 32
#define CHARMAX 126

//define per le azioni
#define GIOCACARTE 1
#define FINETURNO 2
#define CHIUDIGAMES 3

//PrintfDatiPlayer
#define MAXCHAR 120
#define DATIRIGHE 4
//------------------------------------------------------------------------------------
//strutture

typedef enum {SCERIFFO,VICE_SCERIFFO,FUORILEGGE,RINNEGATO,RUOLONULLO}Ruolo;
/**Creo l'enumerazione per il signor luca con i nomi dei ruoli (l'ultimo mi servirà per un controllo non intacca in alcun modo il codice)**/

typedef struct
{
    char nomeUtente[MAX_LUNGHEZZA_NOME_UTENTE+1];
    int pallottole;                                                        /**indicano le vite**/
    int Gittata;                                                            /**Gittata**/

    Ruolo ruolo;                                                            /**Ruolo giocatore**/

    Mazzo mano;                                                            /**Carte nella mano del giocatore **/
    Mazzo Carteincampo;                                                    /**Carte nel campo del giocatore**/

}Giocatore;
//-------------------------------------------------------------------------------------------------------
//subroutine

Giocatore *Players(Giocatore *giocatore,int nplayer);
void Vite(Giocatore *giocatore,int nplayer);
void Ruoli(Giocatore *giocatore,int nplayer);
void Gittata(Giocatore *giocatore,int nplayer);
void OrdinaGiocatore(Giocatore *giocatore,int nplayer);

void Mostramano(Giocatore *giocatore,int i);
void MostraDatiGiocatori(Giocatore *giocatore,int nplayer,int Tu);

int Distanza(int Bersaglio,int Tu,int nplayer);
void MostraDistanza(int Bersaglio,int Tu,int nplayer);

void Pescaprimoturno(Giocatore *giocatore,int nplayer,Mazzo *mazzo);
void AzioneScelta(Giocatore *giocatore ,Mazzo *mazzopesca,Mazzo *mazzoscarti, int azione , int Tu,int nplayer);
void CartaGiocata(Giocatore *giocatore,Mazzo *mazzo,Mazzo *mazzoscarti,int NumCartaScelta, int Tu,int nplayer);

bool FineGioco(Giocatore *giocatore,int nplayer);
bool Controllonome(Giocatore *giocatore);

char Risp();
//----------------------------------------------------------------------------------------------------------

#endif //INC_1_BANG__1_KILL_GIOCATORE_H
