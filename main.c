//Nome: Lorenzo Palumbo (l.palumbo2@studenti.unica.it)
// Matricola: 60/61/66376
// Tipologia progetto: Medio

//define e include
#include <stdio.h>
#include "Carte.h"                                      /** Dichiarazioni dei vari file header **/
#include "Mazzo.h"                                      /** I primi due servono per i vari tipi di mazzi e per le varie tipologie di carte **/
#include "Giocatore.h"

//subroutine
int AzioniDisponibili();
void CancellaTerminale();

/**Entry Point**/
int main()
{
    srand(time(NULL));       /**Inizializzo un seed casuale**/
    /**Dichiarazioni e allocazioni**/
    int nplayer , turno=0,azione=0;

    Mazzo *mazzo = NULL;                        //MAZZO PER PESCARE
    Mazzo *mazzo_scarti = NULL;                 //MAZZO DEGLI SCARTI
    Giocatore *giocatori = NULL;                //GIOCATORI

    mazzo_scarti = (Mazzo*) calloc(1,sizeof(Mazzo)*1);

    /*********/
    //chiedo il numero dei player che giocheranno e faccio controlli vari sul numero di player
    do
    {
        printf("Scrivi da quanti player sara' questa partita ! (da 4-7 player) -> ");
        scanf("%d",&nplayer);
        getchar();

        if(nplayer > MASSIMOPLAYER)
        {printf("Federico hai inserito troppi player riprova! \n");}
        else if (nplayer <MINIMOPLAYER)
        {printf("Luca hai inserito troppi pochi player riprova! \n");}

    } while (nplayer <MINIMOPLAYER || nplayer > MASSIMOPLAYER);

    //inizzializzo tutto quello inerente ai player vite(pallottole),carte nella mano al primo turno,ruoli,distanza ecc...
    giocatori = Players(giocatori,nplayer);
    //creo il mazzo e lo mischio
    mazzo = Creamazzopesca(mazzo);
    Mischiamazzo(mazzo);
    //Distribuzioni Carte nel primo turno
    Pescaprimoturno(giocatori,nplayer,mazzo);

//Incomincio i turni
    do
    {

        for (int i = 0; i < nplayer; ++i)
        {
            printf("\n{----- Turno %d -----}\n",turno+1);

            //mi serve ogni volta per rendere "Privato" un turno di un giocatore
            if(turno == 0)
            {
                printf("Premere invio quando si e' pronti , incominciera' lo sceriffo\n");
                getchar();
                CancellaTerminale();
            }
            else
            {
                printf("%s premi invio quando sei pronto a giocare!\n",giocatori[i].nomeUtente);
                getchar();
            }

            do {

            MostraDatiGiocatori(giocatori,nplayer,i);

            printf("\nTocca a %s , (%d pallottole)\n\n",giocatori[i].nomeUtente,giocatori[i].pallottole);

            Mostramano(giocatori,i);
            azione = AzioniDisponibili();
            AzioneScelta(giocatori,mazzo,mazzo_scarti,azione,i,nplayer);
            getchar();
            CancellaTerminale();
            } while (azione != FINETURNO);

            turno++;
        }

    } while (turno < 7);

    //libero memoria allocata
    free(mazzo->carte),free(mazzo), free(giocatori);

    /**Exit Point**/
    return 0;
}
int AzioniDisponibili()
{
    int azione;
    printf("\nScegli una mossa:\n"
           "Giocare una carta -> [1]\n"
           "Passare il turno -> [2]\n"
           "Chiudere il gioco -> [3]\n");

    do {
        printf("->");
        scanf("%d",&azione);
        getchar();
        if(azione < 1 || azione > 3)
        {
            printf("Azione inesistente riprovare!\n");
        }
    } while (azione < 1 || azione > 3);

    return azione;
}
void CancellaTerminale()
{
#ifdef _WIN64
    system("cls");
#elif __APPLE__
    system("clear");
#elif __linux__
    system("clear");
#endif
}