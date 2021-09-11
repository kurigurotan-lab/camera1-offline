/*
Author: H. Katagiri
generated on March 29, 2019
Modified on Dec 31, 2020  for ROOT 6

How to use
For example, (ROOT 6)
(icrhome02)~/work/gammaeye2/20121801_multiple_compton/build/result1 % root -b 'plotGen.C ( "gen4cm8cmt1.333MeV.root", "gen4cm8cmt1.333MeV.pdf" ,1.333)'

ROOT5 (icrhome02)~/work/gammaeye2/19030201_track_in_scinti_scatnum/build/result1 % root -b plotGen.C "./gen1.0m.root"
 */

///// user configurations
//const Double_t maxNcompton=15.;
const Double_t maxNcompton=10.;
//const Double_t maxEnergySpec=2.;
const Double_t maxEnergySpec=5.;

/////// end of user configurations

void setStyle()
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
  gStyle->SetPadRightMargin(0.2);
  gStyle->SetPadBottomMargin(0.15);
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
  gStyle->SetTitleYOffset(1.7);
  gStyle->SetTitleXOffset(1.2);
  gStyle->SetTitleXSize(0.06);
  gStyle->SetTitleYSize(0.06);
  gStyle->SetTitleX(.2);
  gStyle->SetTitleY(.98);
  gStyle->SetTitleW(.70);
  gStyle->SetTitleH(.05);

  // statistics box      
  gStyle->SetStatFont(42);
  gStyle->SetStatX(0.8);
  gStyle->SetStatY(.95);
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

