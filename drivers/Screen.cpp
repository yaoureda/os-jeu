#include "Screen.h"

// Ici nous allons manipuler un tableau ecran dont on fixe l'origine au début de la zone mémoire video.

volatile caseEcran* Ecran::origine = (volatile caseEcran*)VIDEO;

unsigned char Ecran::coderAttribut(Couleur prPlan, Couleur arPlan,int clign) {
	unsigned char paramClignotement = clign == CLIGN_OUI;

	return prPlan | ((0x7 & arPlan) << 4) | (paramClignotement << 7);
}

unsigned char Ecran::coderAttribut(Couleur prPlan, Couleur arPlan) {
	return coderAttribut(prPlan, arPlan, 0);
}

// Les accesseurs

int Ecran::getLigne(){
	return ligne;
}

int Ecran::getColonne(){
	return colonne;
}

void Ecran::setLigne(int i){
	 ligne=i;
}

void Ecran::setColonne(int i){
	 colonne=i;
}

int Ecran::positionCourrante(){
	return getLigne() * COLONNES + getColonne();
}

void Ecran::avancerPositionCourrante(){
	int c = getColonne();
	int l = getLigne();
	c=c+1;
	if(c >=COLONNES){//hors de l'écran, trop à droite
		c = 0;
		l++;
		if(l>=LIGNES){//hors de l'écran, trop bas
			defilement(1);
			l--;
		}
	}
	setColonne(c);
	setLigne(l);
}

void Ecran::sautDeLigne(){
	int c = getColonne();
	int l = getLigne();

	c=0;
	l=l+1;

	if(l>=LIGNES){//hors de l'écran, trop bas
			defilement(1);
			l--;
		}
	setColonne(c);
	setLigne(l);
}

// Partie fonctionnelle



// Efface l'ecran avec pour couleur de fond arPlan

void Ecran::effacerEcran(Couleur arPlan) {
	arrierePlan = arPlan;
	unsigned char attribut = coderAttribut(arrierePlan, arrierePlan);
	for(int i = 0 ; i < LIGNES*COLONNES ; i++){
		origine[i].caractere = 0;
		origine[i].couleurs = attribut;
		setLigne(0);
		setColonne(0);
	}
}

// Affiche un Caractere a la position courrante



void Ecran::afficherCaractere(Couleur prPlan,Couleur arPlan,const char caractere) {

	afficherCaractere(getLigne(),getColonne(), prPlan, arPlan, caractere);
	avancerPositionCourrante();
}

// Affiche un Caractere a la position donnée en parametre (l,c)

void Ecran::afficherCaractere(int l,int c,Couleur prPlan,Couleur arPlan,const char caractere) {
	unsigned char attribut = coderAttribut(prPlan, arPlan);

	//Si en dehors de l'écran, ne rien faire
	if ((c >=COLONNES) || (l >= LIGNES)) return;

	int position = l * COLONNES + c; // position lineaire relative

	origine[position].caractere = caractere;
	origine[position].couleurs = attribut;
}

// Affiche une chaine de caractere a la position courante

void Ecran::afficherMot(int l,int c,const char *mot,Couleur prPlan) {

	setLigne(l);
	setColonne(c);
	afficherMot(mot,prPlan);
}

void Ecran::afficherMot(const char *mot,Couleur prPlan) {
	int i=0;

	while(mot[i]!='\0'){ // '\0' : caractère de fin
		if(mot[i] == '\n'){ // '\n' : passage à la ligne
			sautDeLigne();
		}else
			afficherCaractere(prPlan,arrierePlan, mot[i]);
		i++;
	}
	//afficherCurseur();
}

// Affiche le curseur (mais la postion courante ne change pas)

void Ecran::afficherCurseur(){
	int position = positionCourrante();

	unsigned char attribut = coderAttribut(BLANC, arrierePlan,CLIGN_OUI);
	origine[position].caractere = CURSEUR;
	origine[position].couleurs = attribut;

}

// gere le défilement de nline d'un coup. les nouvelles lignes ont pour fond la couler de fond courante

void Ecran::defilement(int nline) {
	int i,j;

	for(i=0;i<LIGNES;i++)
		for(j=0;j<COLONNES;j++)
			if(i+nline<LIGNES) {
				origine[(i*COLONNES)+j].caractere = origine[((i + nline)* COLONNES) + j].caractere;
				origine[(i*COLONNES)+j].couleurs = origine[((i + nline)* COLONNES) + j].couleurs;
			}
			else {
				origine[(i*COLONNES)+j].caractere = 0;
				origine[(i*COLONNES)+j].couleurs = arrierePlan;
			}
}


void Ecran::afficherChiffre(int l,int c, const int valeur){
		static const char num[] = {'0','1','2','3','4','5','6','7','8','9'};
        int i,j;
        char resultat[40];
        char chaine[36];
        int reste;
        int count=0;
        int quotient=valeur;

        if(quotient<0) quotient=-quotient;

        chaine[0]='0';

        if(quotient==0) count++;

		while (quotient!=0){
			 reste = quotient % 10 ;
			 // pour passer chiffre suivant
			 quotient = (int) quotient/10;
			 // conversion du chiffre en caractere
			 chaine[count]=(char) num[reste];
			 count=count+1;
		 }

		// ajout du signe si valeur est négative
		 if (valeur<0){
			 chaine[count]='-';
			 count=count+1;
		 }

		 for(i = 0, j=count-1 ; i< count ;i++, j--){
			 resultat[j]=chaine[i];
		 }

		 // ajout du caractère de fin de chaine */
		 resultat[count]='\0';

		afficherMot(l,c,resultat, BLANC);
}


void Ecran::afficherChiffre( const int valeur){
	afficherChiffre(getLigne(),getColonne(), valeur);

}

char int2char(unsigned int n, int base) {
	if (n < 10) return '0' + n;
	else {
		return 'A' + n - 10;
	}
}

void Ecran::afficherBase(unsigned int entier,int base,Couleur prPlan) {
	char buff[64], *cur = buff;

	if (base < 2 || base > 36) {
		return;
	}

	if (entier == 0) {
		afficherMot("0", prPlan);
	}
	else {
		while (entier >= (unsigned int)base) {
			*cur = int2char(entier % base, base);
			entier /= base;

			cur++;
		}
		*cur = int2char(entier, base);

		while (cur >= buff) 
		{
			afficherCaractere(prPlan, arrierePlan, *cur);
			cur--;
		}
	}
}