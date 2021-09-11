/*
Author: H. Katagiri
generated on April 18, 2019

for plotting energy resolution as a function of energy

How to use
For example,
(icrhome02)~/work/gammaeye2/19030201_track_in_scinti_scatnum/build/result1/ana2 % root -b plotEres.C

 */

///// user configurations

// used in ana.cc
TF1 Eres("eres","TMath::Sqrt(30.*x)/30.",0.,10.);// Energy resolution estimated by CALET, 6p.e./MIP, 2MeV/g cm^-2 => ~ 6p.e./0.2MeV => N=30p.e. (E/MeV)

TF1 EresRatio("eresratio","eres/x*100.",0.,10.);// Energy resolution estimated by CALET, 6p.e./MIP, 2MeV/g cm^-2 => ~ 6p.e./0.2MeV => N=30p.e. (E/MeV)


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
  gStyle->SetHistLineWidth(1.5);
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

void plotEres(TString output_file="./plotEres.pdf") {

  //// plot 
  // pallete                                                                   
  TStyle *gStyle=new TStyle("plain","style");
  setStyle(gStyle);

  TCanvas c1("c1","fiber Compton",600,500);
  c1.Draw();
  //
  TAxis *ax=Eres.GetXaxis();
  ax->SetTitle("Energy (MeV)");  
  TAxis *ay=Eres.GetYaxis();
  ay->SetTitle("Energy resolution #sigma_{E} (MeV)");
  Eres.UseCurrentStyle();
  Eres.Draw();
  c1.Update();
  c1.Print(output_file+"(","pdf");

  TAxis *ax=EresRatio.GetXaxis();
  ax->SetTitle("Energy (MeV)");  
  TAxis *ay=EresRatio.GetYaxis();
  ay->SetTitle("#sigma_{E}/E (%)");
  EresRatio.UseCurrentStyle();
  EresRatio.Draw();
  c1.Update();
  c1.Print(output_file+")","pdf");
}