void plotGen(TString input_file="./gen0.1m4MeV.root",TString output_file="./plotGen0.1m4MeV.pdf", Double_t trueE=4.) {

  //
  Double_t maxEnergySpec = TMath::Ceil(trueE);
  // open file
  tfile = new TFile(input_file);
  
  //// plot 
  // pallete                                                                   
  //  TStyle *gStyle=new TStyle("plain","style");
  setStyle();

  TCanvas c1("c1","fiber Compton",600,500);
  c1.Draw();

  //
  TH1D *h= (TH1D *) gROOT-> FindObject("stat");
  TAxis *ax=h->GetXaxis();
  ax->SetTitle("Status ID");  
  TAxis *ay=h->GetYaxis();
  ay->SetTitle("Number of Events");
  h->UseCurrentStyle();
  //  h->SetMinimum(0.9);
  h->Draw();
  //c1.SetLogy();
  c1.Update();
  c1.Print(output_file+"(","pdf");
  Double_t numgen=h->GetBinContent(1);
  delete h;

  //
  h= (TH1D *)gROOT-> FindObject("edep_total0");
  ax=h->GetXaxis();
  ax->SetTitle("Energy (MeV)");  
  ay=h->GetYaxis();
  ay->SetTitle("Number of Events");
  ax->SetRangeUser(0.,maxEnergySpec);
  h->UseCurrentStyle();
  h->Draw();
  c1.SetLogy();
  c1.Update();
  c1.Print(output_file,"pdf");
  delete h;

  //
  h= (TH1D *)gROOT-> FindObject("edep_total1");
  ax=h->GetXaxis();
  ax->SetTitle("Energy (MeV)");  
  ay=h->GetYaxis();
  ay->SetTitle("Number of Events");
  ax->SetRangeUser(0.,maxEnergySpec);
  h->UseCurrentStyle();
  h->Draw();
  c1.SetLogy();
  c1.Update();
  c1.Print(output_file,"pdf");
  delete h;

  h= (TH1D *)gROOT-> FindObject("track_nstep");
  ax=h->GetXaxis();
  ax->SetTitle("Number of steps");  
  ay=h->GetYaxis();
  ay->SetTitle("Number of Events");
  h->UseCurrentStyle();
  h->Draw();
  c1.SetLogy(0);
  c1.Update();
  c1.Print(output_file,"pdf");
  delete h;

  h= (TH1D *)gROOT-> FindObject("nCompton");
  ax=h->GetXaxis();
  ax->SetTitle("Number of Compton scatterings");  
  ax->SetRangeUser(0.,maxNcompton);
  ay=h->GetYaxis();
  ay->SetTitle("Number of Events");
  h->UseCurrentStyle();
  h->Draw();
  c1.SetLogy(1);
  c1.Update();
  c1.Print(output_file,"pdf");

  TH1D *heff = (TH1D *)h->Clone();
  heff->SetName("efficiency");
  heff->SetTitle("efficiency");  
  heff->Sumw2();
 // important to calculate the correct errors, should be called before Divide, Scale
  heff->Scale(1./numgen);
  ay=heff->GetYaxis();
  ay->SetTitle("Efficiency");
  heff->UseCurrentStyle();
  heff->SetStats(0);
  heff->SetMarkerStyle(20);
  heff->Draw("EP");
  c1.SetLogy(1);
  c1.Update();
  c1.Print(output_file,"pdf");
  delete h;

  h= (TH1D *)gROOT-> FindObject("deltaposition");
  ax=h->GetXaxis();
  ax->SetTitle("#Delta x (mm)");
  ay=h->GetYaxis();
  ay->SetTitle("Number of Events");
  h->UseCurrentStyle();
  h->SetStats(0);
  h->Draw();
  c1.SetLogy(1);
  c1.Update();
  c1.Print(output_file,"pdf");
  delete h;

  // read tree
  TTree *tree=(TTree*)tfile->Get("treeout");
  std::vector<double> *photoAbsEdep=0; // 
  std::vector<double> *comptonScatPosX=0; // unit is mm
  std::vector<double> *comptonScatPx=0;
  std::vector<double> *comptonScatPy=0;
  std::vector<double> *comptonScatPz=0;

  tree->SetBranchAddress("photoAbsEdep",&photoAbsEdep);
  tree->SetBranchAddress("vertexComptonX",&comptonScatPosX);
  tree->SetBranchAddress("comptonPx",&comptonScatPx);
  tree->SetBranchAddress("comptonPy",&comptonScatPy);
  tree->SetBranchAddress("comptonPz",&comptonScatPz);

  TH1D *hncompton = (TH1D *)gROOT-> FindObject("nCompton");
  ax=hncompton->GetXaxis();
  ax->SetTitle("Number of Compton scatterings");  
  ax->SetRangeUser(0.,maxNcompton);
  ay=hncompton->GetYaxis();
  ay->SetTitle("Number of Events");
  TH1D *hnphotoabs = (TH1D *)hncompton->Clone();
  hnphotoabs->SetName("photoabsRatio");
  hnphotoabs->SetTitle("photoabsRatio");  
  hnphotoabs->Reset();

  // 2D histogram of energy deposits of each interactions vs nCompton
  TH2D *hedep_ncomp = new TH2D("hedep_ncomp","Energy deposits vs No. compton",(Int_t)maxNcompton-2,2.5,maxNcompton+0.5, 100, 0.,maxEnergySpec);

  Int_t nevents=(Int_t)tree->GetEntries();
  cout<<"number of events = "<<nevents<<endl;
  cout <<"Start event loop..."<<endl;
  for(Int_t j=0;j<nevents;j++){
    Int_t jprint=j%10000;
    if(jprint==0){ cout<<"nevent = "<<j<<endl; }
    tree->GetEntry(j);

    Double_t ncompton=(Double_t)comptonScatPosX->size();
    Double_t nphotoabs=(Double_t)photoAbsEdep->size();
    //std::cout << "No. Compton and No. photoabs.(1= with photoabsorption)" << ncompton << " " << nphotoabs << std::endl;
    //    if (nphotoabs > 0.) {
    //  std::cout << "The event with photoabsorption and " << ncompton << " Compton scatterings." << std::endl;
    // }
    if (nphotoabs > 0.) 
      hnphotoabs->Fill(ncompton);

    if (ncompton > 2) { // obtain edep
      std::vector<TLorentzVector> g4p(ncompton);
      for (Int_t k=0; k<ncompton;k++) {
	TVector3 gp(comptonScatPx->at(k),comptonScatPy->at(k),comptonScatPz->at(k));
	g4p[k].SetVectM(gp,0.);// m=0 for gamma rays. It can work. 
      }
      hedep_ncomp->Fill(ncompton,trueE-g4p[0].Energy());
      for (Int_t k=1; k<ncompton;k++)
	hedep_ncomp->Fill(ncompton,g4p[k-1].Energy()-g4p[k].Energy());
    }
  }

  // check error bar
  //  Double_t nall3=hncompton->GetBinContent(3);
  //  Double_t nphabs3=hnphotoabs->GetBinContent(3);
  //  std::cout << "Estimated error of bin 3, No. of all, photoabs, ratio " 
  //	    << nall3 << " " << nphabs3 << " " 
  //	    << TMath::Sqrt(nphabs3/nall3/nall3 
  //			   + nphabs3*nphabs3/nall3/nall3/nall3) << std::endl;
  //
  hnphotoabs->Sumw2(); // important to calculate the correct errors, should be called before Divide
  hnphotoabs->Divide(hncompton);
  ay=hnphotoabs->GetYaxis();
  ay->SetTitle("Photoabsorbed-event ratio");
  hnphotoabs->UseCurrentStyle();
  hnphotoabs->SetStats(0);
  hnphotoabs->SetMarkerStyle(20);
  hnphotoabs->Draw("EP");
  // check error bar
  // std::cout << "Error of bin 3 " << hnphotoabs->GetBinError(3) << std::endl; // OK
  c1.SetLogy(1);
  c1.Update();
  c1.Print(output_file,"pdf");

  ax=hedep_ncomp->GetXaxis();
  ax->SetTitle("Number of Compton scatterings");
  ay=hedep_ncomp->GetYaxis();
  ay->SetTitle("Energy (MeV)");
  gStyle->SetPadRightMargin(0.3);  
  hedep_ncomp->SetStats(kFALSE);
  hedep_ncomp->UseCurrentStyle();
  hedep_ncomp->Draw("colz");
  c1.SetLogy(0);
  //  c1.SetLogz(1);
  c1.Update();
  c1.Print(output_file+")","pdf");

  tfile->Close();
}
