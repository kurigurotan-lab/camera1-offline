/*
Author: H. Katagiri
generated on March 29, 2019
modifed on Jan 29, 2021 

How to use

For example,
(icrhome02)~/work/gammaeye2/19030201_track_in_scinti_scatnum/build/result1 %  root -b plotGenAll.C

You need to merge root files by hadd like
(icrhome02)~/work/gammaeye2/20121801_multiple_compton/build/result3 % hadd gen8cm8cmt1.333MeV_all.root gen8cm8cmt1.333MeV_*.root


You can see the result by 
evince plotGenAll.pdf &
, for example
 */

#include <vector>
#include <math.h>

///// user configurations

const Int_t nData=1;
// (icrhome02)~/work/gammaeye2/19030201_track_in_scinti_scatnum/build/result1 % ls -1 gen*.root | awk '{print "\""  $1 "\"" ","}'
const Double_t scatThickness[nData]={
  8
};
const Double_t scatThicknessErr[nData]={
  0
};

const Double_t scatXsize[nData]={
  8
};

const Int_t nEnergy=2;
const Double_t Energy[nEnergy]={1.333,4.438};

const Double_t maxNcompton=10.; // for plot
const Int_t maxNcomptonForSigma=10; // if there is no interaction for n compton scattering, it will fail.
const Int_t maxNcomptonBin=101; // see src/AnaStudio.cc, it must be the same as the nbin of histogram hnCompton

/////// end of user configurations

//// useful constants

const Double_t mm=1.;
const Double_t cm=10.;

//// end of useful constants

void setStyle(TStyle *gstyle)
{
  // pallete                                                                   
  //gStyle->SetPalette(103);
  //  gStyle->SetPalette(72);
  gStyle->SetPalette(56);
  gStyle->SetCanvasColor(10);
  /*
  Double_t r[]    = {0., 0.0, .500, 1., 1.00, 1.0, 1.};
  Double_t g[]    = {0., 0.0, .000, 0., .500, 1.0, 1.};
  Double_t b[]    = {0., 1.0, .500, 0., .000, 0.0, 1.};
  Double_t stop[] = {0, .15, .375, .5, .625, .75, 1.};
  TColor::CreateGradientColorTable(7, stop, r, g, b, 1000);
  */
  // Frame                                                                      
  gStyle->SetFrameBorderMode(0);
  gStyle->SetFrameFillColor(10);

  // Pad                                                                        
  gStyle->SetPadBorderMode(0);
  gStyle->SetPadColor(10);
  gStyle->SetPadTopMargin(0.15);
  gStyle->SetPadLeftMargin(0.2);
  gStyle->SetPadRightMargin(0.22);
  gStyle->SetPadBottomMargin(0.2);
  gStyle->SetPadTickX(1);  //make ticks be on all 4 sides.                     
  gStyle->SetPadTickY(1);

  // histogram                                                                 
  gStyle->SetHistFillStyle(0);
  gStyle->SetHistLineColor(1);
  gStyle->SetHistLineWidth(2);
  gStyle->SetHistFillColor(10);
  
  // histogram title                   
  gStyle->SetOptTitle(0);
  gStyle->SetTitleFillColor(10);
  gStyle->SetTitleSize(0.22);
  gStyle->SetTitleFontSize(2);
  gStyle->SetTitleFont(42);
  gStyle->SetTitleFont(62,"xyz");
  gStyle->SetTitleYOffset(1.4);
  gStyle->SetTitleXOffset(1.2);
  gStyle->SetTitleXSize(0.06);
  gStyle->SetTitleYSize(0.06);
  gStyle->SetTitleX(.1);
  gStyle->SetTitleY(.98);
  gStyle->SetTitleW(.70);
  gStyle->SetTitleH(.05);

  //
  gStyle->SetMarkerSize(2);

  // statistics box      
  gStyle->SetStatFont(42);
  gStyle->SetStatX(.78);
  gStyle->SetStatY(.90);
  gStyle->SetStatW(.15);
  gStyle->SetStatH(.15);
  gStyle->SetStatColor(10);
  
  gStyle->SetOptStat(0);

  // axis labels                               
  gStyle->SetLabelFont(62,"xyz");
  gStyle->SetLabelSize(0.05,"xyz");
  gStyle->SetGridColor(16);
  gStyle->SetNdivisions(505,"X");
  gStyle->SetNdivisions(505,"Y");

  //
  gStyle->SetLegendBorderSize(0);
  //  gStyle->SetLegendFillColor(10);
}

