/*
  plot_image_muon.C 
  author: H. Katagiri (Ibaraki Univ.)
  Last update: Oct 14, 2021  


  how to use:
  > cp plot_image_muon.c (your working directory)/plot.C
  Edit plot.C freely.

  If you do not modify plot.C largely, you can execute as follows:

  [katagiri@heag05 ana]$ root plot.C -q -b
  When using "-q" option, ROOT finishes after the execution of the macro.
  -b: ROOT session runs in batch mode, without graphics display. 

  If you want to plot the resulting figure,
  [katagiri@heag05 ana]$ evince ana.pdf &

*/

#include <string.h>    

const TString TreeNameConfig="tree_config";
const TString TreeNameDumpedEvent="tree_dumped_event"; 

void plot(TString data="./ana.root", TString plot="./ana.pdf", Bool_t is_plot=kFALSE){

  if (is_plot == kFALSE)  gROOT->SetBatch(kTRUE);

  TFile *fin=new TFile(data, "read"); // like ana.root
  TTree *tree=(TTree *)fin->Get(TreeNameDumpedEvent);
  Int_t eventid_dumped;
  tree->SetBranchAddress("event_id",&eventid_dumped);

  // configuration at the time of the analysis
  TTree *tree_config=(TTree *)fin->Get(TreeNameConfig);
  char fname[1024];
  Double_t hit_th,sumpe_th,sumpe_x_th,sumpe_y_th;
  Int_t nhit_th, nhit_x_th, nhit_y_th;
  tree_config->SetBranchAddress("input_file",&fname);
  tree_config->SetBranchAddress("hit_th",&hit_th);
  tree_config->SetBranchAddress("sumpe_th",&sumpe_th);
  tree_config->SetBranchAddress("sumpe_x_th",&sumpe_x_th);
  tree_config->SetBranchAddress("sumpe_y_th",&sumpe_y_th);
  tree_config->SetBranchAddress("nhit_th",&nhit_th);
  tree_config->SetBranchAddress("nhit_x_th",&nhit_x_th);
  tree_config->SetBranchAddress("nhit_y_th",&nhit_y_th);
  tree_config->GetEntry(0);
  cout << "Configuration used in the analysis in ana.cc" << endl; 
  cout << "calibrated data used for analysis: " << fname << endl;
  cout << "hit threshold(p.e.): " << hit_th << endl;
  cout << "threshold of sumpe, sumpe on X, sumpe on Y: " << sumpe_th << " " << sumpe_x_th << " " << sumpe_y_th << endl;
  cout << "threshold of nhit, nhit on X, nhit on Y: " << nhit_th << " " << nhit_x_th << " " << nhit_y_th << endl;

  //pad
  gStyle->SetPadTopMargin(0.1);
  gStyle->SetPadLeftMargin(0.15);
  gStyle->SetPadRightMargin(0.15);
  gStyle->SetPadBottomMargin(0.18);
  //histgram
  gStyle->SetTitleYOffset(1.0);
  gStyle->SetTitleXOffset(1.0);
  gStyle->SetTitleXSize(0.07);
  gStyle->SetTitleYSize(0.07);
  // axis labels                               
  gStyle->SetLabelFont(62,"xyz");
  gStyle->SetLabelSize(0.06,"xyz");
  gStyle->SetGridColor(16);
  gStyle->SetNdivisions(505,"X");
  gStyle->SetNdivisions(505,"Y");

  TCanvas *c1=new TCanvas("analysis of fiber camera 1","",0,0,700,500);

  // analysis configuration
  TH2D *hdummy=new TH2D("config","config",1,0.,1.,1,0.,1.);
  hdummy->SetStats(0);
  hdummy->Draw();
  const Int_t nttext=8;
  TText *ttext[nttext];
  ttext[0]=new TText(0.05,0.95,Form("data: %s",fname));
  ttext[1]=new TText(0.05,0.9,Form("hit threshold(p.e.): %.1f",hit_th));

  ttext[2]=new TText(0.05,0.85,Form("threshold of sumpe: %.1f",sumpe_th));
  ttext[3]=new TText(0.05,0.8,Form("threshold of sumpe on X: %.1f",sumpe_x_th));
  ttext[4]=new TText(0.05,0.75,Form("threshold of sumpe on Y: %.1f",sumpe_y_th));

  ttext[5]=new TText(0.05,0.7,Form("threshold of nhit: %d",nhit_th));
  ttext[6]=new TText(0.05,0.65,Form("threshold of nhit on X: %d",nhit_x_th));
  ttext[7]=new TText(0.05,0.6,Form("threshold of nhit on Y: %d",nhit_y_th));

  for (Int_t i=0;i<nttext;i++){
    ttext[i]->SetTextSize(0.03);
    ttext[i]->Draw();
  }
  c1->Update();
  c1->Print(plot+"(");



  // plot sumpe
  TH1D *hsumpe=(TH1D *)fin->Get("sumpe");
  TAxis *tx=hsumpe->GetXaxis();
  tx->SetRangeUser(-50.,500.);
  tx->SetTitle("Sum of photoelectrons");
  TAxis *ty=hsumpe->GetYaxis();
  ty->SetTitle("Number of events");
  c1->SetLogy();
  hsumpe->UseCurrentStyle();
  hsumpe->Draw();
  c1->Update();
  c1->Print(plot);
  // plot sumpe_hit
  TH1D *hsumpe_hit=(TH1D *)fin->Get("sumpe_hit");
  tx=hsumpe_hit->GetXaxis();
  tx->SetRangeUser(-50.,500.);
  tx->SetTitle("Sum of photoelectrons");
  ty=hsumpe_hit->GetYaxis();
  ty->SetTitle("Number of events");
  hsumpe_hit->UseCurrentStyle();
  hsumpe_hit->Draw();
  c1->Update();
  c1->Print(plot);

  // plot sumpe_hit_x
  TH1D *hsumpe_hit_x=(TH1D *)fin->Get("sumpe_hit_x");
  tx=hsumpe_hit_x->GetXaxis();
  tx->SetRangeUser(-50.,500.);
  tx->SetTitle("Sum of photoelectrons");
  ty=hsumpe_hit_x->GetYaxis();
  ty->SetTitle("Number of events");
  hsumpe_hit_x->UseCurrentStyle();
  hsumpe_hit_x->Draw();
  c1->Update();
  c1->Print(plot);

  // plot sumpe_hit_y
  TH1D *hsumpe_hit_y=(TH1D *)fin->Get("sumpe_hit_y");
  tx=hsumpe_hit_y->GetXaxis();
  tx->SetRangeUser(-50.,500.);
  tx->SetTitle("Sum of photoelectrons");
  ty=hsumpe_hit_y->GetYaxis();
  ty->SetTitle("Number of events");
  hsumpe_hit_y->UseCurrentStyle();
  hsumpe_hit_y->Draw();
  c1->Update();
  c1->Print(plot);

  // plot sumpe_hit_xy
  c1->SetLogy(kFALSE);
  c1->SetLogz(kTRUE);
  TH2D *hsumpe_hit_xy=(TH2D *)fin->Get("sumpe_hit_xy");
  tx=hsumpe_hit_xy->GetXaxis();
  tx->SetRangeUser(0.,500.);
  tx->SetTitle("Sum of photoelectrons on X");
  ty=hsumpe_hit_xy->GetYaxis();
  ty->SetTitle("Sum of photoelectrons on Y");
  ty->SetRangeUser(0.,400.);
  hsumpe_hit_xy->UseCurrentStyle();
  hsumpe_hit_xy->Draw("colz");
  gPad->Update();
  TPaveStats *st = (TPaveStats*)hsumpe_hit_xy->FindObject("stats");
  st->SetX1NDC(0.7);
  st->SetX2NDC(0.85);
  c1->Update();
  c1->Print(plot);

  //// plot nhit
  c1->SetLogy(kTRUE);
  // plot nhit
  TH1D *hnhit=(TH1D *)fin->Get("nhit");
  tx=hnhit->GetXaxis();
  tx->SetTitle("Number of hits");
  ty=nhit->GetYaxis();
  ty->SetTitle("Number of events");
  hnhit->UseCurrentStyle();
  hnhit->Draw();
  c1->Update();
  c1->Print(plot);
  // plot nhit_x
  TH1D *hnhit_x=(TH1D *)fin->Get("nhit_x");
  tx=hnhit_x->GetXaxis();
  tx->SetTitle("Number of hits");
  ty=hnhit_x->GetYaxis();
  ty->SetTitle("Number of events");
  hnhit_x->UseCurrentStyle();
  hnhit_x->Draw();
  c1->Update();
  c1->Print(plot);
  // plot nhit_y
  TH1D *hnhit_y=(TH1D *)fin->Get("nhit_y");
  tx=hnhit_y->GetXaxis();
  tx->SetTitle("Number of hits");
  ty=hnhit_y->GetYaxis();
  ty->SetTitle("Number of events");
  hnhit_y->UseCurrentStyle();
  hnhit_y->Draw();
  c1->Update();
  c1->Print(plot);
  // plot nhit_xy
  c1->SetLogy(kFALSE);
  TH2D *hnhit_xy=(TH2D *)fin->Get("nhit_xy");
  tx=hnhit_xy->GetXaxis();
  tx->SetTitle("Number of hits");
  ty=hnhit_xy->GetYaxis();
  ty->SetTitle("Number of hits");
  hnhit_xy->UseCurrentStyle();
  hnhit_xy->Draw("colz");
  gPad->Update();
  st = (TPaveStats*)hnhit_xy->FindObject("stats");
  st->SetX1NDC(0.7);
  st->SetX2NDC(0.85);


  c1->Update();
  c1->Print(plot);


  // plot dumped 2D images
  c1->Clear();
  gStyle->SetPalette(56);
  c1->Divide(2,1);  
  const Int_t nevent=tree->GetEntries();
  for (Int_t ievent=0;ievent<nevent;ievent++) {
    tree->GetEntry(ievent);
    TH2D *himage_x;
    TH2D *himage_y;
    TString hname_x = Form("himage_%d",eventid_dumped); 
    TString hname_y = hname_x;
    hname_x += "_x";
    hname_y += "_y";
    himage_x = (TH2D *)fin->Get(hname_x);
    //    if (!himage_x) break; // No. dumped events is less than DumpNevents.
    himage_y = (TH2D *)fin->Get(hname_y);

    himage_x->SetMinimum(0.);
    himage_y->SetMinimum(0.);

    tx=himage_x->GetXaxis();
    tx->SetTitle("Strip ID along x axis");
    ty=himage_x->GetYaxis();
    ty->SetTitle("Strip ID along y axis");

    tx=himage_y->GetXaxis();
    tx->SetTitle("Strip ID along x axis");
    ty=himage_y->GetYaxis();
    ty->SetTitle("Strip ID along y axis");

    c1->cd(1);
    himage_x->UseCurrentStyle();
    himage_x->SetStats(0);
    himage_x ->Draw("colz");
    c1->cd(2);
    himage_y->UseCurrentStyle();
    himage_y->SetStats(0);
    himage_y ->Draw("colz");
    c1->Update();
    c1->Print(plot);
  }

  c1->Clear();
  c1->Update();
  c1->Print(plot+")");

}
