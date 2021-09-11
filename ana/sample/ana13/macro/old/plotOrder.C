/*
Author: H. Katagiri
generated on April 18, 2019
Modified on 1/1/2021 for ROOT 6

How to use
For example,
(icrhome02)~/work/gammaeye2/20121801_multiple_compton/build/result1/ana1 % root -b 'plotOrder.C ("./ana0.5m4MeV.root ", "./ana0.5m4MeV.pdf")'

root
root [0] .x ./plotOrder.C("./ana0.2m4MeV_15P5.root")

 */

///// user configurations
// used in ana.cc
const Int_t minNcompton=3;// more than 2
//const Int_t maxNcompton=8;
const Int_t maxNcompton=12;
//const Int_t maxNcompton=14;

/////// end of user configurations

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
  gStyle->SetOptTitle(1);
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
}

void plotOrder(TString input_file="./ana0.2m4MeV1.0mm1.0eres.root", TString output_file="./plotOrder.pdf") {

  TFile *tfile = new TFile(input_file);

  //// plot 
  // pallete                                                                   
  TStyle *gStyle=new TStyle("plain","style");
  setStyle(gStyle);

  TCanvas c1("c1","fiber Compton",600,500);
  c1.Draw();
  //

  TH1D *hcorrect = (TH1D *)gROOT-> FindObject("correct_order");
  TH1D *hfalse = (TH1D *)gROOT-> FindObject("false_order");

  // make graph
  const Int_t ng=maxNcompton-minNcompton+1;
  Double_t xg[ng],xg_err[ng];
  Double_t yg[ng],yg_err[ng];
  for (Int_t i=0;i<ng;i++) {
    xg[i]=(Double_t)(minNcompton+i);
    xg_err[i]=0.;
    Int_t bin=hcorrect->FindBin(xg[i]);
    Double_t ncorrect=hcorrect->GetBinContent(bin);
    //    cout << i << " " << bin << " " << ncorrect << endl;
    bin=hfalse->FindBin(xg[i]);
    Double_t nfalse=hfalse->GetBinContent(bin);;
    Double_t ntot=ncorrect+nfalse;
    yg[i] = ncorrect/ntot;
    if (nfalse == 0) {
      yg_err[i] = TMath::Sqrt(yg[i]*yg[i]*(1./ncorrect));
    } else if (ncorrect == 0) {
    yg_err[i] = TMath::Sqrt(yg[i]*yg[i]*(1./nfalse));
    } else
      yg_err[i] = TMath::Sqrt(yg[i]*yg[i]*(1./ncorrect+1./nfalse));
  }
  TGraphErrors *tg= new TGraphErrors(ng,xg,yg,xg_err,yg_err);
  
  //
  TAxis *ax=hcorrect->GetXaxis();
  //  ax->SetTitle("Number of Compton scatterings");  
  ax->SetTitle("Number of interactions");  
  TAxis *ay=hcorrect->GetYaxis();
  ay->SetTitle("Number of Events");
  hcorrect->UseCurrentStyle();
  hcorrect->SetStats(kTRUE);
  hcorrect->Draw();
  c1.Update();
  c1.Print(output_file+"(","pdf");

  ax=hfalse->GetXaxis();
  //  ax->SetTitle("Number of Compton scatterings");  
  ax->SetTitle("Number of interactions");  
  ay=hfalse->GetYaxis();
  ay->SetTitle("Number of Events");
  hfalse->UseCurrentStyle();
  hfalse->SetStats(kTRUE);
  hfalse->Draw();
  c1.Update();
  c1.Print(output_file,"pdf");

  tg->SetTitle("Probability of correct orders");
  ax=tg->GetXaxis();
  //  ax->SetTitle("Number of Compton scatterings");  
  ax->SetTitle("Number of interactions");  
  ay=tg->GetYaxis();
  ay->SetTitle("Probability of correct orders");
  ay->SetRangeUser(0.,1.);

  tg->UseCurrentStyle();
  tg->SetMarkerStyle(20);
  tg->SetMarkerSize(2);
  //  tg->SetMinimum();
  tg->Draw("AP");
  c1.Update();
  c1.Print(output_file+")","pdf");

  tfile->Close();
}
