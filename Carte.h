//
//

#ifndef INC_1_BANG__1_KILL_CARTE_H

#define INC_1_BANG__1_KILL_CARTE_H

//define e librerie
/** Questi define servono per comprarae i nomi delle carte per vedere quale si ha utilizzato **/
#define STRINGUGUALE 0
#define STRINGBANG "Bang!"
#define STRINGBIRRA "Birra"
#define STRINGCATBALOU "CatBalou"
#define STRINGDILIGENZA "Diligenza"
#define STRINGGATLING "Gatling"
#define STRINGMANCATO "Mancato"
#define STRINGPANICO "Panico!"
#define STRINGSALOON "Saloon"
#define STRINGWELLSFARGO "WellsFargo"
#define STRINGINDIANI "Indiani"
#define STRINGDUELLO "Duello"
#define STRINGEMPORIO "Emporio"
#define STRINGREMINGTON "Remington"
#define STRINGCARABINA "Carabina"
#define STRINGSCHOFIELD "Schofield"
#define STRINGWINCHESTER "Winchester"
#define STRINGVOLCANIC "Volcanic"
#define STRINGBARILE "Barile"
#define STRINGDINAMITE "Dinamite"
#define STRINGMIRINO "Mirino"
#define STRINGMUSTANG "Mustang"
#define STRINGPRIGIONE "Prigione"

/**Queste in basso servono tutte per il printf delle carte**/
#define MAX_LUNGHEZZA_NOME_CARTA 15
#define ALTEZZACARTE 10


#define MAXDIMRIGA 4
#define ENUMTOASCII 3
#define DIM_CARTA (14+1)
#define LARGHEZZA_CARTA 13      //Deve essere dispari (senò non mette il numero sopra bene)

#define ROSSO "\x1b[31m"
#define MAGAGENTA "\x1b[35m"                 //ANSI escape code colori
#define MARRONE "\x1b[33m"
#define BLU "\x1b[94m"
#define RIPRISTINA "\033[0m"

#define CARDISTANT "Istantanea"
#define CARDSPECIAL "Special"
#define CARDWEAPON "Arma"
#define CARDEFFECT "Effetto"
//---------------------------------------------------------------------------------------
//Strutture
typedef enum {ISTANTANEA=1,ISTANTANEA_SPECIALE,ARMA,EFFETTO}TipoCarta;   /** Qui creo un enumerazione per i tipi delle carte 1 - 4 (ho perso la testa perchè pensavo andasse da 0 a 3 **/

typedef enum {CUORI,QUADRI,FIORI,PICCHE}SemeCarta;                     /**Qui creo un enumerazione per i Semi delle carte 0 - 3**/

typedef struct
{
    char nome[MAX_LUNGHEZZA_NOME_CARTA+1];
    int numero;
    SemeCarta seme;                                                   /**Struttura per i "valori" delle carte**/
    TipoCarta tipoCarta;

}Carta;
//----------------------------------------------------------------------------------------
//subroutine
void StampaRigaCarte(int ncarte, int i_part, Carta *carte);
void StampaLinee();
void StampaBordi();
void StampaNumSeme(Carta carta);
void StampaNome(Carta carta);
void StampaTipo(Carta carta);
//---------------------------------------------------------------------------------------

#endif //INC_1_BANG__1_KILL_CARTE_H
