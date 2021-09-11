/*
Author: H. Katagiri
generated on April 2, 2019

How to use
For example,
(icrhome02)~/work/gammaeye2/19030201_track_in_scinti_scatnum/build/result1/ana1 % root -b plotA;;.C 
 */

///// user configurations

const Int_t nEnergy=5;
const Double_t Energy[nEnergy]={2,4,6,8,10};
const Double_t scatSize = 1.0;
/////// end of user configurations

const double Me=0.5109989461; //MeV from Particle Data Group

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
  //  gStyle->SetOptTitle(1);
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

void plotAll(TString output_file="./plotAll.pdf") {

  // pallete                                                                   
  TStyle *gStyle=new TStyle("plain","style");
  setStyle(gStyle);
  TCanvas c1("c1","fiber Compton",600,500);
  //  c1.Draw();
  c1.Print(output_file+"[","pdf");

  TFile* fin[nEnergy];
  TH1D* he0[nEnergy];
  TH1D *htheta0[nEnergy];
  TH1D *hdtheta0knowne[nEnergy];
  TH1D *hdtheta0[nEnergy];

  Double_t sigma_e[nEnergy];
  Double_t sigma_theta0knowne[nEnergy];  
  Double_t sigma_theta0[nEnergy];  

  //// loop for energies                                                       
  for (Int_t i=0;i<nEnergy;i++){
    TString input_file;
    input_file.Form("ana%2.1fm%.0fMeV.root", scatSize, Energy[i]);
    cout << input_file << endl; 
    fin[i] = new TFile(input_file);
    // read hist
    he0[i]= (TH1D *) fin[i]->Get("e0");
    htheta0[i]= (TH1D *) fin[i]->Get("theta0");
    hdtheta0knowne[i]= (TH1D *) fin[i]->Get("dtheta0knowne");
    hdtheta0[i]= (TH1D *) fin[i]->Get("dtheta0");
    //// plot
    TString tenetxt;
    tenetxt.Form("%.0fMeV",Energy[i]);
    TText tene;

    // energy
    TAxis *ax=he0[i]->GetXaxis();
    ax->SetTitle("E_{0}^{kin} - E_{0}^{true} (keV)");  
    TAxis *ay=he0[i]->GetYaxis();
    ay->SetTitle("Number of Events");
    he0[i]->UseCurrentStyle();
    he0[i]->Draw();
    tene.DrawTextNDC(0.4,0.9,tenetxt);
    c1.Update();
    c1.Print(output_file,"pdf");
    //
    ax=htheta0[i]->GetXaxis();
    ax->SetTitle("#theta_{0}^{true} (degree)");  
    ay=htheta0[i]->GetYaxis();
    ay->SetTitle("Number of Events");
    htheta0[i]->UseCurrentStyle();
    TF1 *f1 = new TF1("f1","[0]*(1./(1.+[1]*(1.-TMath::Cos(x*TMath::DegToRad()))))**2*((1.+(TMath::Cos(x*TMath::DegToRad()))**2)/2.)*(1.+([1]**2*(1.-TMath::Cos(x*TMath::DegToRad()))**2)/((1.+(TMath::Cos(x*TMath::DegToRad()))**2)*(1.+[1]*(1.-TMath::Cos(x*TMath::DegToRad()))))) * TMath::Sin(x*TMath::DegToRad()) "); // dSigma/dOmega * dOmega, Omega = 2pi (1-cos(theta)) dOmega= 2pi*sin(theta)
    f1->FixParameter(1,Energy[i]/Me);
    //  htheta0[i]->Draw();
    htheta0[i]->Fit(f1,"","",0.,180.);
    tene.DrawTextNDC(0.4,0.9,tenetxt);
    //  c1.SetLogy();
    c1.Update();
    c1.Print(output_file,"pdf");

    //
    ax=hdtheta0knowne[i]->GetXaxis();
    ax->SetTitle("#theta_{0}^{kin} - #theta_{0}^{true} (degree)");  
    ay=hdtheta0knowne[i]->GetYaxis();
    ay->SetTitle("Number of Events");
    hdtheta0knowne[i]->UseCurrentStyle();
    hdtheta0knowne[i]->Draw();
    //  c1.SetLogy();
    hdtheta0[i]->SetLineStyle(2);
    hdtheta0[i]->Draw("same");

    auto leg=new TLegend(0.55,0.5,0.75,0.7);
    leg->AddEntry(hdtheta0knowne[i],"known E_{0}");
    leg->AddEntry(hdtheta0[i],"unknown E_{0}");
    leg->UseCurrentStyle();
    leg->SetFillColor(10);
    leg->Draw();

    tene.DrawTextNDC(0.4,0.9,tenetxt);
    c1.Update();
    c1.Print(output_file,"pdf");

    ////
    sigma_e[i] = he0[i]->GetRMS(); // standard deviation
    sigma_theta0knowne[i] = hdtheta0knowne[i]->GetRMS(); // standard deviation
    sigma_theta0[i] = hdtheta0[i]->GetRMS(); // standard deviation
  }

  // energy
  TGraph *ge0=new TGraph(nEnergy, Energy, sigma_e);
  ax=ge0->GetXaxis();
  ax->SetTitle("Energy (MeV)");
  ay=ge0->GetYaxis();
  ay->SetTitle("#Delta E (keV)");
  ge0->SetMinimum(0.);
  ge0->SetMaximum(15.);
  ge0->SetMarkerStyle(20);
  ge0->SetMarkerSize(2);
  ge0->Draw("AP");  
  c1.Update();
  c1.Print(output_file,"pdf");

  //  
  TGraph *gtheta0knowne=new TGraph(nEnergy, Energy, sigma_theta0knowne);
  TGraph *gtheta0=new TGraph(nEnergy, Energy, sigma_theta0);
  ax=gtheta0knowne->GetXaxis();
  ax->SetTitle("Energy (MeV)");
  ay=gtheta0knowne->GetYaxis();
  ay->SetTitle("#Delta #theta_{0} (degree)");
  gtheta0knowne->SetMinimum(0.);
  gtheta0knowne->SetMaximum(0.8);
  gtheta0knowne->SetMarkerStyle(20);
  gtheta0knowne->SetMarkerSize(2);
  gtheta0knowne->Draw("AP");  

  gtheta0->SetMarkerStyle(21);
  gtheta0->SetMarkerSize(2);
  gtheta0->Draw("P,same");

  auto leg=new TLegend(0.55,0.3,0.75,0.5);
  leg->AddEntry(gtheta0knowne,"known E_{0}","P");
  leg->AddEntry(gtheta0,"unknown E_{0}","P");
  leg->UseCurrentStyle();
  leg->SetFillColor(10);
  //leg->SetTextColor(10);
  leg->Draw();

  c1.Update();
  c1.Print(output_file,"pdf");
  

  c1.Print(output_file+"]","pdf");

}