void plotGenAll(TString output_file="./plotGenAll.pdf") {

  // pallete              
  TStyle *gStyle=new TStyle("plain","style");
  setStyle(gStyle);
  TCanvas c1("c1","fiber Compton",600,500);
  //  c1.Draw();
  c1.Print(output_file+"[","pdf");

  TGraphErrors *geff[nEnergy];
  //TGraphErrors *gncompton[nEnergy];
  TGraph *gncompton[nEnergy];
  TGraph *gdeviation[nEnergy];
  TGraph *gisphotoabs[nEnergy];

  //// loop for energies
  for (Int_t i=0;i<nEnergy;i++){
    TString input_files[nData];
    for (Int_t j=0;j<nData;j++) {
      input_files[j].Form("gen%.0fcm%.0fcmt%.3fMeV_all.root",  scatXsize[j], scatThickness[j], Energy[i]); 
      // input_files[j].Form("gen%.1fcm%.1fcmt%.3fMeV.root",  scatXsize[j], scatThickness[j], Energy[i]); 
      //      cout << input_files[j] << endl;
    };

    TFile* fin[nData];
    TH1D* hstat[nData];
    //  TH1D* hnstep[nData];
    TH1D* hnCompton[nData];
    TH1D* hedep_total[nData]; // edep_total1, i.e. after loose cut of energy threshold
    TH1D* hisphotoabs[nData];
    Double_t input_nevents[nData];
    Double_t one_compton[nData],one_compton_err[nData];
    Double_t two_compton[nData],two_compton_err[nData];
    Double_t three_compton[nData],three_compton_err[nData];
    Double_t four_compton[nData],four_compton_err[nData]; // >= 4
    Double_t comp_compton[nData],comp_compton_err[nData]; // >= 3
    Double_t total_abs[nData],total_abs_err[nData];
    Double_t ncompton[nData],ncompton_err[nData];
    Double_t deviation[nData];
    Double_t probphotoabs[nData];
    //// read files
    for (Int_t j=0;j<nData;j++) {
      TString hisphotoabs_name;
      fin[j]= new TFile(input_files[j]);
      hstat[j]=(TH1D *)fin[j]->Get("stat");
      hnCompton[j]=(TH1D *)fin[j]->Get("nCompton");
      hedep_total[j]=(TH1D *)fin[j]->Get("edep_total1");
      hisphotoabs[j]=(TH1D *)fin[j]->Get("photoabs");
      //
      input_nevents[j] = hstat[j]->GetBinContent(1);
      cout << "No. input events : " << input_nevents[j] << endl;
      one_compton[j] = hnCompton[j]->GetBinContent(1+1);
      one_compton_err[j]=TMath::Sqrt(one_compton[j]);
      one_compton[j] /= input_nevents[j];
      one_compton_err[j] /= input_nevents[j];
      
      two_compton[j] = hnCompton[j]->GetBinContent(1+2);
      two_compton_err[j]=TMath::Sqrt(two_compton[j]);
      two_compton[j] /= input_nevents[j];
      two_compton_err[j] /= input_nevents[j];
      
      three_compton[j] = hnCompton[j]->GetBinContent(1+3);
      three_compton_err[j]=TMath::Sqrt(three_compton[j]);
      three_compton[j] /= input_nevents[j];
      three_compton_err[j] /= input_nevents[j];
      
      four_compton[j] = hnCompton[j]->Integral(1+4,maxNcomptonBin);
      four_compton_err[j]=TMath::Sqrt(four_compton[j]);
      four_compton[j] /= input_nevents[j];
      four_compton_err[j] /= input_nevents[j];

      comp_compton[j] = hnCompton[j]->Integral(1+3,maxNcomptonBin);
      comp_compton_err[j]=TMath::Sqrt(comp_compton[j]);
      comp_compton[j] /= input_nevents[j];
      comp_compton_err[j] /= input_nevents[j];
      
      Int_t bin=hedep_total[j]->FindBin(Energy[i]);
      //    cout << bin << endl;
      total_abs[j] = hedep_total[j]->GetBinContent(bin);
      //    cout << total_abs[j] << endl;
      total_abs_err[j]=TMath::Sqrt(total_abs[j]);
      total_abs[j] /= input_nevents[j];
      total_abs_err[j] /= input_nevents[j];

      ncompton[j] = hnCompton[j] -> GetMean();
      ncompton_err[j] = hnCompton[j] -> GetRMS(); // for old ROOT

      probphotoabs[j] = hisphotoabs[j]->GetMean();


    }

    ///
    cout << "Energy " << Energy[i] << endl;
    for (Int_t j=0;j<nData;j++) {
      Double_t total=one_compton[j]+ two_compton[j]+three_compton[j]+four_compton[j];
      cout << "Thickness of scatterer(cm) :" << scatThickness[j] << endl;
      cout << "One compton efficiency : " << one_compton[j] << " /total Compton " << one_compton[j] /total << endl;
      cout << "Two compton efficiency : " << two_compton[j] << " /total Compton " << two_compton[j] /total << endl;
      cout << "Three compton efficiency : " << three_compton[j] << " /total Compton " << three_compton[j] /total << endl;
      cout << "More than 3 compton efficiency : " << four_compton[j] << " /total Compton " << four_compton[j] /total << endl;

      cout << "More than 2 compton efficiency : " << three_compton[j] + four_compton[j] << " /total Compton " << (four_compton[j]+three_compton[j]) /total << endl;


    }

    TGraphErrors *geff1,*geff2,*geff3,*geff4,*geff5;
    geff1=new TGraphErrors(nData,scatThickness,one_compton,scatThicknessErr,one_compton_err);
    geff2=new TGraphErrors(nData,scatThickness,two_compton,scatThicknessErr,two_compton_err);
    geff3=new TGraphErrors(nData,scatThickness,three_compton,scatThicknessErr,three_compton_err);
    geff4=new TGraphErrors(nData,scatThickness,four_compton,scatThicknessErr,four_compton_err);
    geff5=new TGraphErrors(nData,scatThickness,total_abs,scatThicknessErr,total_abs_err);
    geff[i]=new TGraphErrors(nData,scatThickness,comp_compton,scatThicknessErr,comp_compton_err);
    //    gncompton[i]=new TGraphErrors(nData,scatThickness,ncompton,scatThicknessErr,ncompton_err);
    gncompton[i]=new TGraph(nData,scatThickness,ncompton);
    // photoabs
    gisphotoabs[i]=new TGraph(nData,scatThickness,probphotoabs);

    //// plot 
    c1.SetLogy();

    TAxis *ax=geff4->GetXaxis();
    ax->SetTitle("Thickness (cm)");  
    TAxis *ay=geff4->GetYaxis();
    ay->SetTitle("Efficiency");
    geff4->UseCurrentStyle();
    geff4->SetMarkerStyle(23);
    geff4->SetMinimum(1.e-4);
    //geff4->SetMinimum(0.);
    geff4->SetMaximum(1.);
    geff4->Draw("APC");
    
    TString tefftxt;
    tefftxt.Form("%.3fMeV",Energy[i]);
    TText teff;
    teff.DrawTextNDC(0.5,0.9,tefftxt);

    geff2->UseCurrentStyle();
    geff2->SetMarkerStyle(21);
    geff2->Draw("PC,same");

    geff3->UseCurrentStyle();
    geff3->SetMarkerStyle(22);
    geff3->Draw("PC,same");

    geff1->UseCurrentStyle();
    geff1->SetMarkerStyle(20);
    geff1->Draw("PC,same");

    geff5->UseCurrentStyle();
    geff5->SetMarkerStyle(24);
    //  geff5->Draw("PC,same"); // it includes photo-absorption events without Compton scattering, which cannot be used for imaging

    //    auto leg=new TLegend(0.29,0.22,0.56,0.5);
    auto leg=new TLegend(0.25,0.8,0.45,1.0);
    leg->AddEntry(geff1,"1 Compton");
    leg->AddEntry(geff2,"2 Compton");
    leg->AddEntry(geff3,"3 Compton");
    leg->AddEntry(geff4,"#geq 4 Compton");
    //  leg->AddEntry(geff5,"Total absorption");
    leg->UseCurrentStyle();
    leg->SetFillColor(0);
    leg->Draw();

    c1.Update();
    c1.Print(output_file,"pdf");

    ////
    TTree *tree=(TTree*)fin[nData-1]->Get("treeout");
    std::vector<double> *comptonScatPosX=0; // unit is mm
    std::vector<double> *comptonScatPosY=0; // unit is mm

    tree->SetBranchAddress("vertexComptonX",&comptonScatPosX);
    tree->SetBranchAddress("vertexComptonY",&comptonScatPosY);

    Double_t sigma[maxNcomptonForSigma-1]; // sigma[maxNcomptonForSigma-2] is sigma for maxNcomptonForSigma, stating from 2 Conpton
    Double_t nint[maxNcomptonForSigma-1];
    for (Int_t j=0;j<maxNcomptonForSigma-1;j++) {
      sigma[j]=0.;
      nint[j]=0.;
    } 

    Int_t nevents=(Int_t)tree->GetEntries();
    cout<<"number of events = "<<nevents<<endl;
    cout <<"Start event loop..."<<endl;
    for(Int_t j=0;j<nevents;j++){
      Int_t jprint=j%10000;
      if(jprint==0){ cout<<"nevent = "<<j<<endl; }
      tree->GetEntry(j);

      for (Int_t k=0;k<comptonScatPosX->size();k++) {
	TVector2 x(comptonScatPosX->at(k)*mm/cm,comptonScatPosY->at(k)*mm/cm);
	if (k >= 2 && k <= maxNcomptonForSigma) {
	  nint[k-2] += 1.;
	  sigma[k-2] += x.Mod2();
	}
      }
    }

    Double_t ncomp[maxNcomptonForSigma-1], ncomp_err[maxNcomptonForSigma-1];
    for (Int_t j=0;j<maxNcomptonForSigma-1;j++) {
      cout << "No. events of " << j << " interactions " << nint[j] << endl;
      sigma[j] /= TMath::Max(nint[j],1.);
      sigma[j] = TMath::Sqrt(sigma[j]);
      ncomp[j] = (Double_t)j + 2. ;
    }

    c1.SetLogy(0);
    TGraph *gsigma = new TGraph(maxNcomptonForSigma-1,ncomp, sigma);
    ax=gsigma->GetXaxis();
    ax->SetTitle("Number of Compton scattering");  
    ay=gsigma->GetYaxis();
    ay->SetTitle("Deviation (cm)");
    gsigma->UseCurrentStyle();
    gsigma->SetMarkerStyle(20);
    gsigma->Draw("APC");
    teff.DrawTextNDC(0.5,0.9,tefftxt);
    //teff.DrawText((Float_t)maxNcomptonForSigma/2.,TMath::MaxElement(maxNcomptonForSigma-1,sigma)*1.1,tefftxt);
    //    cout << "Maximum of graph :" << TMath::MaxElement(maxNcomptonForSigma-1,sigma) << endl;
    c1.Update();
    c1.Print(output_file,"pdf");

    // deviation
    for (int j=0;j<nData;j++) deviation[j] = gsigma->Eval(ncompton[j]);
    gdeviation[i]=new TGraph(nData,scatThickness,deviation);

  } // Energy

  TAxis *ax=geff[0]->GetXaxis();
  ax->SetTitle("Thickness (cm)");  
  TAxis *ay=geff[0]->GetYaxis();
  ay->SetTitle("Efficiency");
  geff[0]->UseCurrentStyle();
  geff[0]->SetMarkerStyle(20);
  geff[0]->SetMinimum(1.e-4);
  geff[0]->SetMaximum(1.e-1);
  c1.SetLogy();
  geff[0]->Draw("APC");
  auto leg=new TLegend(0.25,0.75,0.45,1.0);
  TString sleg;
  sleg.Form("%.3fMeV",Energy[0]);
  leg->AddEntry(geff[0],sleg);
    
  for (int i=1;i<nEnergy;i++) {
    geff[i]->UseCurrentStyle();
    geff[i]->SetMarkerStyle(20+i);
    geff[i]->Draw("PC,same");
    TString sleg;
    sleg.Form("%.3fMeV",Energy[i]);
    leg->AddEntry(geff[i],sleg);

  }
  leg->UseCurrentStyle();
  leg->SetFillColor(0);
  leg->Draw();
  TLatex tefftot;
  tefftot.DrawLatex(0.5,1.1,"#geq 3 Compton");

  c1.Update();
  c1.Print(output_file,"pdf");

  //
  ax=gncompton[0]->GetXaxis();
  ax->SetTitle("Thickness (cm)");  
  ay=gncompton[0]->GetYaxis();
  ay->SetTitle("#splitline{Average number of}{Compton scatterings}");
  gncompton[0]->UseCurrentStyle();
  c1.SetLogy(0);
  gncompton[0]->SetMarkerStyle(20);
  gncompton[0]->SetMinimum(0.);
  gncompton[0]->SetMaximum(1.5);
  gncompton[0]->Draw("APC");
  leg=new TLegend(0.25,0.3,0.45,0.55);
  sleg.Form("%.3fMeV",Energy[0]);
  leg->AddEntry(gncompton[0],sleg);
    
  for (int i=1;i<nEnergy;i++) {
    gncompton[i]->UseCurrentStyle();
    gncompton[i]->SetMarkerStyle(20+i);
    gncompton[i]->Draw("PC,same");
    TString sleg;
    sleg.Form("%.3fMeV",Energy[i]);
    leg->AddEntry(gncompton[i],sleg);

  }
  leg->UseCurrentStyle();
  leg->SetFillColor(0);
  leg->Draw();
  c1.Update();
  c1.Print(output_file,"pdf");

  ////
  //
  ax=gdeviation[0]->GetXaxis();
  ax->SetTitle("Thickness (cm)");  
  ay=gdeviation[0]->GetYaxis();
  ay->SetTitle("Deviation (cm)");
  gdeviation[0]->UseCurrentStyle();
  gdeviation[0]->SetMarkerStyle(20);
  gdeviation[0]->SetMinimum(-1.e-2);
  gdeviation[0]->SetMaximum(2.);
  c1.SetLogy(0);
  gdeviation[0]->Draw("APC");
  leg=new TLegend(0.25,0.2,0.45,0.45);
  sleg.Form("%.3fMeV",Energy[0]);
  leg->AddEntry(gdeviation[0],sleg);
    
  for (int i=1;i<nEnergy;i++) {
    gdeviation[i]->UseCurrentStyle();
    gdeviation[i]->SetMarkerStyle(20+i);
    gdeviation[i]->Draw("PC,same");
    TString sleg;
    sleg.Form("%.3fMeV",Energy[i]);
    leg->AddEntry(gdeviation[i],sleg);
  }
  leg->UseCurrentStyle();
  leg->SetFillColor(0);
  leg->Draw();
  c1.Update();
  c1.Print(output_file,"pdf");

  // photoabs
  ax=gisphotoabs[0]->GetXaxis();
  ax->SetTitle("Thickness (cm)");  
  ay=gisphotoabs[0]->GetYaxis();
  ay->SetTitle("#splitline{Probability of}{photo absorption}");
  gisphotoabs[0]->UseCurrentStyle();
  gisphotoabs[0]->SetMarkerStyle(20);
  gisphotoabs[0]->SetMinimum(1.e-2);
  gisphotoabs[0]->SetMaximum(0.5);
  c1.SetLogy();
  gisphotoabs[0]->Draw("APC");
  leg=new TLegend(0.25,0.55,0.45,0.8);
  sleg.Form("%.3fMeV",Energy[0]);
  leg->AddEntry(gisphotoabs[0],sleg);
    
  for (int i=1;i<nEnergy;i++) {
    gisphotoabs[i]->UseCurrentStyle();
    gisphotoabs[i]->SetMarkerStyle(20+i);
    gisphotoabs[i]->Draw("PC,same");
    TString sleg;
    sleg.Form("%.3fMeV",Energy[i]);
    leg->AddEntry(gisphotoabs[i],sleg);
  }
  leg->UseCurrentStyle();
  leg->SetFillColor(0);
  leg->Draw();
  c1.Update();
  c1.Print(output_file,"pdf");

  c1.Print(output_file+"]","pdf");

}
