//
//

#include "Mazzo.h"

//Creo il mazzo base
Mazzo *Creamazzopesca(Mazzo *mazzo)
{
    /** Dichiarazioni delle variabili e allocazioni**/
    int conta=0;
    Carta carta;
    mazzo = (Mazzo*) malloc(sizeof (Mazzo)*1);
    mazzo->carte = (Carta *) malloc(sizeof(Carta)*1);

    /**------------------------------**/

    mazzo->tipoMazzo = MAZZO_PESCA;

    FILE *fp = NULL;
    fp = fopen("mazzo_bang.txt","r");           /**apertura file in lettura **/
    if (fp == NULL)
    {
        printf("errore nell'apertura del file !\n");
        exit(1);
    }

    /** while che si ripete ogni volta che trova i 4 tipi di valori da leggere (faccio anche vari controlli sul file ) **/
    while (fscanf(fp,"%d %d %d %s\n" , &carta.tipoCarta , &carta.numero ,&carta.seme , carta.nome ) == COMPONENTICARTA)
    {
        if (carta.tipoCarta <1 || carta.tipoCarta>4)
        {
            printf("errore nel tipo della carta !\n");
            exit(4);
        }else if(carta.numero <1 || carta.numero > 13)
        {
            printf("errore nel numero della carta !\n");
            exit(4);
        }else if (carta.seme <0 || carta.seme >4)
        {
            printf("errore nel seme della carta !\n");
            exit(4);
        }else if(strlen(carta.nome) > MAX_LUNGHEZZA_NOME_CARTA)
        {
            printf("Errore nel nome dell carta! \n");
            exit(4);
        }
        else
        {
            /** Copio ogni volta la carta che c'era dentro il file dentro l'array dinamico **/
            mazzo->carte[conta] = carta;
            conta++;

            /** Uso il realloc per avere uno spazio nuovo di memoria **/
            mazzo->carte = (Carta *) realloc(mazzo->carte, (sizeof(Carta)) * (conta + 1));
        }
    }
    fclose(fp);                   /** chiusura file **/

    mazzo->Numerocarte = conta ;


    return mazzo;
}
//Mischia mazzi
void Mischiamazzo (Mazzo *mazzo)
{
    /** [Detto in poche parole scambio le carte di posizione per n volte]
 * In questa subroutine utilizzo un rand per ottenere un valore casuale nell'intervallo 0 a Grandezza del mazzoù
 * preso quest valore lo assegno a j che utilizzero come una posizione randomica (carta randomica nel mazzo )
 * copiero la prima carta del mazzo in una variabile copia e successivamente sempre nella prima posizione ci metterò la carta random usndo mazzo carte in posizione j
 * enper finire essendo che ora la posizione j è vuota ci rimettero la carta che avevo copiato**/

    /** dichiarazioni variabili**/
    Carta copia;
    int j;
    /*******/

    for (int i = 0; i < mazzo->Numerocarte; i++)
    {
        j = min + rand()% (mazzo->Numerocarte - min );      //qui non ho messo + 1 in modo tale da non sforare ed andare in posizione 80 che non esiste (ecco il problema delle faccine che uscivano)
        copia = mazzo->carte[i];
        mazzo->carte[i] = mazzo->carte[j];
        mazzo->carte[j] = copia;
    }

}
//lo posso utilizzare anche per scartare (pesco dalla mano e miro al mazzo scarto)
void PescaScarta(Mazzo *Mazzopesca,Mazzo *Mazzopuntato)
{
    /**Dato un mazzo da cui pescare e un mazzo in cui inserire la carta pescata ,
     * a quest'ultimo mazzo gli aggiungo uno spazio e lo realloco , poi copio
     * la carta dal mazzo pesca e da esso sottraggo -1 carta e lo realloco **/

    Mazzopuntato->Numerocarte++;
    Mazzopuntato->carte = (Carta*) realloc(Mazzopuntato->carte,sizeof (Carta)*Mazzopuntato->Numerocarte);

    Mazzopuntato->carte[Mazzopuntato->Numerocarte-1] = Mazzopesca->carte[Mazzopesca->Numerocarte-1];
    Mazzopesca->Numerocarte--;

    Mazzopesca->carte = (Carta*) realloc(Mazzopesca->carte,sizeof (Carta)*Mazzopesca->Numerocarte);
}
//Sposto la carta usata all'ultima posizione e poi uso scarta carta per scartarla
void ScartaCartaUsata( Mazzo *ManoGiocatore,Mazzo *MazzoScarti,int I_Carta)
{
    Carta copia;
    for (int i = I_Carta; i < ManoGiocatore->Numerocarte-1; ++i)
    {
        copia = ManoGiocatore->carte[i];
        ManoGiocatore->carte[i] = ManoGiocatore->carte[i+1]  ;
        ManoGiocatore->carte[i+1] = copia;
    }
    PescaScarta(ManoGiocatore,MazzoScarti);
}
//Stampo le carte nelle mani
void StampaMazzoCarte(Mazzo *mazzo)
{
    int MaxNumeroCarteRiga = mazzo->Numerocarte/MAXDIMRIGA;
    int GrandezzaUltimaRiga = mazzo->Numerocarte%MAXDIMRIGA;
    int i_partenza=0;

    printf("\n");

    for (int i = 0; i < MaxNumeroCarteRiga; ++i) {

        StampaRigaCarte(MAXDIMRIGA, i_partenza , mazzo->carte);
        printf("\n");

        i_partenza+=MAXDIMRIGA;
    }

    if(GrandezzaUltimaRiga != 0)
    {
        StampaRigaCarte( GrandezzaUltimaRiga, i_partenza ,mazzo->carte);
        printf("\n");
    }

    printf("\n");
}
