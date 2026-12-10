//
//

#include "EffectCarte.h"

void Diligenza(Giocatore *giocatore,Mazzo *mazzo,int Tu)
{
    for (int i = 0; i < DILIGENZA; ++i)
    {
        PescaScarta(mazzo,&giocatore[Tu].mano);
    }
    printf("%s pesca %d carte",giocatore[Tu].nomeUtente,DILIGENZA);
}
int BersaglioBang(Giocatore *giocatore, int nplayer,int Tu)
{
    int Bersaglio ;
    do
    {
        printf("Scegli il giocatore da sparare! ->");
        scanf("%d",&Bersaglio);
        Bersaglio--;

        if(Bersaglio < 0 || Bersaglio > nplayer - 1  ||  giocatore[Tu].Gittata  <  Distanza(Bersaglio,Tu,nplayer) || Bersaglio == Tu)
        {
            printf("Bersaglio non valido riprova! (Controlla bene) \n");
        }

    } while (Bersaglio < 0 || Bersaglio > nplayer - 1 || giocatore[Tu].Gittata  <  Distanza(Bersaglio,Tu,nplayer) || Bersaglio == Tu );

    return Bersaglio;
}
int TrovaMancato(Giocatore *giocatore,int Bersaglio)
{
    int mancato = 0 ;
    for (int i = 0; i < giocatore[Bersaglio].mano.Numerocarte; ++i)
    {
        if (strcmp(giocatore[Bersaglio].mano.carte[i].nome, STRINGMANCATO) == STRINGUGUALE)
        {
            mancato = i;
        }
    }
    return mancato;
}
void Bang(Giocatore *giocatore,Mazzo *mazzoscarti,int Bersaglio,int Tu,int NumCartaScelta)
{
    int nmancati = 0;
    for (int i = 0; i < giocatore[Bersaglio].mano.Numerocarte; ++i)
    {
        if (strcmp(giocatore[Bersaglio].mano.carte[i].nome, STRINGMANCATO) == STRINGUGUALE)
        {
            nmancati++;
        }
    }

    if(nmancati == 0)
    {
        printf("%s viene hittato da un cecco e perde una vita\n",giocatore[Bersaglio].nomeUtente);
        giocatore[Bersaglio].pallottole--;
        //scarti il bang
        ScartaCartaUsata(&giocatore[Tu].mano,mazzoscarti,NumCartaScelta);
    }
    else
    {
        printf("%s potrebbe avere un mancato in mano passagli il dispositivo! Desideri utilizzarlo ",giocatore[Bersaglio].nomeUtente);
        if(Risp() == RISPSI)
        {
            //scarti il mancato(indice usi Trovamancato) e il bang
            ScartaCartaUsata(&giocatore[Tu].mano,mazzoscarti,NumCartaScelta);
            ScartaCartaUsata(&giocatore[Bersaglio].mano,mazzoscarti, TrovaMancato(giocatore,Bersaglio));
        }
        else
        {
            printf("%s viene hittato da un cecco e perde una vita\n",giocatore[Bersaglio].nomeUtente);
            giocatore[Bersaglio].pallottole--;
            //scarti il bang
            ScartaCartaUsata(&giocatore[Tu].mano,mazzoscarti,NumCartaScelta);
        }

    }

    for (int i = 0; i < giocatore[Bersaglio].mano.Numerocarte; ++i)
    {
        if(giocatore[Bersaglio].pallottole == MORTO && strcmp(giocatore[Bersaglio].mano.carte[i].nome,STRINGBIRRA) == STRINGUGUALE)
        {
            printf("%s aveva una birra in mano e si salva in corner!\n",giocatore[Bersaglio].nomeUtente);
            giocatore[Bersaglio].pallottole++;
        }
    }

}
void Birra(Giocatore *giocatore)
{
    if (giocatore->ruolo == SCERIFFO)
    {
        if(giocatore->pallottole < VITESCERIFFO)
        {
            printf("%s sdrunca il birrozzo e si cura di 1\n",giocatore->nomeUtente);
            giocatore->pallottole++;
        }
        else
        {
            printf("%s non puoi curarti seno' superi il numero massimo di vite che hai!\n",giocatore->nomeUtente);
        }
    }
    else
    {
        if(giocatore->pallottole < VITENORMALI)
        {
            printf("%s sdrunca il birrozzo e si cura di 1\n",giocatore->nomeUtente);
            giocatore->pallottole++;
        }
        else
        {
            printf("%s non puoi curarti seno' superi il numero massimo di vite che hai!\n",giocatore->nomeUtente);
        }
    }
}
void Saloon(Giocatore *giocatore,int nplayer)
{
    for (int i = 0; i < nplayer; ++i)
    {
        Birra(&giocatore[i]);
    }

}
void WellsFargo(Giocatore *giocatore,Mazzo *mazzo,int Tu)
{
    for (int i = 0; i < WELLSFARGO; ++i)
    {
        PescaScarta(mazzo,&giocatore[Tu].mano);
    }
    printf("%s pesca %d carte",giocatore[Tu].nomeUtente,WELLSFARGO);
}
