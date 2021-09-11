// root ./plot.C

#include "TH1D.h"



void plotAna()
{
  const double primaryGammaE=4.438; // MeV
  const double eRestMass=0.5109989461; //MeV from Particle Data Group

  gStyle->SetPalette(1);
  gStyle->SetHistFillStyle(0);
  gStyle->SetOptTitle(0);
  gStyle->SetLegendBorderSize(0);
  gStyle->SetCanvasColor(10);
  // Frame
  gStyle->SetFrameBorderMode(0);
  gStyle->SetFrameFillColor(0);
  // Pad
  gStyle->SetPadBorderMode(0);
  gStyle->SetPadColor(0);
  // 
  gStyle->SetStatColor(0);

  // config of graphics
  gStyle->SetPadBottomMargin(0.15);
  gStyle->SetPadLeftMargin(0.18);
  //gStyle->SetTitleYOffset(5.);
  //gStyle->SetTitleXOffset(0.1);

  file = new TFile("ana.root");

  file-> ls();
  file->cd();

  gROOT-> Reset();
  canvas = new TCanvas("my canvas", "Geant4 Plot",10, 10, 600, 600);
  // stat
  gStyle->SetStatFontSize(0.04);
  gStyle->SetStatW(0.20);
  gStyle->SetStatH(.15);
  gStyle->SetStatX(.98);
  gStyle->SetStatY(.98);
  gStyle->SetOptStat("neuo");

  canvas-> Draw();

  TH1D *h1= gROOT-> FindObject("theta");
  TAxis *ax=h1->GetXaxis();
  ax->SetTitle("#theta (degree)");
  ax->SetTitleSize(0.05);
  ax->SetTitleOffset(1.0);
  ax->SetLabelSize(0.04);
  ax->SetRangeUser(0.,90.);
  //ax->SetNdivisions(6);

  TAxis *ay=h1->GetYaxis();
  ay->SetTitle("Number of Events");
  ay->SetTitleOffset(1.7);
  ay->SetTitleSize(0.05);
  ay->SetLabelSize(0.04);
  TF1 *f1 = new TF1("f1","[0]*(1./(1.+[1]*(1.-TMath::Cos(x*TMath::DegToRad()))))**2*((1.+(TMath::Cos(x*TMath::DegToRad()))**2)/2.)*(1.+([1]**2*(1.-TMath::Cos(x*TMath::DegToRad()))**2)/((1.+(TMath::Cos(x*TMath::DegToRad()))**2)*(1.+[1]*(1.-TMath::Cos(x*TMath::DegToRad()))))) * TMath::Sin(x*TMath::DegToRad()) "); // dSigma/dOmega * dOmega, Omega = 2pi (1-cos(theta)) dOmega= 2pi*sin(theta)
  f1->FixParameter(1,primaryGammaE/eRestMass);

  //  h1->Draw();
  h1->Fit(f1,"","",0.,70.);

  canvas->Update();
  canvas->Print("theta.gif");
  //  gPad->SetLogy(1);


}
