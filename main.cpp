// Robot labyrinthe (PotiBot) — BUT2 GEII, AP29 AII Groupe b
// Programme STM32 Nucleo-F303K8 en C++ sous Mbed OS (Keil Studio).
// Source récupérée le 17/12/2026 : version « V2 » envoyée par
// GUEYE Mohamadou Bamba à MBAE Rania le 13/05/2026 (code dans le corps du mail).
// Travail d'équipe : GUEYE Mohamadou Bamba, MBAE Rania (Eliott Zimmerman absent).
// Note : une version V3 a existé ensuite (binaires téléchargés les 16-17/05/2026,
// brochage différent sur la capture Keil Studio) ; elle reste recherchée à l'IUT.

#include "mbed.h"
#include <Timer.h>
#define vitMax 0.45
#define kd 0.1
#define kp 0.67
#define DIST_PER_TICK 0.156
#define ENTRAXE_ROUES 98.0

// Moteurs
PwmOut EnA(PB_6); // moteur gauche
PwmOut EnB(PB_7);

DigitalOut IN1(PB_0);
DigitalOut IN2(PA_12);
DigitalOut IN3(PF_0);
DigitalOut IN4(PB_1);

// Capteurs
DigitalIn C1(PA_10);
DigitalIn C2(PA_11);
DigitalIn C3(PB_4);
DigitalIn C4(PB_5);
DigitalIn C5(PA_9);

//encodeurs
InterruptIn encodeurGauche(PA_8); // encodeur gauche
InterruptIn encodeurDroit(PA_15); // encodeur droit

volatile int cptG = 0;
volatile int cptD = 0;

int c1,c2,c3,c4,c5;
int tabCapteur[5];
int nb_capt_act;
int nb_capt_act_precedent=0;
float ecart_precedent = 0;

char carac1 = ' ';
char carac2 = ' ';

float distance_a_parcourir = 0;

Timer t;

// fonctions encodeurs
void tickG(){ cptG++; }
void tickD(){ cptD++; }

void arret(){
EnA.write(0);
EnB.write(0);
}

void avancermm(float distance_mm){
int tick_a_atteindre = (int)(distance_mm/DIST_PER_TICK);
cptG=0;
cptD=0;
EnA.write(0.5);
EnB.write(0.5);
while((cptG < tick_a_atteindre)&&(cptD < tick_a_atteindre)) {
}
arret();
}

void lireCapteurs() {
c1=C1.read();
c2=C2.read();
c3=C3.read();
c4=C4.read();
c5=C5.read();

tabCapteur[0]=c1;
tabCapteur[1]=c2;
tabCapteur[2]=c3;
tabCapteur[3]=c4;
tabCapteur[4]=c5;

nb_capt_act = tabCapteur[0]+tabCapteur[1]+tabCapteur[2]+tabCapteur[3]+tabCapteur[4];
}

void pivoter(float angle_deg,bool sensDroite){
float arc = ENTRAXE_ROUES*3.1416*(angle_deg/360);
float ticks = (arc / DIST_PER_TICK);
cptG = 0;
cptD = 0;
if(sensDroite){
EnA.write(0.5);
EnB.write(0);
while(cptG<ticks){}

}
else{
EnA.write(0);
EnB.write(0.5);
while(cptD<ticks){}
}

arret();
}

int main() {
t.start();
encodeurGauche.rise(&tickG);
encodeurDroit.rise(&tickD);
IN1.write(1);
IN2.write(0);
IN3.write(1);
IN4.write(0);

EnA.period_us(1000);
EnB.period_us(1000);

while(1){
lireCapteurs();
if((nb_capt_act==1)||(nb_capt_act==2)){
float ecart=0;
int count=0;
for(int i=0;i<5;i++){
if(tabCapteur[i]==1){
ecart += (i-2);
count++;
}
}
if (count>0){ecart /= count;}
float frein = (kp*ecart)+kd*(ecart-ecart_precedent);
ecart_precedent = ecart;
EnA.write(vitMax+frein);
EnB.write(vitMax-frein);
printf("ecart=%f \n", ecart);
}

if(nb_capt_act>=3){
if((c1==1)&&(c5==1)){
carac1='C';
}
else if((c1==0)&&(c5==0)){
carac1='T';
}
else if((c1==0)&&(c5==1)){
carac1='d';
}
else if((c1==1)&&(c5==0)){
carac1='g';
}
avancermm(40);
lireCapteurs();
if(nb_capt_act==0){
carac2='X';
}
else if ((c1==1)&&(c5==1)){
carac2='C';
}
else if((c1==0)&&(c5==0)){
carac2='T';
}
else if((c1==0)&&(c5==1)){
carac2='d';
}
else if((c1==1)&&(c5==0)){
carac2='g';
}
if (carac2 == 'X'){
if(carac1 == 'd'){
carac1 = 'D';
}
else if(carac1 == 'g'){
carac1 = 'G';
}
else{
carac1 = carac2;
}
}
printf("carac1 = %c \n", carac1);
printf("carac2 = %c \n", carac2);
if (carac1 == 'g') { pivoter(90, false);}
else if (carac1 == 'd') {pivoter(90, true);}
else if (carac1 == 'T') {pivoter(90, false);}
else if (carac1 == 'C') {pivoter(90, false);}
else if (carac1 == 'D') {pivoter(90, true);}
else if (carac1 == 'G') {pivoter(90, false);}
else if (carac1 == 'X') {pivoter(180, true);}
}
if(nb_capt_act==0){
avancermm(40);
lireCapteurs();
if(nb_capt_act==0){
pivoter(180,true);
}
}
}
}

// GUEYE Mohamadou Bamba
// BUT2 GEII
// AP29 AII Groupe b
