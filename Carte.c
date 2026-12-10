//
//

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "Carte.h"


/** faccio le righe da 4 carte per evitare incompatibilità con grandezze di monitor eccettera
        Per farlo prendo il numero delle carte e lo divido per 4 , ed essendo un intero mi darà come risultato quante righe
        da 4 carte dovranno esserci (8 carte 2 righe .... 3 carte 0 righe)
        Nel caso ci sarà una riga completa da fare , partirà il for , altrimenti non partirà in quanto dovrò stampare meno di 4 carte e ossia 0 righe (complete)
        Per stampare invece le carte di una riga non completa
        faccio il modulo di N_carte di 4 , quindi di una riga completa e grazie al resto che mi da capisco il numero di carte rimanenti nel caso non sia
        una riga completa.
        (8 carte,2 righe , resto = 0 , quindi nessuna carta avanza dopo la riga ...... 7 carte , 1 riga e il modulo darà resto 3 , quindi 3 carte da stampare)
        cosa faccio nel caso ci sia resto . stampo le restanti carte con la medesima funzione**/
void StampaRigaCarte(int ncarte, int i_partenza, Carta *carte)
{

    /** stampo il numero sopra la carta sempre con +1 perchè non mi piace avere una carta in posizione 0
     * il for parte da 0 e arriva fino a 0 + 4 -1 , quindi stampa 0 1 2 3 carte (4 in totale)
    **/
    for (int i = i_partenza; i < i_partenza+ncarte; ++i)
    {
        printf("     [%d]\t",i+1);
    }
    printf("\n");

    //stampo in primo e ultimo indice le linee (tetto e pavimento della carta)
    for (int j = 0; j < ALTEZZACARTE; ++j)
    {
        if(j == 0 || j == ALTEZZACARTE-1)
        {
            for (int i = i_partenza; i < i_partenza+ncarte; ++i)
            {
                //in base a che tipologia di carta lo stampo di un colore insta - special marrone e arma - effect in blu
                switch (carte[i].tipoCarta){
                    case ISTANTANEA:
                    case ISTANTANEA_SPECIALE:
                        printf(MARRONE);
                        break;
                    case ARMA:
                    case EFFETTO:
                        printf(BLU);
                        break;
                }
                StampaLinee();
                printf(RIPRISTINA);
            }
        }
        //stampo il nome della carta
        else if(j == 1)
        {
            for (int i = i_partenza; i < i_partenza+ncarte; ++i)
            {
                StampaNome(carte[i]);
            }
        }
        //stampo il tipo
        else if(j == 2){
            for (int i = i_partenza; i < i_partenza+ncarte; ++i)
            {
                switch (carte[i].tipoCarta){
                    case ISTANTANEA:
                    case ISTANTANEA_SPECIALE:
                        printf(MARRONE);
                        break;
                    case ARMA:
                    case EFFETTO:
                        printf(BLU);
                        break;
                }
                StampaTipo(carte[i]);
                printf(RIPRISTINA);
            }
        }
        //in questa riga stampo i bordi
        else if(j > 1  &&  j < ALTEZZACARTE-2)
        {
            for (int i = i_partenza; i < i_partenza+ncarte; ++i)
            {
                switch (carte[i].tipoCarta){
                    case ISTANTANEA:
                    case ISTANTANEA_SPECIALE:
                        printf(MARRONE);
                        break;
                    case ARMA:
                    case EFFETTO:
                        printf(BLU);
                        break;
                }
                StampaBordi();
                printf(RIPRISTINA);
            }
        }
        //stampo la penultima riga per stampare il seme e il numero
        else if(j == ALTEZZACARTE-2)
        {
            for (int i = i_partenza; i < i_partenza+ncarte; ++i)
            {
                StampaNumSeme(carte[i]);
            }
        }
        printf("\n");
    }
}
void StampaLinee()
{
    //primo indice stampa + negli altri -
    // e nel penultimo ancora più cosi faccio la linea +------------+

    for (int i = 0; i < LARGHEZZA_CARTA; ++i)
    {
        if(i == 0){
            printf("+");
        }
        else if (i > 0 && i < LARGHEZZA_CARTA-1)
        {
            printf("-");
        }
        else
        {
            printf("+\t");
        }
    }
}
void StampaBordi()
{
    //stampa in indice 0 e a fine righa | , negli altri tutto spazi vuoti
    for (int i = 0; i < LARGHEZZA_CARTA; ++i)
    {
        if(i == 0)
        {
            printf("|");
        }
        else if (i > 0 && i < LARGHEZZA_CARTA-1)
        {
            printf(" ");
        }
        else
        {
            printf("|\t");
        }
    }
}
void StampaNumSeme(Carta carta)
{
    /** Nelle variabili tipo char , in base a un numero corrisponde un simbolo nella tabella ascii
    ( credo spiegazione un pò iutile in quanto lo sapete già ma bho precisione)
     quindi faccio cambiare il valore
    di char simbolo (che sarà poi il simbolo che compare) per fare in modo che corrisponda ai semi delle carte
    e per farlo sommo alle enumerazioni 3 ogni volta,
    che casualmente le fa corrispondere ai simboli dei semi delle carte in ascii **/

    char simbolo= 0;

    switch (carta.seme)
    {
        case CUORI:
            simbolo = CUORI+ENUMTOASCII;
            break;
        case QUADRI:
            simbolo = QUADRI+ENUMTOASCII;
            break;
        case FIORI:
            simbolo = FIORI+ENUMTOASCII;
            break;
        case PICCHE:
            simbolo = PICCHE+ENUMTOASCII;
            break;
    }

    /**questa parte serve per stampare la penultima riga , quella in cui stampo Numero della carta e simbolo(seme)
    il for viene eseguito per Larghezzacarta .
    All'indice 0 devo mettere Il muretto | ,
    al secondo serve uno spazio
    e al terzo mi serve stampare il numero ,  in questo caso ho fatto un controllo aggiuntivo
    quello che , se il numero è a due cifre , allora toglie uno spazio (senò fa uno spazio avanti e si sminchiano tutte)**/

    for (int i = 0; i < LARGHEZZA_CARTA; ++i)
    {
        if(i == 0)
        {
            switch (carta.tipoCarta)
            {
                case ISTANTANEA:
                case ISTANTANEA_SPECIALE:
                    printf(MARRONE);
                    break;
                case ARMA:
                case EFFETTO:
                    printf(BLU);
                    break;
            }
            printf("|");
            printf(RIPRISTINA);
        }
        else if(i == 1)
        {
            printf(" ");
        }
        else if(i == 2)
        {
            //riempie i  2,3 (nel caso in cui il numero sia da due tolgo uno spazio)
            if(carta.numero > 9)
            {
                printf("%d", carta.numero);
            }
            else
            {
                printf("%d ", carta.numero);
            }
        }
        else if (i > 3 && i < LARGHEZZA_CARTA-4)    //riempie da indice 4 a indice 8 di spazi vuoti
        {
            printf(" ");
        }
        else if(i == LARGHEZZA_CARTA-4)
        {
            //riempie LARGHEZZA_CARTA-4 -> indice 9 e indice 10 e ci mette il simbolo (ho messo 9-10 perche i simboli dei semi
            //occupano più di un carattere nel terminale)
            switch (carta.seme){
                case CUORI:
                case QUADRI:
                    printf(ROSSO);
                    break;
                case PICCHE:
                case FIORI:
                    printf(MAGAGENTA);
                    break;
            }
            printf(" %c", simbolo);
            printf(RIPRISTINA);
        }
        else if(i == LARGHEZZA_CARTA-2)
        {
            //spazio vuoto dopo il simbolo
            printf(" ");
        }
        else if (i == LARGHEZZA_CARTA-1)
        {
            //qui controllo nell'ultimo indice e ci metto il muretto (il meno 1 perchè il for va da 0 a larghezza-1)
            switch (carta.tipoCarta){
                case ISTANTANEA:
                case ISTANTANEA_SPECIALE:
                    printf(MARRONE);
                    break;
                case ARMA:
                case EFFETTO:
                    printf(BLU);
                    break;
            }
            printf("|\t");
            printf(RIPRISTINA);
        }
    }

}
void StampaNome(Carta carta)
{
    for (int i = 0; i < LARGHEZZA_CARTA; ++i)
    {
        //muretto al primo indice
        if(i == 0)
        {
            switch (carta.tipoCarta){
                case ISTANTANEA:
                case ISTANTANEA_SPECIALE:
                    printf(MARRONE);
                    break;
                case ARMA:
                case EFFETTO:
                    printf(BLU);
                    break;
            }
            printf("|");
            printf(RIPRISTINA);
        }
            /**Qui controllo all'indice 1 e stampo il nome della carta
             * inoltre faccio aumentare l'indice fino alla fine della parola - 1 in quanto va da 0 a 13
             * cosi se la parola è "bang!" i arriva a i = 5 e posso effetivamente mettere gli spazi dopo la
             * parola*/
        else if (i == 1)
        {
            printf("%s", carta.nome);
            i+=strlen(carta.nome)-1;
        }
            //dopo la parola e 1 prima della fine tutti spazi
        else if (i > 1 && i < LARGHEZZA_CARTA-1)
        {
            printf(" ");
        }
        else
        {
            //rimane solo la fine e ci mette il muretto
            switch (carta.tipoCarta){
                case ISTANTANEA:
                case ISTANTANEA_SPECIALE:
                    printf(MARRONE);
                    break;
                case ARMA:
                case EFFETTO:
                    printf(BLU);
                    break;
            }
            printf("|\t");
            printf(RIPRISTINA);
        }
    }
}
void StampaTipo(Carta carta)
{
    char *tipo;

    switch (carta.tipoCarta) {
        case ISTANTANEA:
            tipo = CARDISTANT;
            break;
        case ISTANTANEA_SPECIALE:
            tipo = CARDSPECIAL;
            break;
        case ARMA:
            tipo = CARDWEAPON;
            break;
        case EFFETTO:
            tipo = CARDEFFECT;
            break;
    }
    for (int i = 0; i < LARGHEZZA_CARTA; ++i)
    {
        if(i == 0 || i == LARGHEZZA_CARTA-1)
        {
            printf("|");
        }
        else if (i == 1){

            printf("%s", tipo);
            i+=strlen(tipo)-1;
        }
        else
        {
            printf(" ");
        }
    }
    printf("\t");

}