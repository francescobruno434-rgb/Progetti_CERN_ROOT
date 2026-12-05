#include "TGraphErrors.h"
#include "TCanvas.h"
#include <fstream>
#include "TH1D.h"
#include "TF1.h"
#include "TGraphErrors.h"

using namespace std;

//bin wwidth: 190 picosecondi

void PL_6_2(){

    /*TGraphErrors* conteggi_non_normalizzati= new TGraphErrors();
     conteggi_non_normalizzati->SetMarkerStyle(7);
    ifstream punto_6;
    punto_6.open("istogramma_dati_punto_6_potenza_600.txt", ios::in);
    double time_delay=0;
    double counts_per_bin=0;
    int punto=0;
   
    //
    while(true){
            punto_6>> time_delay;
            punto_6>> counts_per_bin;
            conteggi_non_normalizzati->AddPoint(time_delay, counts_per_bin);
            conteggi_non_normalizzati->SetPointError(punto, 0, pow(counts_per_bin, 0.5));
            punto+=1;
            if(punto_6.eof()==true) break;
    }*/


    TH1D* conteggi_non_normalizzati= new TH1D("conteggi_non_normalizzati", "conteggi non normalizzati",4000, -380000, 379810);
    conteggi_non_normalizzati->SetMarkerStyle(7);
    
    
    //PRESA DEI PUNTI DAL FILE :) RICORDA DI SPECIFICARE IL NOME DEL FILE
    ifstream punto_6;
    punto_6.open("istogramma_dati_punto_6_potenza_600.txt", ios::in);
    double time_delay=0;
    double counts_per_bin=0;
    int num_bin=1;
    //
    while(punto_6>> time_delay>>counts_per_bin){
            conteggi_non_normalizzati->AddBinContent(num_bin, counts_per_bin);
            
            num_bin+=1;
    }



     //DISEGNINO FINALE 
    TCanvas* c1= new TCanvas("c1", "conteggi non normalizzati", 800, 600);
    conteggi_non_normalizzati->Rebin(10);
    conteggi_non_normalizzati->Draw("pE");
    conteggi_non_normalizzati->SetTitle("non-normalised counts for point A (600 DAC) ");
    conteggi_non_normalizzati->GetXaxis()->SetTitle("Delay (ps)");
    conteggi_non_normalizzati->GetYaxis()->SetTitle("counts");
     conteggi_non_normalizzati->SetStats(0);
     c1->Update();
    punto_6.close();



   //NORMALIZZAZIONE: RIPENDIAMO L'ISTOGRAMMA NORMALIZZATO  e tanto che ci sono elimino quei due orribili picchi laterali lol
    double R1=17221; //conteggi al secondo
    double R2=17430;
    double w= 190e-11; //190 picosecondi, moltiplicato 10 per il rebin
    double T= 600; //600 secondi di tempo di acquisizone

    int n_punti_nuovi=0;
    TGraphErrors* conteggi_normalizzati= new TGraphErrors();
     conteggi_normalizzati->SetMarkerStyle(7);
     int num_bin_balzati=0;
    for(int i=0; i<(num_bin-1)/10; i++){
        double x_i= conteggi_non_normalizzati->GetBinLowEdge(i+1);
        double y_i= conteggi_non_normalizzati->GetBinContent(i+1);
        if ((x_i<-155000 or x_i>-140000 ) and ( x_i<-52000 or x_i>-40000 )){
            double new_y=y_i/(R1*R2*T*w);
            conteggi_normalizzati->AddPoint(x_i, new_y);
            conteggi_normalizzati->SetPointError(i-num_bin_balzati, 0, pow(y_i, 0.5)/(R1*R2*T*w));
            n_punti_nuovi+=1;
        }
        else num_bin_balzati+=1;
    }


    //DISEGNINO FINALE 2 

    TCanvas* c2= new TCanvas("c2", "conteggi normalizzati", 800, 600);
    conteggi_normalizzati->Draw("AP");
    conteggi_normalizzati->SetTitle("normalised counts for point A (600 DAC)");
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
    cout<<" rho quadro= "<<rho_square<<endl;
    int valori_minori_di_0=0;
    TGraphErrors* conteggi_corretti= new TGraphErrors();
     conteggi_corretti->SetMarkerStyle(7);
     double min_value= 1000000; //mi serve per trovare il valore più piccolo
     double min_value_error=0;
    for(int i=0; i<n_punti_nuovi; i++){
        double x_i= conteggi_normalizzati->GetPointX(i);
        double  y_i= conteggi_normalizzati->GetPointY(i);
        double err_y_1= conteggi_normalizzati->GetErrorY(i);
        double new_y=(y_i+rho_square-1)/rho_square;
        conteggi_corretti->AddPoint(x_i, new_y);
        double err_rel_num= err_y_1/(y_i+rho_square-1);
        double err_new_y= err_rel_num*new_y;
        conteggi_corretti->SetPointError(i, 0, err_new_y);
        if (new_y<0) valori_minori_di_0+=1;
        if (new_y<min_value) min_value= new_y, min_value_error= err_new_y;
    }

    //DISEGNINO FINALE 3

    TCanvas* c3= new TCanvas("c3", "conteggi corretti", 800, 600);
    conteggi_corretti->Draw("APX");
    conteggi_corretti->SetTitle("background-corrected g^{(2)}(#tau) for point A (600 DAC)");
    conteggi_corretti->GetXaxis()->SetTitle("Delay (ps)");
    conteggi_corretti->GetYaxis()->SetTitle("counts");
    conteggi_corretti->GetYaxis()->SetRangeUser(0, 1.8);
     conteggi_corretti->SetStats(0);
     cout<<"IL NUMERO DI VALORI MINORI DI 0 E' "<<valori_minori_di_0<<endl;
    cout<<"IL VALORE MINIMO TROVATO SPERIMENTALMENTE E' "<< min_value<< " #pm "<< min_value_error<<endl;

    //OPERAZIOONE DI FIT
    TF1* fit_g2= new TF1("fit_g2", "1-[0]*exp(-[1]*abs(x-[2]))+[3]*exp(-[4]*abs(x-[2]))", -380000, 379810);
    fit_g2->SetParameter(1, 1e-3); //profondità picco
    fit_g2->SetParameter(2, -71000);
    fit_g2->SetParameter(0, 0.9);
    fit_g2->SetParameter(3, 0.2);
    fit_g2->SetParameter(4, 1e-5);
    fit_g2->SetParName(0, "g2(0)");
    fit_g2->SetParName(1, "lambda1");
    fit_g2->SetParName(4, "lambda2");

    fit_g2->SetNpx(1000000);
    conteggi_corretti->Fit("fit_g2", "R");
    cout<<"pvalue= " <<fit_g2->GetProb()<<endl;

    /*
    TF1* fit_g3= new TF1("fit_g3", "1-0.9*exp(-8*abs(x-(-71000)))+0.2*exp(-0.1*abs(x-(-71000)))", -380000, 379810);
    fit_g3->SetNpx(10000000);
    fit_g3->Draw();
    */





















}
