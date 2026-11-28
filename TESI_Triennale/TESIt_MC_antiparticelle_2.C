#include<iostream>
#include "TCanvas.h"
#include "TF1.h"
#include "TFile.h"
#include "TGraphErrors.h"
#include<vector>
#include "TH1F.h"
#include "TH1D.h"
#include "TH3D.h"

using namespace std;



void TESIt_MC_antiparticelle_2(){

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
    //
    //taglio rapidità
    int biny_min= genMC->GetYaxis()->FindBin(-0.5+0.001);
    int biny_max= genMC->GetYaxis()->FindBin(0.5-0.001);
    TH1D* hist_Pt_gen= genMC->ProjectionX("istogramma dei Pt generati MC", biny_min, biny_max);
    double dati_Pt1= hist_Pt_gen->Integral(hist_Pt_gen->FindBin(0+0.01), hist_Pt_gen->FindBin(0.5-0.01));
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
    hist_Pt_genMC->Draw();
    vector<double> dati_genMC={dati_Pt3, dati_Pt4, dati_Pt5, dati_Pt6};
    cout<<"dati delle generate montecarlo: ";
    for(vector<double>::const_iterator it= dati_genMC.begin(); it != dati_genMC.end(); it++){
        cout<<*it<< " ";
    }
    cout<<" "<<endl;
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
    //
     #pragma region //CICLO IF PER PRENDERE I DATI DAL TTREE (CON TAGLI!!)
    //numero di entries
    int len= tree->GetEntries();
    for(int i=0; i<len; i++){
        tree->GetEntry(i);
        //&& CascCosToPointingAngle>0.98 && V0CosPointingAngle>0.99 && DCAV0Daughters<0.3 && DCABachToPrimVtx<5
        if(charge<=0 && CascVarPID== 3312 && DCACascDaughters<0.3 &&  DCAV0Daughters<0.2 && DCAV0ToPrimVtx<1 && DCAPosToPrimVtx <1 && DCANegToPrimVtx <1 && CascCosToPointingAngle > 0.99 && CascDCAtoPVxy <0.9  && V0CosPointingAngle>0.99 ){
            hmass_csi->Fill(mass_csi);
            
        }
        if(charge>0 && CascVarRapXi <0.5 && CascVarRapXi> -0.5 && DCACascDaughters<0.3  && CascVarPID== -3312   && DCAV0Daughters<0.2 && DCAV0ToPrimVtx<1 && DCAPosToPrimVtx <1 && DCANegToPrimVtx <1 && CascCosToPointingAngle > 0.99 && CascDCAtoPVxy <0.9 && CascRadius <10 && V0CosPointingAngle>0.99 &&  V0Radius <20 ){
            hmass_anti_csi->Fill(mass_csi );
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
    //
    
    //
    #pragma region //FUNZIONI DI FIT PT (MASSE INVARIANTI)
    //
    TF1* funz_Pt3= new TF1("funz_Pt3", "gaus(0)", 1.3, 1.35);
    funz_Pt3->SetParameters(70, 1.32, 0.005);
    funz_Pt3->SetParLimits(2, 0.001, 0.01);
    funz_Pt3->SetParLimits(1, 1.32, 1.322);
    //
    TF1* funz_Pt4= new TF1("funz_Pt4", "gaus(0)", 1.3, 1.35);
    funz_Pt4->SetParameters(130, 1.32, 0.005);
    //
    TF1* funz_Pt5= new TF1("funz_Pt5", "gaus(0)", 1.3, 1.35);
    funz_Pt5->SetParameters(170, 1.32, 0.005);
    //
    TF1* funz_Pt6= new TF1("funz_Pt6", "gaus(0)", 1.3, 1.35);
    funz_Pt6->SetParameters(300, 1.32, 0.005);
    funz_Pt6->SetParLimits(0, 250, 350);
    //funz_Pt6->SetParLimits(2, 0, 0.005);

    hmass_Pt3->Fit("funz_Pt3");
    hmass_Pt4->Fit("funz_Pt4");
    hmass_Pt5->Fit("funz_Pt5");
    hmass_Pt6->Fit("funz_Pt6");
    c_spettri_m_Pt_part->Update();
    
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
    double bin_width= (1.35-1.3)/30; 
    double integrale_Pt3= funz_Pt3->Integral(mu_Pt3-3*sigma_Pt3, mu_Pt3+3*sigma_Pt3)/bin_width;
    double integrale_Pt4= funz_Pt4->Integral(mu_Pt4-3*sigma_Pt4, mu_Pt4+3*sigma_Pt4)/bin_width;
    double integrale_Pt5= funz_Pt5->Integral(mu_Pt5-3*sigma_Pt5, mu_Pt5+3*sigma_Pt5)/bin_width;
    double integrale_Pt6= funz_Pt6->Integral(mu_Pt6-3*sigma_Pt6, mu_Pt6+3*sigma_Pt6)/bin_width;
    vector<double> dati_recMC={integrale_Pt3, integrale_Pt4, integrale_Pt5, integrale_Pt6};
    cout<<"dati delle ricostruite montecarlo: ";
    for(vector<double>::const_iterator it= dati_recMC.begin(); it != dati_recMC.end(); it++){
        cout<<*it<< " ";
    }
    cout<<" "<<endl;
    #pragma endregion
    //
    #pragma region  //calcolo Axepsilon
     vector<double> Pt_x= { 1.25, 1.75, 2.25, 2.75};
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
    TGraphErrors* acc_eff= new TGraphErrors(size, Pt_x.data(), accettanza.data(),err_x_acc.data(), err_y_acc.data() );
    TCanvas* c_acc= new TCanvas("c_acc", "grafico accettanza x efficienza", 800, 600);
    c_acc->cd();
    acc_eff->Draw("AP.");
    acc_eff->SetMarkerStyle(21);
    //
    cout<<"valori di accettanza x efficienza (antiparticelle): "<<endl;
     for(int i=0; i<size; i++){
        cout<<accettanza[i]<< " +/- "<< err_y_acc[i]<<endl;
      }
    cout<<" "<<endl;
    //
    #pragma endregion
    //
    #pragma region //GRAFICO COMPLETO SPETTRO PT
     TFile* input_gauss= new TFile("grafici_parametri.root", "READ");
    TGraphErrors* spettro_Pt_cov= (TGraphErrors*)input_gauss->Get("spettro_Pt_TGraphErrors_covarianza");
    TGraphErrors* spettro_Pt_no_cov= (TGraphErrors*)input_gauss->Get("spettro_Pt_TGraphErrors_no_covarianza");
    for(int i=0; i<4; i++){
        spettro_Pt_cov->SetPoint(i, spettro_Pt_cov->GetPointX(i),(spettro_Pt_cov->GetPointY(i))/accettanza[i] );
        spettro_Pt_cov->SetPointError(i, spettro_Pt_cov->GetErrorX(i),(spettro_Pt_cov->GetErrorY(i))/accettanza[i] );
        spettro_Pt_no_cov->SetPoint(i, spettro_Pt_no_cov->GetPointX(i),(spettro_Pt_no_cov->GetPointY(i))/accettanza[i] );
        spettro_Pt_no_cov->SetPointError(i, spettro_Pt_no_cov->GetErrorX(i),(spettro_Pt_no_cov->GetErrorY(i))/accettanza[i] );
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
    #pragma endregion

    input_gauss->Close(); //chiudo il file aperto in precedenza
    //
    TFile* output= new TFile("grafici_accettanza_efficienza.root", "UPDATE");
    c_hist_gen->Write("istogramma generate antiparticelle", TObject::kOverwrite);
    hmass_Pt3->Write("istogramma Pt3 rec antiparticelle",  TObject::kOverwrite);
    hmass_Pt4->Write("istogramma Pt4 rec antiparticelle",  TObject::kOverwrite);
    hmass_Pt5->Write("istogramma Pt5 rec antiparticelle",  TObject::kOverwrite);
    hmass_Pt6->Write("istogramma Pt6 rec antiparticelle",  TObject::kOverwrite);
    acc_eff->Write("grafico accettanzaxefficienza antiparticelle", TObject::kOverwrite );
    c_spettri->Write("spettri in Pt con accxeff antiparticelle", TObject::kOverwrite);
    spettro_Pt_cov->Write("spettro_Pt_covarianza antiparticelle  (con la covarianza)", TObject::kOverwrite);
     spettro_Pt_no_cov->Write("spettro_Pt antiparticelle (senza la covarianza)", TObject::kOverwrite);
    //salvo il grafico su un file .root in modo che poi i dati dello spettro possano essere pescati dal file MC_particelle per mettere tutto su un solo file

    output->Close();

    


}