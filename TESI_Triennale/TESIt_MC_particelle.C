#include<iostream>
#include "TCanvas.h"
#include "TF1.h"
#include "TFile.h"
#include "TGraphErrors.h"
#include "TGraph.h"
#include<vector>
#include "TH1F.h"
#include "TH1D.h"
#include "TH3D.h"
#include "BWUtils.h"
#include "TMath.h"
#include "TLegend.h"
#include "TStyle.h"
#include "TMultiGraph.h"

using namespace std;



void TESIt_MC_particelle(){
    TStyle* stile_grafici= new TStyle();
    stile_grafici->SetTitleSize(0.5);
    gROOT->ForceStyle();


    //###########################################PARTE 1: GENERATE MONTECARLO (GENMC)########################################################################

    #pragma region //LETTURA FILE
    //nell'istogramma 3D il Pt è l'asse x
    TFile* input1= new TFile("AnalysisResultsMC_XeXe_ultimate.root", "READ");
    TDirectory* dir= (TDirectory*)input1->Get("PWGLF_StrVsMult_MC");
    TList* L1= (TList*)dir->Get("cList");
    TH3D* genMC= (TH3D*)L1->FindObject("fHistGeneratedPtVsYVsCentralityXiMinus"); //ho l'istogramma 3D
    genMC->SetDirectory(0);
    
    
    #pragma endregion
    //
    #pragma region //ISTOGRAMMA PT GENERATED
    TCanvas* c_hist_gen= new TCanvas("c_hist_gen", "Pt GENERATO MC", 801, 600);
    TCanvas* c_hist_gen_originale= new TCanvas("c_hist_gen_originale", "ProjectionX originale", 800, 600);
    //
    //trovo i bin corrispondenti ai valori minimo e massimo di rapidità y che voglio
    int biny_min= genMC->GetYaxis()->FindBin(-0.5+0.001);
    int biny_max= genMC->GetYaxis()->FindBin(0.5-0.001);
    TH1D* hist_Pt_gen= genMC->ProjectionX("istogramma dei Pt generati MC", biny_min, biny_max); //ATTENTO,MODIFICATO! SOLO RAPIDITA' FRA UESTI VALORI
    double dati_Pt1= hist_Pt_gen->Integral(hist_Pt_gen->FindBin(0), hist_Pt_gen->FindBin(0.5-0.01));
    double dati_Pt2= hist_Pt_gen->Integral(hist_Pt_gen->FindBin(0.5+0.01), hist_Pt_gen->FindBin(1-0.01));
    double dati_Pt3= hist_Pt_gen->Integral(hist_Pt_gen->FindBin(1+0.01), hist_Pt_gen->FindBin(1.5-0.01));
    double dati_Pt4= hist_Pt_gen->Integral(hist_Pt_gen->FindBin(1.5+0.01), hist_Pt_gen->FindBin(2-0.01) );
    double dati_Pt5= hist_Pt_gen->Integral(hist_Pt_gen->FindBin(2+0.01), hist_Pt_gen->FindBin(2.5-0.01));
    double dati_Pt6= hist_Pt_gen->Integral(hist_Pt_gen->FindBin(2.5+0.01), hist_Pt_gen->FindBin(3-0.01));
    double dati_Pt7= hist_Pt_gen->Integral(hist_Pt_gen->FindBin(3+0.01), hist_Pt_gen->FindBin(3.5-0.01));
    double dati_Pt8= hist_Pt_gen->Integral(hist_Pt_gen->FindBin(3.5+0.01), hist_Pt_gen->FindBin(4-0.01));
    double dati_Pt9= hist_Pt_gen->Integral(hist_Pt_gen->FindBin(4+0.01), hist_Pt_gen->FindBin(4.5-0.01));
    double dati_Pt10= hist_Pt_gen->Integral(hist_Pt_gen->FindBin(4.5+0.01), hist_Pt_gen->FindBin(5-0.01));

    TH1D* hist_Pt_genMC= new TH1D("hist_Pt_genMC", "Istogramma Pt generati", 10, 0, 5);
    hist_Pt_genMC->SetBinContent(1, dati_Pt1 );
    hist_Pt_genMC->SetBinContent(2, dati_Pt2 );
    hist_Pt_genMC->SetBinContent(3, dati_Pt3 );
    hist_Pt_genMC->SetBinContent(4, dati_Pt4 );
    hist_Pt_genMC->SetBinContent(5, dati_Pt5 );
    hist_Pt_genMC->SetBinContent(6, dati_Pt6 );
    hist_Pt_genMC->SetBinContent(7, dati_Pt7 );
    hist_Pt_genMC->SetBinContent(8, dati_Pt8 );
    hist_Pt_genMC->SetBinContent(9, dati_Pt9 );
    hist_Pt_genMC->SetBinContent(10, dati_Pt10 );
    //
    c_hist_gen->cd();
    hist_Pt_genMC->Draw();
    vector<double> dati_genMC={dati_Pt3, dati_Pt4, dati_Pt5, dati_Pt6};
     cout<<"dati delle generate montecarlo: ";
    for(vector<double>::const_iterator it= dati_genMC.begin(); it != dati_genMC.end(); it++){
        cout<<*it<< " ";
    }
    cout<<" "<<endl;
    //
    c_hist_gen_originale->cd();
    hist_Pt_gen->Draw("HIST");
    hist_Pt_gen->SetMarkerStyle(21);
    //
    #pragma endregion
    //

    //#############################################PARTE 2: RICOSTRUITE MONTECARLO (RECMC)#####################################################################
    #pragma region //LETTURA FILE
    TFile* analisi_dati= new TFile("AnalysisResultsMC_XeXe_ultimate.root ", "READ");
    TTree* tree= (TTree*) analisi_dati->Get("PWGLF_StrVsMult_MC/fTreeCascade");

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
    int CascVarPID=0;
    tree->SetBranchAddress("fTreeCascVarPID", &CascVarPID);
    float CascVarRapXi=0;
    tree->SetBranchAddress("fTreeCascVarRapXi", &CascVarRapXi);
    #pragma endregion 
    //  
    #pragma region  //DEFINIZIONE ISTOGRAMMI MASSA TOTALE E PT
    TH1F* hmass_csi= new TH1F("mass_csi", "massa delle particelle #Csi^-", 200, 1.3, 1.35);
    TH1F* hmass_anti_csi= new TH1F("mass_anti_csi", "massa delle anti particelle #Csi^+",200, 1.3, 1.35);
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
    #pragma endregion

     #pragma region //CICLO IF PER PRENDERE I DATI DAL TTREE (CON TAGLI!!)
    //numero di entries
    int len= tree->GetEntries();
    for(int i=0; i<len; i++){
        tree->GetEntry(i);
        //&& CascCosToPointingAngle>0.98 && V0CosPointingAngle>0.99 && DCAV0Daughters<0.3 && DCABachToPrimVtx<5
        //&& CascVarRapXi <0.5 && CascVarRapXi> -0.5
        if(charge<=0 && CascVarRapXi <0.5 && CascVarRapXi> -0.5 && CascVarPID== 3312 && DCACascDaughters<0.3 &&  DCAV0Daughters<0.2 && DCAV0ToPrimVtx<1 && DCAPosToPrimVtx <1 && DCANegToPrimVtx <1 && CascCosToPointingAngle > 0.99 && CascDCAtoPVxy <1 && V0CosPointingAngle>0.99 && CascRadius <10 &&  V0Radius<20 ){
            hmass_csi->Fill(mass_csi);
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
        if(charge>0 && DCACascDaughters<0.3  && CascVarPID== -3312   && DCAV0Daughters<0.2 && DCAV0ToPrimVtx<1 && DCAPosToPrimVtx <1 && DCANegToPrimVtx <1 && CascCosToPointingAngle > 0.998 && CascDCAtoPVxy <0.9 && CascRadius <10 && V0CosPointingAngle>0.998 &&  V0Radius <20 ){
            hmass_anti_csi->Fill(mass_csi );
        }

    }
    #pragma endregion
    //
    #pragma region //GUARDO LE DISTGRIBUZIONI DI MASSA INVARIANTE PER BIN DI PT
    TCanvas* c_spettri_m_Pt_part= new TCanvas("c_spettri_m_Pt_part", "spettri massa invariante per i Pt di RecMC", 800, 600);
    c_spettri_m_Pt_part->Divide(2,2);
    c_spettri_m_Pt_part->cd(1);
    hmass_Pt3->Draw("");
     c_spettri_m_Pt_part->cd(2);
    hmass_Pt4->Draw("");
     c_spettri_m_Pt_part->cd(3);
    hmass_Pt5->Draw("");
     c_spettri_m_Pt_part->cd(4);
    hmass_Pt6->Draw("");

    #pragma endregion


    #pragma region //prendi funzioni di fit dei PT da file root (SONO LE FUNZIONI USATE IN TAGLI_VERO)
    TFile* input_gauss= new TFile("grafici_parametri.root", "READ");
    TF1* funz_Pt3= (TF1*) input_gauss->Get("funzione_fit_Pt3");
    TF1* funz_Pt4= (TF1*) input_gauss->Get("funzione_fit_Pt4");
    TF1* funz_Pt5= (TF1*) input_gauss->Get("funzione_fit_Pt5");
    TF1* funz_Pt6= (TF1*) input_gauss->Get("funzione_fit_Pt6");

    #pragma endregion
    //
    #pragma region //PRENDO I VALORI DEI PARAMETRI DI FIT DALLE FUNZIONI DI FIT 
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
    #pragma region //INTEGRAZIONE
    double integrale_Pt3= hmass_Pt3->Integral(hmass_Pt3->FindBin(mu_Pt3-3*sigma_Pt3), hmass_Pt3->FindBin(mu_Pt3+3*sigma_Pt3));
    double integrale_Pt4= hmass_Pt4->Integral(hmass_Pt4->FindBin(mu_Pt4-3*sigma_Pt4), hmass_Pt4->FindBin(mu_Pt4+3*sigma_Pt4));
    double integrale_Pt5= hmass_Pt5->Integral(hmass_Pt5->FindBin(mu_Pt5-3*sigma_Pt5), hmass_Pt5->FindBin(mu_Pt5+3*sigma_Pt5));
    double integrale_Pt6= hmass_Pt6->Integral(hmass_Pt6->FindBin(mu_Pt6-3*sigma_Pt6), hmass_Pt6->FindBin(mu_Pt6+3*sigma_Pt6));
    vector<double> Pt_x= { 1.25, 1.75, 2.25, 2.75};
    vector<double> dati_recMC={integrale_Pt3, integrale_Pt4, integrale_Pt5, integrale_Pt6};
    cout<<"dati delle ricostruite montecarlo: ";
    for(vector<double>::const_iterator it= dati_recMC.begin(); it != dati_recMC.end(); it++){
        cout<<*it<< " ";
    }
    cout<<" "<<endl;
    TCanvas* crec= new TCanvas("crec", "ricostruite montecarlo", 800, 600);
    TGraphErrors* grec= new TGraphErrors(4, Pt_x.data(), dati_recMC.data(), nullptr, nullptr );
    crec->cd();
    grec->Draw("AP.");
    grec->SetMarkerStyle(21);

    #pragma endregion
    //
    #pragma region  //calcolo Axepsilon
    //ora importiamo il grafico di antiparticelle (Axepsilon)
    TFile* input_anti= new TFile("grafici_accettanza_efficienza.root", "READ");
    TGraphErrors* acc_anti= (TGraphErrors*) input_anti->Get("grafico accettanzaxefficienza antiparticelle");     
    vector<double> accettanza;
     vector<double> err_x_acc;
    vector<double> err_y_acc;
    double acc=0; //variabile accettanza, dove mettiamo i valori del ciclo for
    //
    int size= dati_genMC.size();
    //
    for(int i=0; i<size; i++){
        acc= dati_recMC[i]/dati_genMC[i];
        accettanza.push_back(acc);
        err_x_acc.push_back(0.25);
        double err_rel_squared= (1/dati_recMC[i])+ (1/dati_genMC[i]);
        double err_rel= pow(err_rel_squared, 0.5);
        double err_ass= err_rel* acc;
        err_y_acc.push_back(err_ass);
    }
    //
   
    
    TGraphErrors* acc_eff= new TGraphErrors(size, Pt_x.data(), accettanza.data(), err_x_acc.data(), err_y_acc.data() );
    TCanvas* c_acc= new TCanvas("c_acc", "grafico accettanza x efficienza", 800, 600);
    c_acc->cd();
    acc_eff->SetMarkerColor(kBlue);
    acc_eff->SetLineColor(kBlue);
    acc_eff->GetXaxis()->SetTitle("P_{T} (GeV/c)");
    acc_eff->GetYaxis()->SetTitle("A #times #epsilon");
    acc_eff->SetTitle("Valori di A #times #epsilon per vari bin di P_{T}");
    //asse x
    acc_eff->GetXaxis()->SetTitleSize(0.04);
    acc_eff->GetXaxis()->SetTitleOffset(0.890);
    //asse y
    acc_eff->GetYaxis()->SetTitleSize(0.059);
    acc_eff->GetYaxis()->SetTitleOffset(0.890);
    acc_eff->Draw("AP.");
    acc_eff->SetMarkerStyle(21);
    acc_anti->SetMarkerStyle(21);
    acc_anti->SetMarkerColor(kRed);
    acc_anti->SetLineColor(kRed);
    acc_anti->Draw("P SAME");
    TLegend* l_acc_eff= new TLegend(0.1,0.7,0.48,0.9);
    l_acc_eff->AddEntry(acc_eff, "#Xi^{-}", "PL");
     l_acc_eff->AddEntry(acc_anti, "#bar{#Xi}^{+}", "PL");
     l_acc_eff->Draw();
    //
    cout<<"valori di accettanza x efficienza (PARTICELLE): "<<endl;
    //for(vector<double>::const_iterator it= accettanza.begin(); it!= accettanza.end(); it++){
        //cout<<*it<< " +/- "<<pow(*it, 0.5)<<endl;
      //  }
      for(int i=0; i<size; i++){
        cout<<accettanza[i]<< " +/- "<< err_y_acc[i]<<endl;
      }
    cout<<" "<<endl;
    //
    #pragma endregion
    //
    #pragma region //GRAFICO COMPLETO SPETTRO PT
    double num_eventi= 397261; //è il numero totale di particelle, ottenuto con fHistCentrality; divido lo spettro in Pt per questa quantità (Yield)
    TGraphErrors* spettro_Pt_cov= (TGraphErrors*)input_gauss->Get("spettro_Pt_TGraphErrors_covarianza");
    TGraphErrors* spettro_Pt_no_cov= (TGraphErrors*)input_gauss->Get("spettro_Pt_TGraphErrors_no_covarianza");
    for(int i=0; i<4; i++){
        spettro_Pt_cov->SetPoint(i, spettro_Pt_cov->GetPointX(i),(spettro_Pt_cov->GetPointY(i))/(accettanza[i]*num_eventi) );
        spettro_Pt_cov->SetPointError(i, spettro_Pt_cov->GetErrorX(i),(spettro_Pt_cov->GetErrorY(i))/(accettanza[i]*num_eventi) );
        spettro_Pt_no_cov->SetPoint(i, spettro_Pt_no_cov->GetPointX(i),(spettro_Pt_no_cov->GetPointY(i))/(accettanza[i]*num_eventi) );
        spettro_Pt_no_cov->SetPointError(i, spettro_Pt_no_cov->GetErrorX(i),(spettro_Pt_no_cov->GetErrorY(i))/(accettanza[i]*num_eventi) );
    }
    TCanvas* c_spettri= new TCanvas("c_spettri", "Spettro in Pt (con accettanza ed efficienza)", 1000, 800);
    c_spettri->Divide(1,2);
    //
    c_spettri->cd(1);
    spettro_Pt_cov->Draw("AP.");
    spettro_Pt_cov->SetMarkerStyle(21);
    spettro_Pt_cov->SetTitle("spettro con matrice di covarianza (ed effxacc)");
    //
    c_spettri->cd(2);
    spettro_Pt_no_cov->Draw("AP.");
    spettro_Pt_no_cov->SetMarkerStyle(21);
    spettro_Pt_no_cov->SetTitle("spettro senza matrice di covarianza (ed effxacc)");

    

    //calcolo la somma dei valori dello spettro in Pt
    double integral=0;
    double  err_integral_squared=0;
    
    for(int i=0; i<4; i++){
        integral+=spettro_Pt_no_cov->GetPointY(i);
        err_integral_squared+= pow(spettro_Pt_no_cov->GetErrorY(i), 2);
    }
    double err_integral=pow(err_integral_squared, 0.5);
    cout<<"SOMMA PUNTI SPETTRO CORRETTO IN PT "<<integral*0.5<<" +/- "<<err_integral*0.5<<endl;
    #pragma endregion

    //
  
    #pragma region //SCRITTURA GRAFICI IN OUTPUT (SU grafici_accettanza_efficienza.root)
      TFile* output= new TFile("grafici_accettanza_efficienza.root", "UPDATE");
      c_hist_gen->Write("istogramma generate", TObject::kOverwrite);
      hmass_Pt3->Write("istogramma Pt3 rec",  TObject::kOverwrite);
      hmass_Pt4->Write("istogramma Pt4 rec",  TObject::kOverwrite);
      hmass_Pt5->Write("istogramma Pt5 rec",  TObject::kOverwrite);
      hmass_Pt6->Write("istogramma Pt6 rec",  TObject::kOverwrite);
      c_acc->Write("grafico accettanzaxefficienza", TObject::kOverwrite );                
      
     
    #pragma endregion

    #pragma region //FIT FUNZIONE SPECIALE
     //
     TFile* output_2= new TFile("grafici_accettanza_efficienza.root", "READ");
    TGraphErrors* spettro_Pt_antiparticelle= (TGraphErrors*) output_2->Get("spettro_Pt antiparticelle (senza la covarianza)"); //prendo il grafico dello spettro in Pt delle antiparticelle
    //BGBlastWave_Func è la forma funzionale di nostro interesse; bisogna darle in pasto 2 vettori, uno con il Pt, l'altro con 
    //massa, Beta max, temp, n, norm
    vector<double> p_Blast_Func={1.02989e+00 , 7.55390e-01, 1.44581e-01 ,   2.02720e+00 , 3.20523e+06};
    //
    //creo i vettori per mettere i valori dei punti dello spettro in Pt delle antiparticelle
    vector<double> x_spettro_Pt_antiparticelle;
    vector<double> x_spettro_Pt_particelle;
    //
    //con il ciclo riempio i vettori dello spettro in Pt antiparticelle
    //NB; i punti x sono i valori medi dei bin in Pt
    for(int i=0; i<4; i++){
        double x= spettro_Pt_antiparticelle->GetPointX(i);
        double x2= spettro_Pt_no_cov->GetPointX(i);
        x_spettro_Pt_antiparticelle.push_back(x);
        x_spettro_Pt_particelle.push_back(x2);

    }
    //
    //PARTICELLE
    //
    //metto i parametri giusti, FISSATI; è libera solo la normalizzazione (SetParameter, non Fixparameter)
    TF1* funz_fit_Pt_particelle= BGBlastWave("fit spettro Pt particelle", 1.22989e+00, 7553.90e-01, 1.44581e-01 ,  2.02720e+00,   3.20523e+6  );
    funz_fit_Pt_particelle->FixParameter(0, 2.02989e+00);
    funz_fit_Pt_particelle->FixParameter(1,  7.55390e-01 );
     funz_fit_Pt_particelle->FixParameter(2,   1.64581e-01 );
    funz_fit_Pt_particelle->FixParameter(3,  2.12720e+00);
    funz_fit_Pt_particelle->SetParameter(4,   3.20523e+6 );
    //
    //ANTIPARTICELLE
    TF1* funz_fit_Pt_antiparticelle= BGBlastWave("fit spettro Pt antiparticelle", 1.02989e+00, 7.55390e-01, 1.44581e-01 ,  2.02720e+00,  3.20523e+6 );
    funz_fit_Pt_antiparticelle->FixParameter(0, 2.02989e+00 );
    funz_fit_Pt_antiparticelle->FixParameter(1,  7.55390e-01 );
     funz_fit_Pt_antiparticelle->FixParameter(2,  1.44581e-01);
    funz_fit_Pt_antiparticelle->FixParameter(3,  2.02720e+00);
    funz_fit_Pt_antiparticelle->SetParameter(4,   3.20523e+6 );

    #pragma endregion
    //
   #pragma region //SCRITTURA GRAFICI SPETTRO IN PT PARTICELLE E !!ANTIPARTICELLE!!  (UNICO CANVAS)

   

    /*//creo i vettori per mettere i valori dei punti dello spettro in Pt delle antiparticelle
    vector<double> x_spettro_Pt_antiparticelle;
    vector<double> y_spettro_Pt_antiparticelle;
    vector<double> err_x_spettro_Pt_antiparticelle;
    vector<double> err_y_spettro_Pt_antiparticelle;
    //con il ciclo riempio i vettori dello spettro in Pt antiparticell
    for(int i=0; i<4; i++){
        double x= spettro_Pt_antiparticelle->GetPointX(i);
        double y= spettro_Pt_antiparticelle->GetPointY(i);
        double errx= spettro_Pt_antiparticelle->GetErrorX(i);
        double erry= spettro_Pt_antiparticelle->GetErrorY(i);

    }*/

    TCanvas* c_spettri_part_antipart= new TCanvas("c_spettri_part_antipart", "Spettro Pt completo particelle e antiparticelle", 800, 600);
    c_spettri_part_antipart->cd();
    auto frame= c_spettri_part_antipart->DrawFrame(0, 0, 5, 0.5, "Corrected P_{T} spectrum; P_{T} (GeV/c); #frac{dN}{dP_{T} dy } #frac{1}{N_{ev}} (c/GeV)");
    //asse x
    frame->GetXaxis()->SetTitleSize(0.050);
    frame->GetXaxis()->SetTitleOffset(0.79);
    //asse y
    frame->GetYaxis()->SetTitleSize(0.050);
    frame->GetYaxis()->SetTitleOffset(0.79);

    //Ora  clono i TGraph, per non avere problemi di memoria lol :(
    TGraphErrors* spettro_Pt_antiparticelle_2= (TGraphErrors*)spettro_Pt_antiparticelle->Clone();
    TGraphErrors* spettro_Pt_cov_2= (TGraphErrors*)spettro_Pt_no_cov->Clone();
    //
    //MODIFICO PUNTI GRAFICO ANTIPARTICELLE
    double num_antipart=0;
    double err_num_antipart=0;
    vector<double> err_Pt_antipart; //ci mettiamo gli errori dello spettro in Pt
    for(int i=0; i<4; i++){
        spettro_Pt_antiparticelle_2->SetPoint(i, spettro_Pt_antiparticelle_2->GetPointX(i),(spettro_Pt_antiparticelle_2->GetPointY(i))/(num_eventi) );
        spettro_Pt_antiparticelle_2->SetPointError(i, spettro_Pt_antiparticelle_2->GetErrorX(i),(spettro_Pt_antiparticelle_2->GetErrorY(i))/(num_eventi) );
        num_antipart+= (spettro_Pt_antiparticelle_2->GetPointY(i))*0.5;
        err_Pt_antipart.push_back((spettro_Pt_antiparticelle_2->GetErrorY(i)));
    }
    //int err_num_antipart_size= err_num_antipart.size();
    for(vector<double>::const_iterator it= err_Pt_antipart.begin(); it != err_Pt_antipart.end(); it++){
        err_num_antipart+=pow(*it, 2);
    }
    err_num_antipart= pow(err_num_antipart, 0.5);
    
    cout<<"SOMMA PUNTI ANTIPARTICELLE SPETTRO CORRETTO IN PT: "<< num_antipart<< " +/- "<< err_num_antipart*0.5<<endl;
    //
    funz_fit_Pt_antiparticelle->SetLineColor(2);
    funz_fit_Pt_antiparticelle->SetRange(0, 5);
    spettro_Pt_antiparticelle_2->Fit(funz_fit_Pt_antiparticelle, "R");
    spettro_Pt_antiparticelle_2->Draw("P.");
    spettro_Pt_antiparticelle_2->SetMarkerStyle(21);
    spettro_Pt_antiparticelle_2->SetLineColor(2);
    spettro_Pt_antiparticelle_2->SetMarkerColor(2);
     
    cout<<"P value spettro Pt antiparticelle=n "<< funz_fit_Pt_antiparticelle->GetProb()<<endl;

    //
    funz_fit_Pt_particelle->SetLineColor(kBlue);
     funz_fit_Pt_particelle->SetRange(0, 5);
    spettro_Pt_cov_2->Fit(funz_fit_Pt_particelle, "R");
    spettro_Pt_cov_2->SetLineColor(kBlue);
    spettro_Pt_cov_2->SetMarkerStyle(21);
    spettro_Pt_cov_2->SetMarkerColor(kBlue);
   spettro_Pt_cov_2->GetXaxis()->SetTitle("P_{T} (GeV)");
     spettro_Pt_cov_2->GetYaxis()->SetTitle("#frac{dN}{dP_{T} dy} #frac{1}{N_{eventi}} (GeV^{-1})");
    spettro_Pt_cov_2->Draw("P SAME");
    
    cout<<"P value spettro Pt particelle= "<<funz_fit_Pt_particelle->GetProb()<<endl;
     TLegend* l_spettro_Pt= new TLegend(0.65,0.7,0.98,0.98);
    l_spettro_Pt->AddEntry(spettro_Pt_cov_2, "Corrected P_{T} spectrum of #Xi^{-}");
    l_spettro_Pt->AddEntry(spettro_Pt_antiparticelle_2, "Corrected P_{T} spectrum of #bar{#Xi}^{+}");
    l_spettro_Pt->SetTextSize(0.05);
    l_spettro_Pt->SetLineWidth(0);
    l_spettro_Pt->Draw();
    c_spettri_part_antipart->Update();
    //
    //prendiamo i parametri di normalizzazione dei due TF1
    /*double norm_part=funz_fit_Pt_particelle->GetParameter(4);
    double norm_antipart= funz_fit_Pt_antiparticelle->GetParameter(4);
    funz_fit_Pt_particelle->SetParameter(4, norm_part);
    funz_fit_Pt_antiparticelle->SetParameter(4, norm_antipart);
    //
    TCanvas* c_funz_fit_spettro_Pt= new TCanvas("c_funz_fit_spettro_Pt", "funzioni di fit dello spettro in Pt", 800, 600);

    c_funz_fit_spettro_Pt->cd();
    c_funz_fit_spettro_Pt->DrawFrame(0, 0, 5, 3600);
    funz_fit_Pt_particelle->SetRange(0, 5);
    funz_fit_Pt_antiparticelle->SetRange(0, 5);
    funz_fit_Pt_antiparticelle->Draw("C");
    funz_fit_Pt_particelle->Draw("C SAME");*/

    output->cd();
    c_spettri_part_antipart->Write("Spettro Pt particelle e antiparticelle insieme", TObject::kOverwrite );


    #pragma endregion
    //
    #pragma region //CALCOLO INTEGRALI PUNTI MANCANTI PARTICELLE
    //dividiamo l'intervallo 0-1 inn 10 intervalli, ciascuno di ampiezza 0,1; a questo punto facciamo l'integrale in ogni intervallo e poi dividiamo per ampiezza
    //
    //valori di normalizzazione delle funzioni speciali
    double norm_part=funz_fit_Pt_particelle->GetParameter(4);
    double norm_antipart= funz_fit_Pt_antiparticelle->GetParameter(4);
    funz_fit_Pt_particelle->SetParameter(4, norm_part);
    funz_fit_Pt_antiparticelle->SetParameter(4, norm_antipart);
    //
    //n è il numero di punti che voglio
    double n=10;
     double dx= 1/n;
    //minimo e massimo di integrazione
    double xmin_int=0;
    double xmax_int=dx;
    vector<double> x_part_nuove;
    vector<double> y_part_nuove;
    vector<double> y_antipart_nuove;
    double sum_part_nuove=0; //sum contiene la somma dei valori dei bin
     double sum_antipart_nuove=0; //sum contiene la somma dei valori dei bin
     
    //
    //riempio i vettori
    vector<double> err_Pt_x;
    for(int i=0; i<n; i++){
        double integral_part= funz_fit_Pt_particelle->Integral(xmin_int, xmax_int)/dx;
        double integral_antipart= funz_fit_Pt_antiparticelle->Integral(xmin_int, xmax_int)/dx;
        double x_nuova= (xmin_int+xmax_int)/2;
        x_part_nuove.push_back(x_nuova);
        y_part_nuove.push_back(integral_part);
        y_antipart_nuove.push_back(integral_antipart);
        xmin_int+=dx;
        xmax_int+=dx;
        sum_part_nuove+=integral_part;
        sum_antipart_nuove+= integral_antipart;
        err_Pt_x.push_back(dx/2);
    }
    
    //
    //aggiungo i nuovi punti al CANVAS
    c_spettri_part_antipart->cd();
    TGraphErrors* nuovi_Pt_particelle= new TGraphErrors(n, x_part_nuove.data(), y_part_nuove.data(), err_Pt_x.data(), nullptr );
     TGraphErrors* nuovi_Pt_antiparticelle= new TGraphErrors(n, x_part_nuove.data(), y_antipart_nuove.data(), err_Pt_x.data(), nullptr );
     nuovi_Pt_particelle->SetMarkerStyle(21);
     nuovi_Pt_antiparticelle->SetMarkerStyle(21);
     nuovi_Pt_particelle->SetMarkerColor(kBlue);
     nuovi_Pt_antiparticelle->SetMarkerColor(2);
     nuovi_Pt_particelle->SetLineColor(kBlue);
     nuovi_Pt_antiparticelle->SetLineColor(2);
    
     nuovi_Pt_particelle->Draw(" P SAME");
    nuovi_Pt_antiparticelle->Draw(" P SAME");

    cout<<"\n LA SOMMA DEI VALORI DI PARTICELLE NUOVE E' "<<sum_part_nuove*dx<<endl;
      cout<<"LA SOMMA DEI VALORI DI ANTIPARTICELLE NUOVE E' "<<sum_antipart_nuove*dx<<endl;
    
    #pragma endregion

    #pragma region  //PARAGONE DELLE MOLTEPLICITA' E DENSITA' DI RAPIDITA'
    //faremo 2 grafici: uno con i punti dell'articolo, uno col il solo punto del prof
    double sum_punti_miei= integral*0.5+ num_antipart+ sum_part_nuove*dx+sum_antipart_nuove*dx;
    double err_sum_punti_miei_squared=pow(err_integral, 2)+ pow(err_num_antipart, 2);
    double err_sum_punti_miei= pow(err_sum_punti_miei_squared, 0.5);
    cout<<"RISULTATO FINALE PER dN/dy= "<< sum_punti_miei<< " +/- "<< err_sum_punti_miei<<endl; 


    vector<double> molteplicity={2.4299999999999997,
        3.9400000000000004,
        5.220000000000001,
        6.34,
        7.76,
        9.11,
        10.29,
        11.92,
        14.47,
        18.07,
        21.919
        };
    //
    
    vector<double> molteplicity_l={0.000099999999989997,
        9.99999999997669E-05,
        9.99999999997669E-05,
        9.99999999997669E-05,
        9.99999999997669E-05,
        9.99999999997669E-05,
        0,
        0,
        0,
        0,
        0

        };
    //
    vector<double> molteplicity_h={0.000100000000009981,
        0.000100000000000211,
        0.000100000000000655,
        9.99999999997669E-05,
        0.000100000000000655,
        9.99999999997669E-05,
        0,
        0,
        0,
        0,
        0,
        0 //valore del prof

    };
    //
    vector<double> dN_dy={0.0055484,
        0.013426,
        0.019912,
        0.025368,
        0.032668,
        0.040557,
        0.04679,
        0.055859,
        0.070104,
        0.089236,
        0.1136
        
        };
    //
    vector<double> dN_dy_l={0.000810678131921665,
        0.00151190903549122,
        0.00204496506239104,
        0.00254549307946417,
        0.00338872147312227,
        0.00394250510996498,
        0.00459450136093135,
        0.00528252669982841,
        0.00644324377798171,
        0.00792245191988566,
        0.0104217117120941


        };
    //
    vector<double> dN_dy_h={0.000810678131921665,
        0.00151190903549122,
        0.00204496506239104,
        0.00254549307946417,
        0.00338872147312227,
        0.00394250510996498,
        0.00459450136093135,
        0.00528252669982841,
        0.00644324377798171,
        0.00792245191988566,
        0.0104217117120941,

        err_sum_punti_miei //valore prof



    };
    //
    //TF1 function
    TF1* fit_molt= new TF1("fit_molt", "[0]*x+ [1]", 0, 301);
    fit_molt->SetParameters(0.005, 0.01);
    fit_molt->SetNpx(10000);

    //
    TGraphAsymmErrors*  mult= new TGraphAsymmErrors(molteplicity.size(), molteplicity.data(), dN_dy.data(), molteplicity_l.data(), molteplicity_h.data(), dN_dy_l.data(), dN_dy_h.data());
    //
    TGraphAsymmErrors* mult_2= new TGraphAsymmErrors();
    mult_2->AddPointError(300, sum_punti_miei, 0, 0, err_sum_punti_miei/2, err_sum_punti_miei/2  );
    //
    TMultiGraph* graf_finale= new TMultiGraph();
    graf_finale->Add(mult);
    graf_finale->Add(mult_2);
    TCanvas* c_molt= new TCanvas("molt", "molteplicità vs densità in rapidità", 800, 600);
    
    c_molt->cd();
    c_molt->SetLogx();
    c_molt->SetLogy();
    //asse x
    graf_finale->GetXaxis()->SetTitle("molteplicita'");
    graf_finale->GetXaxis()->SetTitleSize(0.059);
    graf_finale->GetXaxis()->SetTitleOffset(0.500);
    //asse y
    graf_finale->GetYaxis()->SetTitle("#frac{dN}{dy} (y<|0.5|)");
    graf_finale->GetYaxis()->SetTitleSize(0.059);
    graf_finale->GetYaxis()->SetTitleOffset(0.70);
    //generale
    graf_finale->SetTitle("valori di densita' di particelle in rapidita' vs molteplicita'");   


    //
    graf_finale->Fit(fit_molt, "R");
    mult->SetMarkerStyle(20);
    mult->SetMarkerColor(kBlue);
    mult->SetLineColor(kBlue);
    mult_2->SetMarkerStyle(21);
    mult_2->SetMarkerColor(kBrown);
    mult_2->SetLineColor(kBrown);
    graf_finale->Draw("AP.");
    TLegend* l_mult= new TLegend(0.1,0.7,0.48,0.9);
    l_mult->AddEntry(mult, "#frac{dN}{dy} (errore sistematico+casuale) pp", "PL");
     l_mult->AddEntry(mult_2, "#frac{dN}{dy} (errore casuale) XeXe", "PL");
    l_mult->AddEntry(fit_molt, " fit ax+b", "PL");
    l_mult->SetTextSize(0.05);
    l_mult->SetLineWidth(0);
    l_mult->Draw();


    #pragma endregion


}