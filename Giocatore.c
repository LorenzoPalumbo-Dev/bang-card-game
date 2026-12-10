//
//

#include "Giocatore.h"
#include "EffectCarte.h"

//Generico per qualsiasi risposta con si o no come risultato
char Risp()
{
    char risposta;

    do
    {
        printf("[s/n]->");
        scanf(" %c",&risposta);

        if(risposta != RISPSI && risposta != 'n')
        {
            printf("Carattere non valido riprova!\n");
        }

    } while (risposta != RISPSI && risposta != 'n');

    return risposta;
}
//Inizzializzazione di tutti i giocatori
Giocatore *Players(Giocatore *giocatore,int nplayer)
{
    giocatore = (Giocatore*) calloc(nplayer , sizeof (Giocatore));
    if(giocatore == NULL)
    {
        printf("errore allocazione Players !\n");
        exit(5);
    }


    //Assegnamento dei nomi ai player con controllo sulla lunghezza
    printf("\nBenvenuti sul gioco Bang! incominciamo a darvi un nome ! \n");
    for (int i = 0; i < nplayer; ++i)
    {
        do {
            printf("giocatore %d\n",i+1);
            printf("Inserisci il nome->");
            scanf("%[^\n]s",giocatore[i].nomeUtente);
            getchar();
        }while (Controllonome(&giocatore[i]));
    }

    //distribuzione ruoli in modo casuale
    Ruoli(giocatore,nplayer);
    //distribuizioni vite in base ai ruoli
    Vite(giocatore,nplayer);
    //Gittata
    Gittata(giocatore,nplayer);
    //Ordino dallo sceriffo (che deve sempre iniziare per primo) perchè mi viene comodo
    OrdinaGiocatore(giocatore,nplayer);


    return giocatore;
}
//Controlli sul nome
bool Controllonome(Giocatore *giocatore)
{
    /**Attraverso alcuni controlli utilizzando i comandi per le stringhe/char controllo in modo dettagliato i nomi per evitare ambiguità
     * e nel caso il nome utilizza caratteri esterni a quelli "printabili" dall'ASCII lo fa re inserire (za warudo toki wo tomare)**/
    bool controllo = false;

    if(strlen(giocatore->nomeUtente) > MAX_LUNGHEZZA_NOME_UTENTE || strlen(giocatore->nomeUtente) == 0)
    {
        printf("Carattere non valido!\n");
        controllo = true;
    }
    else
    {
        for (int i = 0; i < strlen(giocatore->nomeUtente) && giocatore->nomeUtente[i] != '\0'; ++i)
        {
            if(giocatore->nomeUtente[i] < CHARMIN || giocatore->nomeUtente[i] > CHARMAX)
            {
                printf("Carattere non valido!\n");
                controllo = true;
                i = strlen(giocatore->nomeUtente);
            }
        }

    }

    return controllo;
}
//assegnamento dei ruoili
void Ruoli (Giocatore *giocatore,int nplayer)
{
    /** Dichiarazioni variabili e allocazioni dinamiche **/
    int j;
    Ruolo *ruolirand = (Ruolo*) malloc(sizeof (Ruolo)*nplayer);       /** questo array mi servirà per distribuire in modo casuale i ruoli**/

    /*************************************************************/

    /**In questo switch gli do il numero di player ed in base a questo numero come scritto nelle slide, ci saranno ,un certo numero e tipo di ruolo,
     * se si dovesse selezionare 7 player ,ci saranno tutte le combinazioni , se si dovessero scegliere 6 players
     * ci saranno tutte tranne l'aggiunta del 7 che sarebbe un vice sceriffo in più. ECC...
     **/

    switch (nplayer)
    {
        case MASSIMOPLAYER:
            ruolirand[6] = VICE_SCERIFFO;
        case 6:
            ruolirand[5] = FUORILEGGE ;
        case 5:
            ruolirand[4] = VICE_SCERIFFO ;
        case MINIMOPLAYER:
            ruolirand[0] = SCERIFFO,ruolirand[1] = RINNEGATO,ruolirand[2] = FUORILEGGE,ruolirand[3] = FUORILEGGE;
            break;
        default:
            printf("Erorre nell'assegnamento dei ruoli! \n");
            exit(3);
    }

    /**In questo for dopo aver preso una posizione casuale nell'array dei ruoli assegno i ruoli ai player stando attento a ogni ciclo che i ruoli non si possano
 * mai "sdoppiare" o essercene in più rispetto al regolamento sui player **/

    for (int i = 0; i < nplayer; ++i)
    {
        do
        {
            j = min + rand()%( (nplayer-1) - min + 1); //posizione RANDOM all'interno dell'array dei ruoli

            if (ruolirand[j] != RUOLONULLO ) //se trova un ruolo diverso da ruolonullo allora assegna il ruolo al giocatore
            {
                giocatore[i].ruolo = ruolirand[j];
                if(giocatore[i].ruolo == SCERIFFO)
                {
                    printf("\nLo sceriffo e' %s\n",giocatore[i].nomeUtente);
                }
            }

        } while (ruolirand[j] == RUOLONULLO);
        ruolirand[j] = RUOLONULLO;
    }

    free(ruolirand);
}
//Inizzializzazioni vite in base ai ruoli
void Vite(Giocatore *giocatore,int nplayer)
{
    for (int i = 0; i < nplayer; ++i) {
        switch (giocatore[i].ruolo)
        {
            case SCERIFFO : giocatore[i].pallottole = VITESCERIFFO ;
                break;
            case VICE_SCERIFFO :                                                    /** Qui assegno le vite in base ai ruoli grazie a uno switch a "cascata" **/
            case FUORILEGGE :
            case RINNEGATO: giocatore[i].pallottole = VITENORMALI;
                break;

            default:
                printf("Impossibile fuori da questo game ! (errore assegnamento vite) \n");     /**Piccoli controlli**/
                exit(2);
        }
    }

}
//Inizzializzazione Gittata
void Gittata(Giocatore *giocatore,int nplayer)
{
    for (int i = 0; i < nplayer; ++i)
    {
        giocatore[i].Gittata = 1;
    }
}
//Ordinamento in ordine di inserimento dei giocatori
void OrdinaGiocatore(Giocatore *giocatore,int nplayer)
{
    /**Trovo lo sceriffo , dopo averlo trovato lo metto in prima posizione di un array di tipo giocatore
     * e di conseguenza inserisco nell'array in ordine di digitazione quelli
     * successi , quelli prima dell'indice sceriffo gli prendo e gli insrisco dopo quelli successivi
     * attraverso un uso impeccabile di indici :') e qualche ora su un foglio di carta in palestra **/
    int I_Sceriffo=0;
    Giocatore *giocatorecopia = (Giocatore*) malloc(sizeof (Giocatore)*nplayer);

    for (int i = 0; i < nplayer; ++i)
    {
        if(giocatore[i].ruolo == SCERIFFO)
        {
            I_Sceriffo = i;
        }
    }
    for (int i = 0; i < nplayer; ++i)
    {
        //indice è maggiore di sceriffo allora prendo le ultime posizioni (compresa quello dello sceriffo) e le metto nel primo array
        //es : I-Sceriffo = 5 quando i >= 5 mettera prima lo sceriffo poi nel caso fara i6 - I-sceriffo5 = 1 e quindi indice i sarà quello dopo lo sceriffo
        if (i >= I_Sceriffo)
        {
            giocatorecopia[i - I_Sceriffo] = giocatore[i];
        }
        else
        {
            giocatorecopia[i + (nplayer - I_Sceriffo)] = giocatore[i];
        }
    }
    for (int i = 0; i < nplayer; ++i)
    {
        giocatore[i] = giocatorecopia[i];
    }
}
//Pesca al primo turno
void Pescaprimoturno(Giocatore *giocatore,int nplayer,Mazzo *mazzo)
{
    /**Attraverso questi due for alloco nel primo la mano di ogni giocatore
     * e nel secondo invece do ogni volta una carta partendo dalla cima del mazzo (80tesima carta) e diminuisco di 1 il numero di
     * carte nel mazzo e aumento di 1 la mano del giocatore che pesca**/
    for (int i = 0; i < nplayer ; ++i)
    {
        giocatore[i].mano.tipoMazzo = MAZZO_MANO_GIOCATORE;
        giocatore[i].mano.Numerocarte=0;
        giocatore[i].mano.carte = (Carta*) malloc(sizeof (Carta));

        for (int j = 0; j < giocatore[i].pallottole; ++j)
        {
            PescaScarta(mazzo,&giocatore[i].mano);
        }
    }

}
//Mostra mano giocatore
void Mostramano(Giocatore *giocatore,int i)
{
    printf("\nHai %d carte in mano : \n\n",giocatore[i].mano.Numerocarte);
    StampaMazzoCarte(&giocatore[i].mano);

}
//calcolo distanza
int Distanza(int Bersaglio,int Tu,int nplayer)
{
    int dist=0;
    if( abs(Bersaglio - Tu) < nplayer - abs(Bersaglio - Tu)){
        dist = abs(Bersaglio-Tu);
    }
    else
    {
        dist = nplayer - abs(Bersaglio-Tu);
    }
    return dist;
}
//Mostra distanza
void MostraDistanza(int Bersaglio,int Tu,int nplayer)
{
    if(Distanza(Bersaglio,Tu,nplayer) == 0)
    {
        printf("Distanza %d [TU]",Distanza(Bersaglio,Tu,nplayer));
    }
    else
    {
        printf("Distanza %d ",Distanza(Bersaglio,Tu,nplayer));
    }
}
/*
 bool FineGioco(Giocatore *giocatore,int nplayer)
{
   bool risultato = 1;
   for (int i = 0; i < nplayer; ++i)
   {
       if(giocatore[i].ruolo == SCERIFFO && giocatore[i].pallottole == MORTO)
       {
           for (int j = 0; j < nplayer; ++j)
           {
               if(giocatore[j].ruolo != RINNEGATO && giocatore[j].pallottole > MORTO)
               {
                   printf("Vincono i fuorilegge!");
                   return risultato;
               }
               else
               {
                   printf("Vince il rinnegato!");
               }
           }
       }

   }

}
 */
