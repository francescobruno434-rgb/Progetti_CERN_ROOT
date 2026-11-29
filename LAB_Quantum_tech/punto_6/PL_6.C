#include<iostream>
#include<vector>
#include "TGraphErrors.h"
#include "TCanvas.h"
#include <fstream>
#include "TH1D.h"
#include "TF1.h"
#include "TGraphErrors.h"

using namespace std;


//PASSARE DOCUMENTI SENZA HEADER (CANCELLARLO PRIMA PLEASE) oppure no forse funziona lo stesso lol
//ANALISI DATI CARTELLA "PUNTO 3"


//definisco qua una funzione per trovare il bin di un istogramma dato il valore corrispondente alle ascisse (NB: i valori speficici sono da adattare)
int findbin(double value){
    int w= 190; //bin width
    int inf= -380000; //valore estremo inferiore dei bin
    int nbin= (value - (inf))/w;
    return nbin;
}

void PL_6(){
    //CREAZIONE ISTOGRAMMA
    //RICORDA DI INDICARE NUMERO DI BIN ED ESTREMI DEI BIN
    TH1D* conteggi_non_normalizzati= new TH1D("conteggi_non_normalizzati", "conteggi non normalizzati",4000, -380000, 379810);
    conteggi_non_normalizzati->SetMarkerStyle(7);
    
    //PRESA DEI PUNTI DAL FILE :) RICORDA DI SPECIFICARE IL NOME DEL FILE
    ifstream punto_6;
    punto_6.open("istogramma_dati_punto_6_potenza_600.txt", ios::in);
    double time_delay=0;
    double counts_per_bin=0;
    int num_bin=1;
    //
    while(true){
            punto_6>> time_delay;
            punto_6>> counts_per_bin;
            conteggi_non_normalizzati->AddBinContent(num_bin, counts_per_bin);
            if(punto_6.eof()==true) break;
            num_bin+=1;
    }

    //DISEGNINO FINALE 

    TCanvas* c1= new TCanvas("c1", "conteggi non normalizzati", 800, 600);
    conteggi_non_normalizzati->Draw("p");
    conteggi_non_normalizzati->SetTitle("non-normalised counts");
    conteggi_non_normalizzati->GetXaxis()->SetTitle("Delay (ps)");
    conteggi_non_normalizzati->GetYaxis()->SetTitle("counts");
     conteggi_non_normalizzati->SetStats(0);
    punto_6.close();

    //NORMALIZZAZIONE: RIPENDIAMO L'ISTOGRAMMA NORMALIZZATO  e tanto che ci sono elimino quei due orribili picchi laterali lol
    double R1=17221; //conteggi al secondo
    double R2=17430;
    double w= 190e-12; //190 picosecondi
    double T= 600; //600 secondi di tempo di acquisizone


    //nuovo istogramma (noramlizzato)
    TH1D* conteggi_normalizzati= new TH1D("conteggi_normalizzati", "conteggi normalizzati",4000, -380000, 379810);
    //conteggi_normalizzati->SetMarkerStyle(7);
    for(int i=1; i<num_bin; i++){
        if( (i<findbin(-155000) or i>findbin(-140000) ) and ( i<findbin(-52000) or i>findbin(-40000) ) ){
            double nuovo_count= conteggi_non_normalizzati->GetBinContent(i)/(R1*R2*T*w);
            conteggi_normalizzati->AddBinContent(i, nuovo_count);
        }
        else {
            continue;
        }
    }

    //DISEGNINO FINALE 2 

    TCanvas* c2= new TCanvas("c2", "conteggi normalizzati", 800, 600);
    conteggi_normalizzati->Draw("BE");
    conteggi_normalizzati->SetTitle("normalised counts");
    conteggi_normalizzati->GetXaxis()->SetTitle("Delay (ps)");
    conteggi_normalizzati->GetYaxis()->SetTitle("counts");
     conteggi_normalizzati->SetStats(0);

    //ora CORREZIONE PER IL RUMORE: IL SEGNALE è TOTALE-FONDO; CON QUESTO TROVO RHO1 E RHO2 E LE MOLTIPLICO
    double R1_dark= 3469; //da excell
    double R2_dark= 3429; //da excell

    double S1=R1-R1_dark;
    double S2=R2-R2_dark;

    double rho_1= S1/(S1+R1_dark);
    double rho_2=S2/(S2+R2_dark);

    double rho_square= rho_1*rho_2;

    //
    //NUOVO ISTOGRAMMA, STAVOLTA CORRETTO DEFINITIVAMENTE
    int valori_minori_di_0=0;
    TH1D* conteggi_corretti= new TH1D("conteggi_corretti", "conteggi_corretti",4000, -380000, 379810);
    conteggi_corretti->SetMarkerStyle(7);
    for(int i=1; i<num_bin; i++){
        if( (i<findbin(-155000) or i>findbin(-140000) ) and ( i<findbin(-52000) or i>findbin(-40000) ) ){
            double nuovo_count= (conteggi_normalizzati->GetBinContent(i)+rho_square-1)/rho_square;
            conteggi_corretti->AddBinContent(i, nuovo_count);
            if (nuovo_count<0) valori_minori_di_0+=1;
        }
        else {
            continue;
        }
    }

    //DISEGNINO FINALE 3

    TCanvas* c3= new TCanvas("c3", "conteggi corretti", 800, 600);
    conteggi_corretti->Draw("p");
    conteggi_corretti->SetTitle("background-corrected g^(2)");
    conteggi_corretti->GetXaxis()->SetTitle("Delay (ps)");
    conteggi_corretti->GetYaxis()->SetTitle("counts");
     conteggi_corretti->SetStats(0);
     cout<<"IL NUMERO DI VALORI MINORI DI 0 E' "<<valori_minori_di_0<<endl;


    //OPERAZIOONE DI FIT
    TF1* fit_g2= new TF1("fit_g2", "1-exp(-[0]*abs(x-[1]))", -380000, 379810);
    fit_g2->SetParameter(0, 5e-4); //profondità picco
    fit_g2->SetParameter(1, -71000);
    fit_g2->SetNpx(10000);
    conteggi_corretti->Fit("fit_g2", "R");



}




    




































