#include<iostream>
#include<vector>
#include "TGraphErrors.h"
#include "TCanvas.h"
#include <fstream>
#include "TH1D.h"

using namespace std;


//PASSARE DOCUMENTI SENZA HEADER (CANCELLARLO PRIMA PLEASE) oppure no forse funziona lo stesso lol
//ANALISI DATI CARTELLA "PUNTO 3"


void PL_1(){
    //CREAZIONE ISTOGRAMMA
    TH1D* conteggi_non_normalizzati= new TH1D("conteggi_non_normalizzati", "conteggi non normalizzati",4000, -600000, 600000);
    conteggi_non_normalizzati->SetMarkerStyle(7);
    
    //PRESA DEI PUNTI DAL FILE :)
    ifstream punto_3;
    punto_3.open("Bidirectional_histogram_2026_11_25_155416.txt", ios::in);
    double time_delay=0;
    double counts_per_bin=0;
    int num_bin=1;
    //
    while(true){
            punto_3>> time_delay;
            punto_3>> counts_per_bin;
            conteggi_non_normalizzati->AddBinContent(num_bin, counts_per_bin);
            if(punto_3.eof()==true) break;
            num_bin+=1;
    }

    //DISEGNINO FINALE 

    TCanvas* c1= new TCanvas("c1", "conteggi non normalizzati", 800, 600);
    conteggi_non_normalizzati->Draw("p");
    conteggi_non_normalizzati->SetTitle("non-normalised counts");
    conteggi_non_normalizzati->GetXaxis()->SetTitle("Delay (ps)");
    conteggi_non_normalizzati->GetYaxis()->SetTitle("counts");
     conteggi_non_normalizzati->SetStats(0);
    punto_3.close();

    //NORMALIZZAZIONE: RIPENDIAMO L'ISTOGRAMMA NORMALIZZATO  e tanto che ci sono elimino quei due orribili picchi laterali lol
    double R1=23465; //conteggi al secondo
    double R2=25046;
    double w= 300e-12; //300 picosecondi
    double T= 300; //300 secondi di tempo di acquisizone


    //nuovo istogramma (noramlizzato)
    TH1D* conteggi_normalizzati= new TH1D("conteggi_normalizzati", "conteggi normalizzati",4000, -600000, 600000);
    conteggi_normalizzati->SetMarkerStyle(7);
    for(int i=1; i<num_bin; i++){
        if(i<-155000 or i>-140000 or i<-52000 or i>-40000){
            double nuovo_count= conteggi_non_normalizzati->GetBinContent(i)/(R1*R2*T*w);
            conteggi_normalizzati->AddBinContent(i, nuovo_count);
        }
        else if((-155000<i and i<-144000) or (i>-52000 and i<-40000)){
            continue;
        }
    }

    //DISEGNINO FINALE 2 

    TCanvas* c2= new TCanvas("c2", "conteggi normalizzati", 800, 600);
    conteggi_normalizzati->Draw("p");
    conteggi_normalizzati->SetTitle("normalised counts");
    conteggi_normalizzati->GetXaxis()->SetTitle("Delay (ps)");
    conteggi_normalizzati->GetYaxis()->SetTitle("counts");
     conteggi_normalizzati->SetStats(0);





}




    




