//Mostra tutti i dati sui giocatori
void MostraDatiGiocatori(Giocatore *giocatore,int nplayer,int Tu)
{
    int MaxNome = 0;

    for (int i = 0; i < nplayer; ++i)
    {
        if (strlen(giocatore[i].nomeUtente) > MaxNome)
        {
            MaxNome = strlen(giocatore[i].nomeUtente);
        }
    }

    for (int i = 0; i < nplayer; ++i)
    {
        for (int j = 0; j < DATIRIGHE; ++j)
        {
            if (j == 0)
            {
                for (int k = 0; k < MAXCHAR; ++k)
                {
                    printf("-");
                }
            }
            else if (j == 1)
            {
                printf("\nP.(%d)\t", i+1);
                printf("%s", giocatore[i].nomeUtente);
                for (int k = 0; k < MaxNome - strlen(giocatore[i].nomeUtente); ++k)
                {
                    printf(" ");
                }
                printf("\t\t");
                printf("Vite:%d",giocatore[i].pallottole);
                printf("\t\t");
                switch (giocatore[i].ruolo)
                {
                    case SCERIFFO:
                        printf(ROSSO);
                        printf("Sceriffo\t\t");
                        printf(RIPRISTINA);
                        break;
                    case VICE_SCERIFFO:
                        if(i == Tu)
                        {
                            printf("Vice_Sceriffo\t\t");
                        }
                        else
                        {
                            printf("Ruolo Sconosciuto\t");
                        }
                        break;
                    case FUORILEGGE:
                        if( i == Tu)
                        {
                            printf("Fuorilegge\t\t");
                        }
                        else
                        {
                            printf("Ruolo Sconosciuto\t");
                        }
                        break;
                    case RINNEGATO:
                        if( i == Tu)
                        {
                            printf("Rinnegato\t\t");
                        }
                        else
                        {
                            printf("Ruolo Sconosciuto\t");
                        }
                        break;
                    default:
                        printf("ruolo nullo!\n");
                        exit(3);
                }
                printf("\t");
                MostraDistanza(i,Tu,nplayer);
                printf("\t\t");
                printf("Gittata=%d",giocatore[Tu].Gittata);
            }
            else if (j == 2)
            {
                printf("\n\n");
                printf("In campo hai %d carte :",giocatore[i].Carteincampo.Numerocarte);
                StampaMazzoCarte(&giocatore[i].Carteincampo);
            }
            if(j == DATIRIGHE-1 && i == nplayer-1)
            {
                for (int k = 0; k < MAXCHAR; ++k)
                {
                    printf("-");
                }
            }

        }
        printf("\n");

    }
}
//Azione scelta da fara
void AzioneScelta(Giocatore *giocatore ,Mazzo *mazzopesca,Mazzo *mazzoscarti, int azione , int Tu,int nplayer)
{
    int NumCartaScelta;
    switch (azione)
    {
        case GIOCACARTE:

                do
                {
                    printf("\nChe carta desideri giocare?[");
                    for (int i = 0; i < giocatore[Tu].mano.Numerocarte; ++i)
                    {
                        if(giocatore[Tu].mano.Numerocarte - 1 == i)
                        {
                            printf("%d",i + 1 );
                        }
                        else
                        {
                            printf("%d,",i + 1 );
                        }
                    }
                    printf("] ->");
                    scanf("%d", &NumCartaScelta);
                    NumCartaScelta--;

                    if(NumCartaScelta < 0 || NumCartaScelta > giocatore[Tu].mano.Numerocarte - 1 )
                    {
                        printf("Carta inesistente riprova!\n");
                    }
                }while (NumCartaScelta < 0 || NumCartaScelta > giocatore[Tu].mano.Numerocarte - 1);
            CartaGiocata(giocatore,mazzopesca,mazzoscarti,NumCartaScelta,Tu,nplayer);
            getchar();
            break;

        case FINETURNO:
            break;

        case CHIUDIGAMES:
            printf("Salvando i dati.....\nChiusura del gioco......\nPremere invio per chiudere il gioco ");
            getchar();
            exit(5);
            break;

        default:
            printf("errore nell'azione!\n");

    }

}
//Carta giocata
void CartaGiocata(Giocatore *giocatore,Mazzo *mazzo,Mazzo *mazzoscarti,int NumCartaScelta,int Tu,int nplayer)
{
    if (strcmp(giocatore[Tu].mano.carte[NumCartaScelta].nome,STRINGBANG) == STRINGUGUALE)
    {
        //scarto all'interno
        Bang(giocatore,mazzoscarti,BersaglioBang(giocatore,nplayer,Tu),Tu,NumCartaScelta);
    }
    else if(strcmp(giocatore[Tu].mano.carte[NumCartaScelta].nome,STRINGBIRRA) == STRINGUGUALE)
    {
        //scarto all'interno
        Birra(&giocatore[Tu]);
    }
    else if(strcmp(giocatore[Tu].mano.carte[NumCartaScelta].nome,STRINGDILIGENZA) == STRINGUGUALE)
    {
        Diligenza(giocatore,mazzo,Tu);
        ScartaCartaUsata(&giocatore[Tu].mano,mazzoscarti,NumCartaScelta);
    }
    else if(strcmp(giocatore[Tu].mano.carte[NumCartaScelta].nome,STRINGWELLSFARGO) == STRINGUGUALE)
    {
        WellsFargo(giocatore,mazzo,Tu);
        ScartaCartaUsata(&giocatore[Tu].mano,mazzoscarti,NumCartaScelta);
    }
    else if(strcmp(giocatore[Tu].mano.carte[NumCartaScelta].nome,STRINGGATLING) == STRINGUGUALE)
    {

    }
    else if(strcmp(giocatore[Tu].mano.carte[NumCartaScelta].nome,STRINGSALOON) == STRINGUGUALE)
    {
        Saloon(giocatore,nplayer);
        ScartaCartaUsata(&giocatore[Tu].mano,mazzoscarti,NumCartaScelta);
    }
    else if(strcmp(giocatore[Tu].mano.carte[NumCartaScelta].nome,STRINGMANCATO) == STRINGUGUALE)
    {
        printf("Questa carta si puo' utilizzare solo quando qualcuno ti usa contro un bang!\n");
    }



}