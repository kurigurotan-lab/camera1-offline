/*
Author: H. Katagiri
generated on April 18, 2019
Modified on 06/05/2019

 simple plot histogram

How to use
For example,
(icrhome02)~/work/gammaeye2/19030201_track_in_scinti_scatnum/build/result1/ana10 % root -b plot.C 

root
root [0] .x ./plotOrder.C("./ana0.2m4MeV_15P5.root")

 */

///// user configurations
// used in ana.cc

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

void plot(TString input_file="./ana0.1m4MeV1.0mm1.0eres.root", TString output_file="./plot.pdf") {

  TFile *tfile = new TFile(input_file);

  //// plot 
  // pallete                                                                   
  TStyle *gStyle=new TStyle("plain","style");
  setStyle(gStyle);

  TCanvas c1("c1","fiber Compton",600,500);
  c1.Draw();
  //

  TH1D *h = gROOT-> FindObject("diff_ncluster_nint");
  //
  TAxis *ax=h->GetXaxis();
  ax->SetTitle("No. clusters - No. interactions");  
  TAxis *ay=h->GetYaxis();
  ay->SetTitle("Number of Events");
  h->UseCurrentStyle();
  h->SetStats(kTRUE);
  h->Draw();
  c1.Update();
  c1.Print(output_file,"pdf");

  tfile->Close();
}
