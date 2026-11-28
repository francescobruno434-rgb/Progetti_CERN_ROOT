#include<iostream>
#include<cmath>
#include<vector>
#include "TCanvas.h"
#include "TF1.h"
#include "TH1F.h"
#include "TTree.h"
#include "TGraphErrors.h"
#include "TFile.h"
#include<iomanip>
#include <fstream>
#include "TLegend.h"
#include "TGraphAsymmErrors.h"
#include "TMultiGraph.h"
using namespace std;

gStyle->SetOptStat(0); //non mi fa il box delle statistiche)


void TESIt_tagli_particelle_vero(){
    //
    #pragma region  //TCHAIN
    TCanvas* c_m1= new TCanvas("c_m1", "MASSA Xi-", 800, 600);
    TCanvas* c_m2= new TCanvas("c_m2", "MASSA Xi+", 800, 600);
    
    //
     TChain* tree= new TChain("PWGLF_StrVsMult/fTreeCascade");
    tree->Add("AnalysisResults_280234.root");
    tree->Add("AnalysisResults_280235_1.root");
    tree->Add("AnalysisResults_280235_2.root");
    tree->Add("AnalysisResults_280235_3.root");
    tree->Add("AnalysisResults_280235_4.root");
     
    #pragma endregion 
    //
    #pragma region  //DEFINIZIONE DELLE VARIABILI DEL TTREE
    float mass_csi=0;
    int charge=0;
    tree->SetBranchAddress("fTreeCascVarMassAsXi", &mass_csi);
    tree->SetBranchAddress("fTreeCascVarCharge", &charge);  
    float DCACascDaughters=0;
    tree->SetBranchAddress("fTreeCascVarDCACascDaughters", &DCACascDaughters);
    float DCABachToPrimVtx=0;
    tree->SetBranchAddress("fTreeCascVarDCABachToPrimVtx", &DCABachToPrimVtx);
    float DCAV0Daughters=0;
    tree->SetBranchAddress("fTreeCascVarDCAV0Daughters", &DCAV0Daughters );
    float DCAV0ToPrimVtx=0;
    tree->SetBranchAddress("fTreeCascVarDCAV0ToPrimVtx", &DCAV0ToPrimVtx);
    float DCAPosToPrimVtx=0;
    tree->SetBranchAddress("fTreeCascVarDCAPosToPrimVtx", &DCAPosToPrimVtx);
    float DCANegToPrimVtx=0;
    tree->SetBranchAddress("fTreeCascVarDCANegToPrimVtx", &DCANegToPrimVtx);
    float CascCosToPointingAngle=0;
    tree->SetBranchAddress("fTreeCascVarCascCosPointingAngle", &CascCosToPointingAngle);
    float CascDCAtoPVxy=0;
    tree->SetBranchAddress("fTreeCascVarCascDCAtoPVxy", &CascDCAtoPVxy);
    float CascRadius=0;
    tree->SetBranchAddress("fTreeCascVarCascRadius", &CascRadius);
    float V0CosPointingAngle=0;
    tree->SetBranchAddress("fTreeCascVarV0CosPointingAngle", &V0CosPointingAngle);
    float V0Radius=0;
    tree->SetBranchAddress("fTreeCascVarV0Radius", &V0Radius);
    float CascVarPt=0;
    tree->SetBranchAddress("fTreeCascVarPt", &CascVarPt);
    float CascVarRapXi=0;
    tree->SetBranchAddress("fTreeCascVarRapXi", &CascVarRapXi);
    #pragma endregion 
    //     
    #pragma region  //DEFINIZIONE ISTOGRAMMI MASSA TOTALE E PT
    double xmin=1.3;
    double xmax=1.35;
    TH1F* hmass_csi= new TH1F("mass_csi", "massa delle particelle #Csi^-", 200, 1.3, 1.35);
    TH1F* hmass_anti_csi= new TH1F("mass_anti_csi", "massa delle anti particelle #Csi^+",200, 1.3, 1.35);
    //grafico con massa senza tagli
     TH1F* hmass_csi_2= new TH1F("mass_csi_2", "massa delle particelle #Csi^-", 40, xmin, xmax);
    TH1F* hmass_anti_csi_2= new TH1F("mass_anti_csi_2", "massa delle anti particelle #Csi^+",40, xmin, xmax);
    TH1F* hmass_csi_not= new TH1F("hmass_csi_not", "massa grezza particelle csi-", 40, xmin, xmax);
    TH1F* hmass_anti_csi_not= new TH1F("hmass_anti_csi_not", "massa grezza particelle csi+", 40, xmin, xmax);
    //
    TH1F* Pt= new TH1F("Pt", "CascVarPt", 10, 0, 5); //NB: SOLO PER PARTICELLE (carica <0)
    TH1F* hmass_Pt1= new TH1F("hmass_Pt1", "Pt1", 40,  1.3, 1.35 );
    TH1F* hmass_Pt2= new TH1F("hmass_Pt2", "Pt2", 60,  1.3, 1.35 );
    TH1F* hmass_Pt3= new TH1F("hmass_Pt3", "Pt3", 30,  1.3, 1.35 );
    TH1F* hmass_Pt4= new TH1F("hmass_Pt4", "Pt4", 30,  1.3, 1.35 );
    TH1F* hmass_Pt5= new TH1F("hmass_Pt5", "Pt5", 30,  1.3, 1.35 );
    TH1F* hmass_Pt6= new TH1F("hmass_Pt6", "Pt6", 30,  1.3, 1.35 );
    TH1F* hmass_Pt7= new TH1F("hmass_Pt7", "Pt7", 30,  1.315, 1.326 );
    TH1F* hmass_Pt8= new TH1F("hmass_Pt8", "Pt8", 30,  1.316, 1.323 );
    TH1F* hmass_Pt9= new TH1F("hmass_Pt9", "Pt9", 30,  1.322, 1.328 );
    TH1F* hmass_Pt10= new TH1F("hmass_P10", "Pt10", 60,  1.319, 1.328 );
    TH1F* hmass_Pt3_2= new TH1F("hmass_Pt3_3", "Pt3 con più bin", 200,  1.3, 1.35 );
    #pragma endregion
    //
    #pragma region //CICLO IF PER PRENDERE I DATI DAL TTREE (CON TAGLI!!)
    //numero di entries
    int len= tree->GetEntries();
    for(int i=0; i<len; i++){
        tree->GetEntry(i);
        //&& CascCosToPointingAngle>0.98 && V0CosPointingAngle>0.99 && DCAV0Daughters<0.3 && DCABachToPrimVtx<5
        if(mass_csi>1.3 && mass_csi<1.35 && charge<0 && CascVarRapXi <0.5 && CascVarRapXi> -0.5 ){
            hmass_csi_not->Fill(mass_csi);
        }
        if(mass_csi>1.3 && mass_csi<1.35 && charge>0 && CascVarRapXi <0.5 && CascVarRapXi> -0.5 ){
            hmass_anti_csi_not->Fill(mass_csi);
        }
        if(charge<=0 && CascVarRapXi <0.5 && CascVarRapXi> -0.5 && DCACascDaughters<0.3 &&  DCAV0Daughters<0.2 && DCAV0ToPrimVtx<1 && DCAPosToPrimVtx <1 && DCANegToPrimVtx <1 && CascCosToPointingAngle > 0.99 && CascDCAtoPVxy <1  && V0CosPointingAngle>0.99 && CascRadius <10 &&  V0Radius<20 ){
            hmass_csi->Fill(mass_csi);
            hmass_csi_2->Fill(mass_csi);
            Pt->Fill(CascVarPt);
            int num_bin=Pt->FindBin(CascVarPt); //ottengo il numero del bin da mettere poi per lo spettro di massa invariante
            //cout<<CascVarPt<< " "<<num_bin<<" "<<endl;
            if(num_bin==1){
                hmass_Pt1->Fill(mass_csi); //metti la massa
            }
             else if(num_bin==2){
                hmass_Pt2->Fill(mass_csi); //metti la massa
            }
             else if(num_bin==3){
                hmass_Pt3->Fill(mass_csi); //metti la massa
                hmass_Pt3_2->Fill(mass_csi);
            }
             else if(num_bin==4){
                hmass_Pt4->Fill(mass_csi); //metti la massa
            }
             else if(num_bin==5){
                hmass_Pt5->Fill(mass_csi); //metti la massa
            }
            else if(num_bin==6){
                hmass_Pt6->Fill(mass_csi); //metti la massa
            }
              else if(num_bin==7){
                hmass_Pt7->Fill(mass_csi); //metti la massa
            }
             else if(num_bin==8){
                hmass_Pt8->Fill(mass_csi); //metti la massa
            }
             else if(num_bin==9){
                hmass_Pt9->Fill(mass_csi); //metti la massa
            }
            else if(num_bin==10){
                hmass_Pt10->Fill(mass_csi); //metti la massa
            }
        }
        if(charge>0 && DCACascDaughters<0.3    && DCAV0Daughters<0.2 && DCAV0ToPrimVtx<1 && DCAPosToPrimVtx <1 && DCANegToPrimVtx <1 && CascCosToPointingAngle > 0.998 && CascDCAtoPVxy <0.9 && CascRadius <10 && V0CosPointingAngle>0.998 &&  V0Radius <20 ){
            hmass_anti_csi->Fill(mass_csi );
            hmass_anti_csi_2->Fill(mass_csi );
        }

    }
    #pragma endregion
     //funzione di fit particelle

    #pragma region //GRAFICI CON MASSA CON E SENZA TAGLI
    
    TCanvas* c_masse_t_e_not= new TCanvas("c_masse_t_e_not", "masse invarianti con e senza tagli Xi-", 800, 600);
    c_masse_t_e_not->SetLogy();
    //
    TCanvas* c_anti_masse_t_e_not= new TCanvas("c_anti_masse_t_e_not", "masse invarianti con e senza tagli Xi+", 800, 600);
    c_anti_masse_t_e_not->SetLogy();
    //
    //Xi-
    c_masse_t_e_not->cd();
    hmass_csi_not->GetXaxis()->SetTitle("massa invariante (Gev/c^{2})");
    hmass_csi_not->GetYaxis()->SetTitle("conteggi");
    hmass_csi_not->GetYaxis()->SetRangeUser(10, hmass_csi_not->GetMaximum() * 10);
     //asse x
    hmass_csi_not->GetXaxis()->SetTitleSize(0.04);
    hmass_csi_not->GetXaxis()->SetTitleOffset(0.890);
    //asse y
    hmass_csi_not->GetYaxis()->SetTitleSize(0.059);
    hmass_csi_not->GetYaxis()->SetTitleOffset(0.50);
    //
    hmass_csi_not->SetTitle("grafici di massa invariante delle #Xi^{-}");
    hmass_csi_not->SetLineColor(kBlue);
    hmass_csi_not->Draw("E");
    //
    hmass_csi_2->SetLineColor(kRed);
    hmass_csi_2->Draw("SAME E");
    //
    TLegend* l_part_not= new TLegend(0.65,0.7,0.98,0.98);
    l_part_not->AddEntry(hmass_csi_2, "con tagli", "L");
     l_part_not->AddEntry(hmass_csi_not, "senza tagli", "L");
     l_part_not->Draw();
     //
     //
    //masse Xi+
    c_anti_masse_t_e_not->cd();

    hmass_anti_csi_not->GetXaxis()->SetTitle("massa invariante (Gev/c^{2})");
    hmass_anti_csi_not->GetYaxis()->SetTitle("conteggi");
     //asse x
    hmass_anti_csi_not->GetXaxis()->SetTitleSize(0.04);
    hmass_anti_csi_not->GetXaxis()->SetTitleOffset(0.890);
    //asse y
    hmass_anti_csi_not->GetYaxis()->SetTitleSize(0.059);
    hmass_anti_csi_not->GetYaxis()->SetTitleOffset(0.50);
    //
    hmass_anti_csi_not->SetTitle("grafici di massa invariante delle #bar{#Xi}^{+}");
    hmass_anti_csi_not->SetLineColor(kBlue);
    hmass_anti_csi_not->GetYaxis()->SetRangeUser(10, hmass_anti_csi_not->GetMaximum() * 10);
    hmass_anti_csi_not->Draw("E");
    //
    hmass_anti_csi_2->SetLineColor(kRed);
    hmass_anti_csi_2->Draw("SAME E");
    //
    TLegend* l_antipart_not= new TLegend(0.65,0.7,0.98,0.98);
    l_antipart_not->AddEntry(hmass_anti_csi_2, "con tagli", "L");
     l_antipart_not->AddEntry(hmass_csi_not, "senza tagli", "L");
     l_antipart_not->Draw();











    #pragma endregion 

     #pragma region//FIT MASSA  CSI (CSI-)
    TF1* fit_massa_csi2= new TF1("fit_massa_csi2", "gaus(0)+pol3(3)", 1.3, 1.35);
    //fit_massa_csi2->SetParameters(80, 1.32171, 0.005, 36070,  -53700, 20000, 0);
     fit_massa_csi2->SetParameters(600, 1.32171, 0.005, 36070,  -53700, 20000, 0);
    fit_massa_csi2->SetParLimits(1, 1.32, 1.322);
    fit_massa_csi2->SetLineColor(kRed);
    //
    //disegniamo gli istogrammi
    c_m1->cd();
    
    
    //hmass_csi->Fit("fit_massa_csi", "R");
    hmass_csi->Rebin(5);
    hmass_csi->Fit("fit_massa_csi2", "R");
    hmass_csi->SetFillColor(kBlue);
    hmass_csi->SetMarkerStyle(21);
    
    hmass_csi->Draw("E");
    hmass_csi->SetTitle("massa invariante particelle #Xi^{-}");
    hmass_csi->GetXaxis()->SetTitle("massa invariante (GeV/c^{2})");
    hmass_csi->GetYaxis()->SetTitle("conteggi");
    //asse x
    hmass_csi->GetXaxis()->SetTitleSize(0.04);
    hmass_csi->GetXaxis()->SetTitleOffset(0.890);
    //asse y
    hmass_csi->GetYaxis()->SetTitleSize(0.059);
    hmass_csi->GetYaxis()->SetTitleOffset(0.70);
    cout<<"il p-value è: "<<fit_massa_csi2->GetProb()<<endl;
    //
    //Legenda
    TLegend* l_mass_csi= new TLegend(0.65,0.7,0.98,0.98);
    //l_mass_csi->AddEntry(hmass_csi, " conteggi m_{i} #Xi^{-}", "F");
    l_mass_csi->AddEntry(fit_massa_csi2, "fit gaus+pol3", "L");
    l_mass_csi->SetTextSize(0.05);
    l_mass_csi->SetLineWidth(0);
    l_mass_csi->Draw();
    #pragma endregion
    //
    #pragma region //FIT MASSA ANTI CSI (CSI+)
        TF1* fit_massa_anti_csi= new TF1("fit_massa_anti_csi", "gaus(0)+pol3(3)", 1.3, 1.35);
        //fit_massa_anti_csi->SetParameters(12, 1.32171, 0.004, 1,  0, 0, 0);
        fit_massa_anti_csi->SetParameters(320, 1.32171, 0.004, 1,  0, 0, 0);
        fit_massa_anti_csi->SetNpx(10000);
        fit_massa_anti_csi->SetParLimits(1, 1.32, 1.322);
        fit_massa_anti_csi->SetLineColor(kRed);
        c_m2->cd();
        //c1->SetGrid();
        hmass_anti_csi->Rebin(5);
        hmass_anti_csi->Fit("fit_massa_anti_csi", "R");
        hmass_anti_csi->SetFillColor(kBlue);
        hmass_anti_csi->SetMarkerStyle(21);
        hmass_anti_csi->Draw("E");
        hmass_anti_csi->SetTitle("massa invariante antiparticelle #bar{#Xi}^{+}");
        hmass_anti_csi->GetXaxis()->SetTitle("massa invariante (GeV/c^{2})");
         hmass_anti_csi->GetYaxis()->SetTitle("conteggi");
        //asse x
        hmass_anti_csi->GetXaxis()->SetTitleSize(0.04);
        hmass_anti_csi->GetXaxis()->SetTitleOffset(0.890);
        //asse y
        hmass_anti_csi->GetYaxis()->SetTitleSize(0.059);
        hmass_anti_csi->GetYaxis()->SetTitleOffset(0.70);
        cout<<"il p-value è: "<<fit_massa_anti_csi->GetProb()<<endl;
        //Legenda
         TLegend* l_mass_anti_csi= new TLegend(0.65,0.7,0.98,0.98);
        //l_mass_anti_csi->AddEntry(hmass_anti_csi, " conteggi m_{i} #Xi^{+}", "F");
        l_mass_anti_csi->AddEntry(fit_massa_anti_csi, "fit gaus+pol3", "L");
        l_mass_anti_csi->SetTextSize(0.05);
        l_mass_anti_csi->SetLineWidth(0);
        l_mass_anti_csi->Draw();

    #pragma endregion
    //
    #pragma region //GRAFICO SPETTRO PT TOTALE
        TCanvas* c2= new TCanvas("c2", "grafico momento trasverso", 1000, 800);
        c2->cd();
        Pt->Draw();
    #pragma endregion

    #pragma region //FUNZIONI DI FIT PT (MASSE INVARIANTI)
    TF1* funz_Pt1= new TF1("funz_Pt1", "gaus(0)", 1.3, 1.35);
    funz_Pt1->SetParameters(2, 1.321, 0.005);
    //
     TF1* funz_Pt2= new TF1("funz_Pt2", "1+gaus(0)", 1.3, 1.35);
    funz_Pt2->SetParameters(2, 1.324, 0.005);
    //
    TF1* funz_Pt3= new TF1("funz_Pt3", "gaus(0)+ pol3(3)", 1.3, 1.35);
    funz_Pt3->SetParameters(70, 1.32, 0.005, -56607.5,  85825, -32500, 0);
    funz_Pt3->SetParLimits(2, 0.001, 0.01);
    funz_Pt3->SetParLimits(1, 1.32, 1.322);
    
    //
    TF1* funz_Pt4= new TF1("funz_Pt4", "gaus(0)+pol3(3)", 1.3, 1.35);
    funz_Pt4->SetParameters(130, 1.32, 0.005, 40322.5, -60225, 22500, 0);
    //
    TF1* funz_Pt5= new TF1("funz_Pt5", "gaus(0)+pol3(3)", 1.3, 1.35);
    funz_Pt5->SetParameters(170, 1.32, 0.005, 22637.5, -33625, 12500, 0 );
    //
    TF1* funz_Pt6= new TF1("funz_Pt6", "gaus(0)+pol3(3)", 1.3, 1.35);
    funz_Pt6->SetParameters(180, 1.32, 0.005, 70760, -106400,  40000, 0 );
    funz_Pt6->SetParLimits(0, 170, 200);
    //funz_Pt6->SetParLimits(2, 0, 0.005);
    #pragma endregion
    //
    #pragma region //FIT SPETTRI DI MASSA PER VARI PT
    TCanvas* c11= new TCanvas("c11", "masse invarianti Pt foglio 1", 1000, 800);
    TCanvas* c12= new TCanvas("c12", "masse invarianti Pt foglio 2", 1000, 800);
    TCanvas* c13= new TCanvas("c13", "masse invarianti Pt foglio 3", 1000,800);
    c11->Divide(2,2);
    c12->Divide(2,2);
    c13->Divide(1,2);
    
    c11->cd(0);

    c11->cd(1);
     TFitResultPtr rPt1= hmass_Pt1->Fit("funz_Pt1", "S0");
    hmass_Pt1->Draw();
    TMatrixDSym cov_Pt1= rPt1->GetCovarianceMatrix();
    double* array_cov_Pt1_b= cov_Pt1.GetSub(0, 2, 0, 2 ).GetMatrixArray();
    vector<double> array_cov_Pt1={};
    for(int i=0; i<9; i++){
        array_cov_Pt1.push_back(array_cov_Pt1_b[i]);
    }
   
    //
    
    c11->cd(2);
      TFitResultPtr rPt2= hmass_Pt2->Fit("funz_Pt2", "S0");
    hmass_Pt2->Draw();
    TMatrixDSym cov_Pt2= rPt2->GetCovarianceMatrix();
    double* array_cov_Pt2_b= cov_Pt2.GetSub(0, 2, 0, 2 ).GetMatrixArray();
     vector<double> array_cov_Pt2={};
    for(int i=0; i<9; i++){
        array_cov_Pt2.push_back(array_cov_Pt2_b[i]);
    }
    //
    
    c11->cd(3);
       TFitResultPtr rPt3= hmass_Pt3->Fit("funz_Pt3", "S");
    hmass_Pt3->Draw();
    TMatrixDSym cov_Pt3= rPt3->GetCovarianceMatrix();
    double* array_cov_Pt3_b= cov_Pt3.GetSub(0, 2, 0, 2 ).GetMatrixArray();
     vector<double> array_cov_Pt3={};
    for(int i=0; i<9; i++){
        array_cov_Pt3.push_back(array_cov_Pt3_b[i]);
    }
    //
   
   c11->cd(4);
     TFitResultPtr rPt4= hmass_Pt4->Fit("funz_Pt4", "S");
    hmass_Pt4->Draw();
    TMatrixDSym cov_Pt4= rPt4->GetCovarianceMatrix();
    double* array_cov_Pt4_b= cov_Pt4.GetSub(0, 2, 0, 2 ).GetMatrixArray();
     vector<double> array_cov_Pt4={};
    for(int i=0; i<9; i++){
        array_cov_Pt4.push_back(array_cov_Pt4_b[i]);
    }
    //
   
  c12->cd(1);
     TFitResultPtr rPt5= hmass_Pt5->Fit("funz_Pt5", "S");
    hmass_Pt5->Draw();
    TMatrixDSym cov_Pt5= rPt5->GetCovarianceMatrix();
    double* array_cov_Pt5_b= cov_Pt5.GetSub(0, 2, 0, 2 ).GetMatrixArray();
     vector<double> array_cov_Pt5={};
    for(int i=0; i<9; i++){
        array_cov_Pt5.push_back(array_cov_Pt5_b[i]);
    }
    //
    
      c12->cd(2);
       TFitResultPtr rPt6= hmass_Pt6->Fit("funz_Pt6", "S");
    hmass_Pt6->Draw();
    TMatrixDSym cov_Pt6= rPt6->GetCovarianceMatrix();
    double* array_cov_Pt6_b= cov_Pt6.GetSub(0, 2, 0, 2 ).GetMatrixArray();
     vector<double> array_cov_Pt6={};
    for(int i=0; i<9; i++){
        array_cov_Pt6.push_back(array_cov_Pt6_b[i]);
    }
    //
   
      c12->cd(3);
    hmass_Pt7->Draw();
    //
   
      c12->cd(4);
    hmass_Pt8->Draw();
    //
   
    c13->cd(1);
    hmass_Pt9->Draw();
    //
   
    c13->cd(2);
    hmass_Pt10->Draw("AP.");

    c11->Print("spettro_masse_Pt1.png", "png");
    c12->Print("spettro_masse_Pt2.png", "png");
    c13->Print("spettro_masse_Pt3.png", "png");
    //
    //PARTE GRAFICA (PER TESI)
    //PT3 
    TCanvas* c_Pt3= new TCanvas("c_Pt3", "momento trasverso", 800, 600);
    hmass_Pt3->SetFillColor(kBlue);
    hmass_Pt3->GetXaxis()->SetTitle("massa invariante (GeV/c^{2})");
    hmass_Pt3->GetYaxis()->SetTitle("conteggi");
    hmass_Pt3->SetTitle("Spettro di massa invariante #Xi^{-} per 1 GeV/c < P_{T} < 1.5 GeV/c");
    funz_Pt3->SetLineColor(kRed);
    hmass_Pt3->Fit("funz_Pt3");
     //asse x
    hmass_Pt3->GetXaxis()->SetTitleSize(0.04);
    hmass_Pt3->GetXaxis()->SetTitleOffset(0.890);
    //asse y
    hmass_Pt3->GetYaxis()->SetTitleSize(0.059);
    hmass_Pt3->GetYaxis()->SetTitleOffset(0.50);
    hmass_Pt3->SetMarkerStyle(21);
    hmass_Pt3->Draw("E");
    TLegend* l_Pt3= new TLegend(0.65,0.6,0.98,0.88);
    //l_Pt3->AddEntry(hmass_Pt3, " conteggi m_{i} #Xi^{-}", "F");
    l_Pt3->AddEntry(funz_Pt3, "fit gaus+pol3", "L");
    l_Pt3->SetTextSize(0.05);
    l_Pt3->SetLineWidth(0);
    l_Pt3->Draw();
    //PT4
     TCanvas* c_Pt4= new TCanvas("c_Pt4", "momento trasverso", 800, 600);
    hmass_Pt4->SetFillColor(kBlue);
     hmass_Pt4->GetXaxis()->SetTitle("massa invariante (GeV/c^{2})");
    hmass_Pt4->GetYaxis()->SetTitle("conteggi");
    hmass_Pt4->SetTitle("Spettro di massa invariante #Xi^{-} per 1.5 GeV/c < P_{T} < 2 GeV/c");
    funz_Pt4->SetLineColor(kRed);
    hmass_Pt4->Fit("funz_Pt4");
     //asse x
    hmass_Pt4->GetXaxis()->SetTitleSize(0.04);
    hmass_Pt4->GetXaxis()->SetTitleOffset(0.890);
    //asse y
    hmass_Pt4->GetYaxis()->SetTitleSize(0.059);
    hmass_Pt4->GetYaxis()->SetTitleOffset(0.50);
    hmass_Pt4->SetMarkerStyle(21);
    hmass_Pt4->Draw("E");
    TLegend* l_Pt4= new TLegend(0.65,0.7,0.98,0.98);
    //l_Pt4->AddEntry(hmass_Pt4, " conteggi m_{i} #Xi^{-}", "F");
    l_Pt4->AddEntry(funz_Pt4, "fit gaus+pol3", "L");
    l_Pt4->SetTextSize(0.05);
    l_Pt4->SetLineWidth(0);
    l_Pt4->Draw();
    //PT5
     TCanvas* c_Pt5= new TCanvas("c_Pt5", "momento trasverso", 800, 600);
    hmass_Pt5->SetFillColor(kBlue);
     hmass_Pt5->GetXaxis()->SetTitle("massa invariante (GeV/c^{2})");
    hmass_Pt5->GetYaxis()->SetTitle("conteggi");
    hmass_Pt5->SetTitle("Spettro di massa invariante #Xi^{-} per 2 GeV/c < P_{T} < 2.5 GeV/c");
    funz_Pt5->SetLineColor(kRed);
    hmass_Pt5->Fit("funz_Pt5");
     //asse x
    hmass_Pt5->GetXaxis()->SetTitleSize(0.04);
    hmass_Pt5->GetXaxis()->SetTitleOffset(0.890);
    //asse y
    hmass_Pt5->GetYaxis()->SetTitleSize(0.059);
    hmass_Pt5->GetYaxis()->SetTitleOffset(0.50);
    hmass_Pt5->SetMarkerStyle(21);
    hmass_Pt5->Draw("E");
    TLegend* l_Pt5= new TLegend(0.65,0.7,0.98,0.98);
    //l_Pt5->AddEntry(hmass_Pt5, " conteggi m_{i} #Xi^{-}", "F");
    l_Pt5->AddEntry(funz_Pt5, "fit gaus+pol3", "L");
    l_Pt5->SetTextSize(0.05);
    l_Pt5->SetLineWidth(0);
    l_Pt5->Draw();
    //PT6
     TCanvas* c_Pt6= new TCanvas("c_Pt6", "momento trasverso", 800, 600);
    hmass_Pt6->SetFillColor(kBlue);
     hmass_Pt6->GetXaxis()->SetTitle("massa invariante (GeV/c^{2})");
    hmass_Pt6->GetYaxis()->SetTitle("conteggi");
    hmass_Pt6->SetTitle("Spettro di massa invariante #Xi^{-} per 2.5 GeV/c < P_{T} < 3 GeV/c");
    funz_Pt6->SetLineColor(kRed);
    hmass_Pt6->Fit("funz_Pt6");
     //asse x
    hmass_Pt6->GetXaxis()->SetTitleSize(0.04);
    hmass_Pt6->GetXaxis()->SetTitleOffset(0.890);
    //asse y
    hmass_Pt6->GetYaxis()->SetTitleSize(0.059);
    hmass_Pt6->GetYaxis()->SetTitleOffset(0.50);
    hmass_Pt6->SetMarkerStyle(21);
    hmass_Pt6->Draw("E");
    TLegend* l_Pt6= new TLegend(0.65,0.7,0.98,0.98);
    //l_Pt6->AddEntry(hmass_Pt6, " conteggi m_{i} #Xi^{-}", "F");
    l_Pt6->AddEntry(funz_Pt6, "fit gaus+pol3", "L");
    l_Pt6->SetTextSize(0.05);
    l_Pt6->SetLineWidth(0);
    l_Pt6->Draw();


    #pragma endregion
    #pragma region //Printiamo matrici di covarianza
    cov_Pt1.Print();
    cov_Pt2.Print();
    cov_Pt3.Print();
    cov_Pt4.Print();
    cov_Pt5.Print();
    cov_Pt6.Print();
    #pragma endregion
    //
    //###PARTE NUOVA (6 MAGGIO 2026) ###################################################
    //Per ogni fit di Pt, prendiamo i parametri della Gaussiana su cui vogliamo integrale

    #pragma region //PARAMETRI GAUSSIANE DEI FIT PT FATTI IN PRECEDENTE (RIGA 204)
    double A_Pt1= funz_Pt1->GetParameter(0);
    double mu_Pt1=funz_Pt1->GetParameter(1);
    double sigma_Pt1= funz_Pt1->GetParameter(2);
    
    //
     double A_Pt2= funz_Pt2->GetParameter(0);
    double mu_Pt2=funz_Pt2->GetParameter(1);
    double sigma_Pt2= funz_Pt2->GetParameter(2);
    //
     double A_Pt3= funz_Pt3->GetParameter(0);
    double mu_Pt3=funz_Pt3->GetParameter(1);
    double sigma_Pt3= funz_Pt3->GetParameter(2);
    //
     double A_Pt4= funz_Pt4->GetParameter(0);
    double mu_Pt4=funz_Pt4->GetParameter(1);
    double sigma_Pt4= funz_Pt4->GetParameter(2);
    //
     double A_Pt5= funz_Pt5->GetParameter(0);
    double mu_Pt5=funz_Pt5->GetParameter(1);
    double sigma_Pt5= funz_Pt5->GetParameter(2);
//
     double A_Pt6= funz_Pt6->GetParameter(0);
    double mu_Pt6=funz_Pt6->GetParameter(1);
    double sigma_Pt6= funz_Pt6->GetParameter(2);

    cout<<"risultati funzioni di fit in Pt: \n"<< A_Pt3 <<" "<<mu_Pt3<<" "<<sigma_Pt3<<" \n"<<A_Pt4 <<" "<<mu_Pt4<<" "<<sigma_Pt4<<" \n"<<A_Pt5 <<" "<<mu_Pt5<<" "<<sigma_Pt5<<" \n"<<A_Pt6 <<" "<<mu_Pt6<<" "<<sigma_Pt6<<endl;



    #pragma endregion
    //
    #pragma region //DEFINIZIONE FUNZIONI SU CUI SI ANDRA' AD INTEGRARE
        TF1* gaus_Pt1= new TF1("gaus_Pt1", "gaus(0)",mu_Pt1-3*sigma_Pt1, mu_Pt1+3*sigma_Pt1);
        gaus_Pt1->SetParameter(0, A_Pt1);
        gaus_Pt1->SetParameter(1, mu_Pt1);
        gaus_Pt1->SetParameter(2, sigma_Pt1);
        //
        TF1* gaus_Pt2= new TF1("gaus_Pt2", "gaus(0)", mu_Pt2-3*sigma_Pt2, mu_Pt2+3*sigma_Pt2);
        gaus_Pt2->SetParameter(0, A_Pt2);
        gaus_Pt2->SetParameter(1, mu_Pt2);
        gaus_Pt2->SetParameter(2, sigma_Pt2);
        //
        TF1* gaus_Pt3= new TF1("gaus_Pt3", "gaus(0)", mu_Pt3-3*sigma_Pt3, mu_Pt3+3*sigma_Pt3);
        gaus_Pt3->SetParameter(0, A_Pt3);
        gaus_Pt3->SetParameter(1, mu_Pt3);
        gaus_Pt3->SetParameter(2, sigma_Pt3);
        //
        TF1* gaus_Pt4= new TF1("gaus_Pt4", "gaus(0)", mu_Pt4-3*sigma_Pt4, mu_Pt4+3*sigma_Pt4);
        gaus_Pt4->SetParameter(0, A_Pt4);
        gaus_Pt4->SetParameter(1, mu_Pt4);
        gaus_Pt4->SetParameter(2, sigma_Pt4);
        //
        TF1* gaus_Pt5= new TF1("gaus_Pt5", "gaus(0)", mu_Pt5-3*sigma_Pt5, mu_Pt5+3*sigma_Pt5);
        gaus_Pt5->SetParameter(0, A_Pt5);
        gaus_Pt5->SetParameter(1, mu_Pt5);
        gaus_Pt5->SetParameter(2, sigma_Pt5);
        //
        TF1* gaus_Pt6= new TF1("gaus_Pt6", "gaus(0)", mu_Pt6-3*sigma_Pt6, mu_Pt6+3*sigma_Pt6);
        gaus_Pt6->SetParameter(0, A_Pt6);
        gaus_Pt6->SetParameter(1, mu_Pt6);
        gaus_Pt6->SetParameter(2, sigma_Pt6);
    #pragma endregion
    //
    #pragma region //INTEGRALI ED INTEGRAL ERROR
    //calcolliamo i risultati dei vari integrali, da dividere per 0.5 vale a dire l'ampiezza dei bin di Pt; SE IL VALORE CAMBIA E' DA MODIFICARE MANUALMENTE!!!!!!!!!!
    //INTEGRALI IN 3 SIGMA (ORA SON TROPPO PICCOLE E  ADDIRITTURA ADDIRITTURA NEGATIVE, GLI INTEGRALI VENGONO INSENSATI)

    double bin_width= (1.35-1.3)/30; //è l'ampiezza di ogni bin di massa invariante dello spettro di massa invariante per Pt
    double integrale_Pt1= gaus_Pt1->Integral(mu_Pt1-3*sigma_Pt1, mu_Pt1+3*sigma_Pt1)/bin_width;
    double integrale_Pt2= gaus_Pt2->Integral(mu_Pt2-3*sigma_Pt2, mu_Pt2+3*sigma_Pt2)/bin_width;
    double integrale_Pt3= gaus_Pt3->Integral(mu_Pt3-3*sigma_Pt3, mu_Pt3+3*sigma_Pt3)/bin_width;
    double integrale_Pt4= gaus_Pt4->Integral(mu_Pt4-3*sigma_Pt4, mu_Pt4+3*sigma_Pt4)/bin_width;
    double integrale_Pt5= gaus_Pt5->Integral(mu_Pt5-3*sigma_Pt5, mu_Pt5+3*sigma_Pt5)/bin_width;
    double integrale_Pt6= gaus_Pt6->Integral(mu_Pt6-3*sigma_Pt6, mu_Pt6+3*sigma_Pt6)/bin_width;



    //ERRORI SUGLI INTEGRALI
    double err_integrale_Pt1= gaus_Pt1->IntegralError(mu_Pt1-3*sigma_Pt1, mu_Pt1+3*sigma_Pt1, nullptr, array_cov_Pt1.data())/bin_width;
    double err_integrale_Pt2= gaus_Pt2->IntegralError(mu_Pt2-3*sigma_Pt2, mu_Pt2+3*sigma_Pt2, nullptr, array_cov_Pt2.data())/bin_width;
    double err_integrale_Pt3= gaus_Pt3->IntegralError(mu_Pt3-3*sigma_Pt3, mu_Pt3+3*sigma_Pt3, nullptr, array_cov_Pt3.data())/bin_width;
    double err_integrale_Pt4= gaus_Pt4->IntegralError(mu_Pt4-3*sigma_Pt4, mu_Pt4+3*sigma_Pt4, nullptr, array_cov_Pt4.data())/bin_width;
    double err_integrale_Pt5= gaus_Pt5->IntegralError(mu_Pt5-3*sigma_Pt5, mu_Pt5+3*sigma_Pt5, nullptr, array_cov_Pt5.data())/bin_width;
    double err_integrale_Pt6= gaus_Pt6->IntegralError(mu_Pt6-3*sigma_Pt6, mu_Pt6+3*sigma_Pt6, nullptr, array_cov_Pt6.data())/bin_width;

    #pragma endregion
    //
    #pragma region //codice di debug
    /* cout<<"l'errore su Pt1 è "<< err_integrale_Pt1<<endl;
    cout<<"matrice di covarianza"<<endl;
    for (int i=0; i<9;i++){
        cout<<array_cov_Pt1[i]<< " ";
    }
    cout<<" "<<endl;
    //
    cout<<"matrice di covarianza"<<endl;
    for (int i=0; i<9;i++){
    cout<<array_cov_Pt2[i]<< " ";
    }
    cout<<" "<<endl;
    //
    cout<<"matrice di covarianza"<<endl;
    for (int i=0; i<9;i++){
        cout<<array_cov_Pt3[i]<< " ";
    }
    cout<<" "<<endl;
    //
    cout<<"matrice di covarianza"<<endl;
    for (int i=0; i<9;i++){
    cout<<array_cov_Pt4[i]<< " ";
    }
    cout<<" "<<endl;
    //
    cout<<"matrice di covarianza"<<endl;
    for (int i=0; i<9;i++){
        cout<<array_cov_Pt5[i]<< " ";
    }
    cout<<" "<<endl;
    //
    cout<<"matrice di covarianza"<<endl;
    for (int i=0; i<9;i++){
        cout<<array_cov_Pt6[i]<< " ";
    }
    cout<<" "<<endl; */
    #pragma endregion

    #pragma region //GRAFICI SPETTRO IN PT (sia con Integralerror che con err relativo)
    //per convenzione si associa come valore quello centrale di ogni bin.
    //ATTENTO! MODIFICA SE NECESSARIO IL NUMERO DI DATI DA INSERIRE 
    vector<double> Pt_x= { 1.25, 1.75, 2.25, 2.75};
    vector<double> Pt_y={ integrale_Pt3/0.5, integrale_Pt4/0.5, integrale_Pt5/0.5, integrale_Pt6/0.5}; 
    vector<double> err_Pt_x={0.25, 0.25, 0.25, 0.25};
    //
    //CODICE DI DEBUG
    
    cout<<"Valore integrale (fatto con gaussiane) "<<endl;
    for(vector<double>::const_iterator it= Pt_y.begin(); it != Pt_y.end(); it++){
        cout<< *it<< " ";
    }
    cout<<" "<<endl;
    
    vector<double> err_Pt_y={err_integrale_Pt3/0.5,err_integrale_Pt4/0.5,err_integrale_Pt5/0.5, err_integrale_Pt6/0.5}; //ERRORI CON INTEGRAL ERROR
    //
    int size= Pt_x.size();
    TGraphErrors* spettro_Pt= new TGraphErrors(size, Pt_x.data(), Pt_y.data(), err_Pt_x.data(), err_Pt_y.data());

    TCanvas* c21= new TCanvas("c21", "spettro in Pt (errori con IntegralError)", 800, 600);
    c21->cd();
    spettro_Pt->Draw("AP.");
    spettro_Pt->SetMarkerStyle(20);




    //######PARTE NUOVA (ERRORI INTEGRALE) 16/05/2026###########################################
    //l'errore sull'integral viene calcolato nelle righe precedenti con il metodo della matrice di covarianza
    //qui noi lo calcoliamo con il metodo dell'errore relativo
    //
    //integro tutto l'istogramma in un interno di mu+-3 sigma 
    //
    double hist_Pt1_integral= hmass_Pt1->Integral(mu_Pt1-3*sigma_Pt1, mu_Pt1+ 3* sigma_Pt1) ;
    double hist_Pt2_integral= hmass_Pt2->Integral(mu_Pt2-3*sigma_Pt2, mu_Pt2+ 3* sigma_Pt2) ;
    double hist_Pt3_integral= hmass_Pt3->Integral(mu_Pt3-3*sigma_Pt3, mu_Pt3+ 3* sigma_Pt3) ;
    double hist_Pt4_integral= hmass_Pt4->Integral(mu_Pt4-3*sigma_Pt4, mu_Pt4+ 3* sigma_Pt4) ;
    double hist_Pt5_integral= hmass_Pt5->Integral(mu_Pt5-3*sigma_Pt5, mu_Pt5+ 3* sigma_Pt5) ;
    double hist_Pt6_integral= hmass_Pt6->Integral(mu_Pt6-3*sigma_Pt6, mu_Pt6+ 3* sigma_Pt6) ;
    cout<<"hist_Pt1_integral "<< hist_Pt1_integral<<endl;
    //
    //qui si calcola l'errore relativo
    double err_rel_integral_Pt1= pow(hist_Pt1_integral, 0.5)/hist_Pt1_integral; 
    double err_rel_integral_Pt2= pow(hist_Pt2_integral, 0.5)/hist_Pt2_integral;
    double err_rel_integral_Pt3= pow(hist_Pt3_integral, 0.5)/hist_Pt3_integral;
    double err_rel_integral_Pt4= pow(hist_Pt4_integral, 0.5)/hist_Pt4_integral;
    double err_rel_integral_Pt5= pow(hist_Pt5_integral, 0.5)/hist_Pt5_integral;
    double err_rel_integral_Pt6= pow(hist_Pt6_integral, 0.5)/hist_Pt6_integral;
    cout<<"err_rel_integrale_Pt1 "<<err_rel_integral_Pt1<<endl;
    //
    //qui si trova l'errore assoluto sugli integrali delle gaussiane
    double err_ass_integrale_Pt1= err_rel_integral_Pt1*integrale_Pt1;
    double err_ass_integrale_Pt2= err_rel_integral_Pt2*integrale_Pt2;
    double err_ass_integrale_Pt3= err_rel_integral_Pt3*integrale_Pt3;
    double err_ass_integrale_Pt4= err_rel_integral_Pt4*integrale_Pt4;
    double err_ass_integrale_Pt5= err_rel_integral_Pt5*integrale_Pt5;
    double err_ass_integrale_Pt6= err_rel_integral_Pt6*integrale_Pt6;
    //
    //qui adesso rifacciamo i grafici con errori nuovi
    vector< double> err_Pt_y_2={ err_ass_integrale_Pt3/0.5, err_ass_integrale_Pt4/0.5, err_ass_integrale_Pt5/0.5, err_ass_integrale_Pt6/0.5};



    //paragoniamo i due tipi di errori
    cout<<"###############################################################################"<<endl;
    cout<<"PARAGONE TRA GLI ERRORI OTTENUTI NEI 2 CASI \n"<< endl;
    cout<<"Errori con martrice di covarianza: "<<endl;
    for(vector<double>::const_iterator it= err_Pt_y.begin(); it != err_Pt_y.end(); it++){
        cout<< *it<< " ";
    }
    cout<<" "<<endl;
    //
    cout<<"Errori senza martrice di covarianza (errori relativi): "<<endl;
    for(vector<double>::const_iterator it= err_Pt_y_2.begin(); it != err_Pt_y_2.end(); it++){
        cout<< *it<< " ";
    }
    cout<<" "<<endl;
    //
    //facciamo un secondo grafico usando nuovi errori
    TCanvas* c22= new TCanvas("c22", "grafico con errori senza matrice di covarianza", 800, 600);
    TGraphErrors* spettro_Pt_err2= new TGraphErrors(size, Pt_x.data(), Pt_y.data(), err_Pt_x.data(), err_Pt_y_2.data() );
    c22->cd();
    spettro_Pt_err2->Draw("AP.");
    spettro_Pt_err2->SetMarkerStyle(21);
     spettro_Pt_err2->SetMarkerColor(kBlue);
    spettro_Pt_err2->GetXaxis()->SetTitle("#P_{T} (GeV)");
    spettro_Pt_err2->GetYaxis()->SetTitle("#frac{dN}{dP_{T}} (GeV^{-1})");
    TLegend* l_spettro_Pt= new TLegend(0.65,0.7,0.98,0.98);
    l_spettro_Pt->AddEntry(spettro_Pt_err2, "Raw Pt spectrum of #Xi^{-}");
    l_spettro_Pt->Draw();
    #pragma endregion
    
    //salviamo tutto 
    TFile* output= new TFile("grafici_parametri.root", "UPDATE");
        c_m1->Write("csi masse particelle", TObject::kOverwrite); //1 sta per Overwrite
        c2->Write("momento trasverso particelle", TObject::kOverwrite);
        c11->Write("mi vs Pt foglio 1", TObject::kOverwrite);
        c12->Write("mi vs Pt foglio 2", TObject::kOverwrite);
        c13->Write("mi vs Pt foglio 3", TObject::kOverwrite);
        c21->Write("spettro in Pt", TObject::kOverwrite);
        c22->Write("spettro in Pt (no covariance)",TObject::kOverwrite);
        
    //########PARTE NUOVA: TECNICA MONTECARLO
    //L'obiettivo di questa parte è scrivere i valori dei parametri di fit sul file .root in modo da poterlo leggere da una copia identica di questo file
        funz_Pt3->Write("funzione_fit_Pt3", TObject::kOverwrite );
        funz_Pt4->Write("funzione_fit_Pt4", TObject::kOverwrite );
        funz_Pt5->Write("funzione_fit_Pt5", TObject::kOverwrite );
        funz_Pt6->Write("funzione_fit_Pt6", TObject::kOverwrite );
        spettro_Pt->Write("spettro_Pt_TGraphErrors_covarianza",TObject::kOverwrite );
        spettro_Pt_err2->Write("spettro_Pt_TGraphErrors_no_covarianza",TObject::kOverwrite );
        hmass_Pt3->Write("hmass_Pt3", TObject::kOverwrite );
        output->Close();


        
    #pragma region   //GRAFICO COMUNE PT: SIA PARTICELLE CHE ANTIPARTICELLE
        //prima prendo il grafico delle antioparticelle dal file .root
        TFile* output3= new TFile("grafici_parametri.root", "READ");
        TGraphErrors* spettro_Pt_antiparticelle_2= (TGraphErrors*) output3->Get("spettro_in_Pt_(no_covariance)_antiparticelle");
        //TGraphErrors* spettro_Pt_antiparticelle_3= (TGraphErrors*) spettro_Pt_antiparticelle_2->Clone();
        //
        double valore= spettro_Pt_antiparticelle_2->GetPointX(2);
      
      
        TCanvas* c_raw_spectrum= new TCanvas("c_raw_spectrum", "spettro raw Pt ufficiale esame", 800, 600);
        c_raw_spectrum->DrawFrame(0, 550, 3.5, 2000, "Raw Pt spectrum; P_{T} (GeV/c); #frac{dN}{dP_{T}} (c/GeV})");
        c_raw_spectrum->cd();
         
        spettro_Pt_err2->SetLineColor(kBlue);
        spettro_Pt_err2->Draw("P.");
         
        spettro_Pt_antiparticelle_2->SetMarkerStyle(21);
         spettro_Pt_antiparticelle_2->SetMarkerColor(kRed);
         spettro_Pt_antiparticelle_2->SetLineColor(kRed);
         //spettro_Pt_antiparticelle_2->SetMinimum(600);
        spettro_Pt_antiparticelle_2->Draw("P SAME");
        TLegend* l_raw_spectrum= new TLegend(0.1,0.7,0.48,0.9);
        l_raw_spectrum->AddEntry(spettro_Pt_err2, "#Xi^{-}", "PL");
        l_raw_spectrum->AddEntry(spettro_Pt_antiparticelle_2, "#bar{#Xi}^{+}", "PL");
        l_raw_spectrum->Draw();
        
        c_raw_spectrum->Update();

    




        #pragma endregion



  #pragma region //GRAFICO PT3 CON PIU' BIN
    TCanvas* c_Pt3_2= new TCanvas("c_Pt3_2", "Pt3 particelle con più bin", 800, 600);
     hmass_Pt3_2->GetXaxis()->SetTitle("massa invariante (GeV/c^{2})");
    hmass_Pt3_2->GetYaxis()->SetTitle("conteggi");
    hmass_Pt3_2->SetTitle("Spettro di massa invariante #Xi^{-} per 1 GeV/c < P_{T} < 1.5 GeV/c");
    //asse x
    hmass_Pt3->GetXaxis()->SetTitleSize(0.04);
    hmass_Pt3->GetXaxis()->SetTitleOffset(0.890);
    //asse y
    hmass_Pt3->GetYaxis()->SetTitleSize(0.059);
    hmass_Pt3->GetYaxis()->SetTitleOffset(0.50);
    hmass_Pt3->SetMarkerStyle(21);
    hmass_Pt3_2->Draw("E");






    #pragma endregion
}