/*
Author: H. Katagiri
generated on April 18, 2019
Modified on 24/04/2019

How to use
For example,
(icrhome02)~/work/gammaeye2/19030201_track_in_scinti_scatnum/build/result1/ana7 % root -b plotOrderAll.C 

root
root [0] .L ./plotOrderAll.C
root [1] TGraph g=plotOrder("./ana0.2m4MeV_15P5.root")

 */

///// user configurations
// used in ana.cc
const Int_t minNcompton=3;// more than 2
const Int_t maxNcompton=10;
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


void plotOrderAll(TString output_file="./plotOrderAll.pdf") {

  //// plot 
  // pallete                                                                   
  TStyle *gStyle=new TStyle("plain","style");
  setStyle(gStyle);

  TCanvas c1("c1","fiber Compton",600,500);
  c1.Draw();
  //
  c1.Print(output_file+"[","pdf");
  
  Double_t xres_sigmas[]={0.1,0.5,1.0,2.0,3.0};
  const Int_t nxres=5;
  Double_t eres_factors[]={1.0};
  const Int_t neres=1;

  TGraphErrors* g[nxres][neres];
  for (Int_t i=0;i<nxres;i++) {
    for (Int_t j=0;j<neres;j++) {
      TString input_file;
      input_file.Form("./ana0.2m4MeV%2.1fmm%2.1feres.root",xres_sigmas[i],eres_factors[j]);
      g[i][j]=plotOrder(input_file);
      //      std::cout  << input_file << std::endl;
    }
  }
  
  g[0][0]->GetYaxis()->SetRangeUser(0.0,1.0);
  g[0][0]->Draw("APX"); // X is without error bars
  auto leg=new TLegend(0.22,0.25,0.42,0.55);
  TString tleg;
  tleg.Form("%2.1fmm",xres_sigmas[0]);
  leg->AddEntry(g[0][0],tleg);
  for (Int_t i=1;i<nxres;i++) {
    g[i][0]->SetMarkerStyle(21+i); //
    g[i][0]->Draw("PX,same"); 
    tleg.Form("%2.1fmm",xres_sigmas[i]);
    leg->AddEntry(g[i][0],tleg);
  }
  leg->SetFillColor(10);
  leg->Draw();

  c1.Update();
  c1.Print(output_file,"pdf");

  //////

  const Int_t nxres2=1;
  Double_t xres_sigmas2[]={1.0};
  const Int_t neres2=5;
  Double_t eres_factors2[]={0.1,0.5,1.0,2.0,3.0};

  TGraphErrors* ge[nxres2][neres2];
  for (Int_t i=0;i<nxres2;i++) {
    for (Int_t j=0;j<neres2;j++) {
      TString input_file;
      input_file.Form("./ana0.2m4MeV%2.1fmm%2.1feres.root",xres_sigmas2[i],eres_factors2[j]);
      ge[i][j]=plotOrder(input_file);
    }
  }

  ge[0][0]->GetYaxis()->SetRangeUser(0.0,1.0);
  ge[0][0]->Draw("APX"); // X is without error bars
  auto leg2=new TLegend(0.22,0.2,0.42,0.5);
  tleg.Form("#times %2.1f",eres_factors2[0]);
  leg2->AddEntry(g[0][0],tleg);
  for (Int_t i=1;i<neres2;i++) {
    ge[0][i]->SetMarkerStyle(21+i); //
    ge[0][i]->Draw("PX,same"); 
    tleg.Form("#times %2.1f",eres_factors2[i]);
    leg2->AddEntry(ge[0][i],tleg);
  }

  leg2->SetFillColor(10);
  leg2->Draw();

  c1.Update();
  c1.Print(output_file,"pdf");

  c1.Print(output_file+"]","pdf");
}

TGraphErrors* plotOrder(TString input_file) {

  TFile *tfile = new TFile(input_file);

  TH1D *hcorrect = gROOT-> FindObject("correct_order");
  TH1D *hfalse = gROOT-> FindObject("false_order");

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
  TGraphErrors *tg=new TGraphErrors(ng,xg,yg,xg_err,yg_err);

  tg->SetTitle("Probability of correct orders");
  TAxis *ax=tg->GetXaxis();
  //  ax->SetTitle("Number of Compton scatterings");  
  ax->SetTitle("Number of interactions");  
  TAxis *ay=tg->GetYaxis();
  ay->SetTitle("Probability of correct orders");
  ay->SetRangeUser(0.,1.);

  tg->UseCurrentStyle();
  tg->SetMarkerStyle(20);
  tg->SetMarkerSize(2);
  tfile->Close();

  return tg;
}
