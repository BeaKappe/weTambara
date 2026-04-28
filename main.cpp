/*
    Dato il file "temperature.csv" cosi strutturato
    città,tempMin,tempMax    (di seguito un esempio 
    con alcuni dati)
    Cagliari,10.2,15.5
    Bologna,8.3,14.7
    Roma,12.5,19.3
    ....
    scrivere un programma C++ per caricare i dati da 
    file in un array di struct di tipo MeteoCitta con 
    i campi nome (stringa), temperatura minima e 
    massima (entrambi float)
    Il programma dopo aver caricato i dati, deve 
    automaticamente fornire in uscita (senza utilizzare 
    alcun di tipo di input utente)
    1. L'elenco ordinato per nome citta con le relative 
    temperature minime e massime (stampa tabellare)
    2. La città con la minima temperatura registrata
    3. La città con la massima temperatura registrata
    4. La temperatura media nazionale
 */
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
using namespace std;
const int MAX=20;
struct MeteoCitta{
    string citta;
    float tempMin;
    float tempMax;
};
int caricaTemp(MeteoCitta t[]){
    ifstream in;
    string riga;
    string campo;
    int n=0;
    in.open("tempCitta.csv");
    while(getline(in,riga)){
        stringstream ss(riga);
        getline(ss, t[n].citta,',');
        getline(ss, campo,',');
        t[n].tempMin=stof(campo);
        getline(ss, campo,',');
        t[n].tempMax=stof(campo);
        n++;
    }
    in.close();
    return n;
}
void stampaTemp(MeteoCitta t[], int n){
    for(int i=0;i<n-1;i++){
                    for(int j=0;j<n-i-1;j++){
                        if(t[j].citta>t[j+1].citta){
                            MeteoCitta app=t[j];
                            t[j]=t[j+1];
                            t[j+1]=app;
                        }
                    }
                }
    for(int i=0;i<n;i++){
        cout<<t[i].citta<<"   "<<t[i].tempMin<<"   "<<t[i].tempMax<<endl;
    }
}
void estremoMassimo(MeteoCitta t[], int n){
    float iMax=0;
    for(int i=0;i<n;i++){
        if(t[i].tempMax >iMax){
            iMax=i;
        }
    }
    cout << "temperatura massima " << iMax << endl;
}
void estremoMinimo(MeteoCitta t[], int n){
    float iMin=0;
    for(int i=0;i<n;i++){
        if(t[i].tempMin<iMin){
            iMin=i;
        }
    }
    cout << "temperatura minima " << iMin << endl;
}
float tempMedia(MeteoCitta t[], int n){
    float somma=0;
    for(int i=0; i<n;i++){
        somma+=t[i].tempMin + t[i].tempMax;
    }
    return somma/(n*2);
}
int main() {
    MeteoCitta t[MAX];
    int n;
    float media;
    n=caricaTemp(t);
    stampaTemp(t,n);
    cout<<endl;
    estremoMassimo(t,n);
    estremoMinimo(t,n);
    media=tempMedia(t,n);
    cout << "la temperatura media e' " << media;
    return 0;
}