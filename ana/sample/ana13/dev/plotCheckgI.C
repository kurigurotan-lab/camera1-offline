/*
Author: H. Katagiri
generated on April 7, 2019

for check gImath.h

How to use
For example,
(icrhome02)~/work/gammaeye2/19030201_track_in_scinti_scatnum/build/result1/ana1 % root -b plot.C "./ana.root"
 */

///// user configurations
const double primaryGammaE=4.; // MeV
/////// end of user configurations

const double Me=0.5109989461; //MeV from Particle Data Group

#include "gImath.h"
#include "gImath.cc"




Double_t KleinNishinaTF1(Double_t *x, Double_t *par)
{
  /* 
    x[0] : scattering angle [degree]  
    par[0] : normalization. given 1, this gives actual cross section   
    par[1] : energy of incident photon (MeV)                                     */
  if (x[0] > 180. || x[0] < 0.) {
    TF1::RejectPoint();
    return 0;
  }
  // x must not change in functionpar[1] (can be fixed outside the function 
  // must not change par[1] (can be fixed outside the function 
  return par[0]*gImath::KleinNishinaSolid(x[0],par[1]);
}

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
  gStyle->SetHistLineWidth(1.5);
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
  
  // gStyle->SetOptStat(0);

  // axis labels                               
  gStyle->SetLabelFont(62,"xyz");
  gStyle->SetLabelSize(0.05,"xyz");
  gStyle->SetGridColor(16);
  gStyle->SetNdivisions(505,"X");
  gStyle->SetNdivisions(505,"Y");

  //
  gStyle->SetLegendBorderSize(0);
}

void plotCheckgI(TString input_file="./ana1.0m4MeV.root",TString output_file="./plotCheckgI.pdf") {

  namespace gImath = gI::Math;
  // open file
  tfile = new TFile(input_file);

  //// plot 
  // pallete                                                                   
  TStyle *gStyle=new TStyle("plain","style");
  setStyle(gStyle);

  TCanvas c1("c1","fiber Compton",600,500);
  c1.Draw();

  //
  TH1D *h= gROOT-> FindObject("e0");
  TAxis *ax=h->GetXaxis();
  ax->SetTitle("E_{0}^{kin} - E_{0}^{true} (keV)");  
  TAxis *ay=h->GetYaxis();
  ay->SetTitle("Number of Events");
  h->UseCurrentStyle();
  h->Draw();
  c1.Update();
  c1.Print(output_file+"(","pdf");
  delete h;

  //
  h= (TH1D *)gROOT-> FindObject("theta0");
  ax=h->GetXaxis();
  ax->SetTitle("#theta_{0}^{true} (degree)");  
  ay=h->GetYaxis();
  ay->SetTitle("Number of Events");
  h->UseCurrentStyle();
  //TF1 *f0 = new TF1("f0", gImath::KleinNishina,0.,180.,2);
  //TF1 *f1 = new TF1("f1", "f0* TMath::Sin(x*TMath::DegToRad()) ",0.,180.,2);
  //  TF1 *f1 = new TF1("f1", gImath::KleinNishinaSolid,0.,180.,2);
  TF1 *f1 = new TF1("f1", KleinNishinaTF1,0.,180.,2);
  f1->FixParameter(1,primaryGammaE);
  f1->SetParameter(0,1);
  Double_t norm=f1->Integral(0.,180.);
  cout << "Sum of function is " << norm << endl;
  //  f1->SetParameter(0,1.e+26);
  f1->SetParameter(0,h->GetSumOfWeights()/norm);
  //  f1->Draw();
  //  h->Draw();
  h->Fit(f1,"","",0.,180.);
  //  c1.SetLogy();
  c1.Update();
  c1.Print(output_file,"pdf");
  delete h;

  //
  h= (TH1D *)gROOT-> FindObject("dtheta0knowne");
  ax=h->GetXaxis();
  ax->SetTitle("#theta_{0}^{kin} - #theta_{0}^{true} (degree)");  
  ay=h->GetYaxis();
  ay->SetTitle("Number of Events");
  h->UseCurrentStyle();
  h->Draw();
  //  c1.SetLogy();
  h2= (TH1D *)gROOT-> FindObject("dtheta0");
  h2->SetLineStyle(2);
  h2->Draw("same");
  auto leg=new TLegend(0.55,0.5,0.75,0.7);
  leg->AddEntry(h,"known E_{0}");
  leg->AddEntry(h2,"unknown E_{0}");
  leg->UseCurrentStyle();
  leg->SetFillColor(10);
  leg->Draw();

  c1.Update();
  c1.Print(output_file+")","pdf");
  delete h;
  delete h2;

  tfile->Close();
}
