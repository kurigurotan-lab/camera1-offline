/*
  pedestal.cc
  author: H. Katagiri (Ibaraki Univ.)
  Ver.: 1.0 (Sep 5, 2021)

  Read a raw data (pedestal data) of EASIROC, obtain pedesltals (mean values and standard deviations), and create a ROOT file with quick-look histograms.

  How to use with ROOT 5

[katagiri@heag05 pedestal]$ ./bin/pedestal ./test/20210901_ped.dat ./test/20210901.ped ./test/20210901_ped.root ./test/20210901_ped.pdf >& ./test/20210901_ped.log

  // $1 raw data filename like 20210901_ped.dat
  // $2 output pedestal filename like 20210901.ped
  // $3 output root filename for pedestal histograms like 20210901_ped.root
  // $4 output plot filename like 20210901_ped.pdf
  // >& xxx.log is a log file to check the execution.

  - check plot
[katagiri@heag05 pedestal]$ evince ./test/20210901_ped.pdf &

   You can see histograms hadc_0, hadc_1,..., hadc_63 (ADC spectrum for 64 channels of chip 1,2. 0-31 are chip 1, 32-63 are chip 2.) and the distributions of ADC means and standard deviations.

 */

#include<iostream>
#include<fstream>
#include<sstream>
#include<cstdlib>
#include<string>
#include<vector>

#include"TH1.h"
#include"TFile.h"
#include "TString.h"
#include "TAxis.h"
#include "TStyle.h"
#include <TApplication.h>
#include <TCanvas.h>
#include <TROOT.h>

#include "EASIROC.h"

using namespace std;
using namespace gI::EASIROC;

// for p.e. histrogram. If there is not a calibration file, these parameters may be changed.
Double_t MaxADC=900.;
Double_t MinADC=700.;
Int_t ADCBin=200;

Double_t MaxADCMean=830.;
Double_t MinADCMean=770.;
Int_t ADCMeanBin=60;

Double_t MaxADCSigma=30.;
Double_t MinADCSigma=0.;
Int_t ADCSigmaBin=60;

//// main
int main(int argc, char* argv[]) {
  TApplication app("app", &argc, argv);
  /////// arguments
  if (app.Argc() < 1) {
    cout << "In pedestal.cc at least one argument is needed." << endl;
    cout << "How to use: pesestal (raw data filename of pedestal like 20210901_ped.dat) (output filename of pedestal table like 20210901.ped) (output root filename for pedestal histograms like 20210901_ped.root) (output plot filename like 20210901_ped.pdf)" << endl;
    exit(EXIT_FAILURE);
  }

  // $1 raw data filename like 20210901_ped.dat
  TString sin="./ped.dat";
  if (app.Argc() >= 1) sin=app.Argv()[1];
  cout << "raw data filename: " << sin << endl;
  // $2 output pedestal filename like 20210901.ped
  TString sped="./ped.ped";
  if (app.Argc() >= 2) sped=app.Argv()[2];
  cout << "output pedestal filename: " << sped << endl;
  // $3 output root filename for pedestal histograms like 20210901_ped.root
  TString sout="./ped.root";
  if (app.Argc() >= 3) sout=app.Argv()[3];
  cout<<"output root filename for pedestal histograms: " << sout << endl;
  // $4 output plot filename like 20210901_ped.pdf
  TString splot="./ped.pdf";
  if (app.Argc() >= 4) splot=app.Argv()[4];
  cout<<"output plot filename: " << splot << endl;

  cout<<"Reading arguments is done. " << endl;

  // open raw data
  std::ifstream ifs(sin.Data(), std::ios::binary);
  if(!ifs.is_open()){
    std::cout << "There is not a raw file " << sin << std::endl;
    exit(EXIT_FAILURE);
  }

  // create output calibrated ROOT file
  TFile *fout = new TFile(sout,"RECREATE");

  //// prepare histograms  
  TH1F *hadc[MaxChannel];
  for(int ch = 0; ch<MaxChannel; ++ch){
    std::ostringstream _name;
    _name << "hadc_" << ch;
    std::string ahist_name = _name.str();
    hadc[ch] = new TH1F(ahist_name.c_str(), ahist_name.c_str(),
		       ADCBin,MinADC,MaxADC);
    hadc[ch]->GetXaxis()->SetTitle("ADC (channel)");
    hadc[ch]->GetYaxis()->SetTitle("Number of events");
  }
  TH1F *hadcmean=new TH1F("ADC mean","ADC mean", ADCMeanBin,MinADCMean,MaxADCMean);
  hadcmean->GetXaxis()->SetTitle("ADC (channel)");
  hadcmean->GetYaxis()->SetTitle("Number of pixels");

  TH1F *hadcsigma=new TH1F("ADC sigma","ADC sigma", ADCSigmaBin,MinADCSigma,MaxADCSigma);
  hadcsigma->GetXaxis()->SetTitle("ADC (channel)");
  hadcsigma->GetYaxis()->SetTitle("Number of pixels");

  // loop of reading raw data
  std::cout << "Start loop of event read." << std::endl;
  while(!ifs.eof()){
    std::vector<Double_t> adc;
    if (!ReadADC(ifs,adc)) continue; // final event is always bad.
    for (Int_t ch=0;ch<MaxChannel; ++ch) hadc[ch]->Fill(adc[ch]);
  }
  ifs.close();
  std::cout << "End loop." << std::endl;

  //write pedestal table
  std::ofstream ofped(sped.Data());
  ofped << "# " << sped.Data() << endl;
  ofped << "# pedestal table (mean ADC, standard deviation)" << endl;
  ofped << "# # (channel id) (mean ADC) (standard deviation of ADC)" << endl;
  for(int ch = 0; ch<MaxChannel; ++ch){
    Double_t ped=hadc[ch]->GetMean();
    Double_t sigma=hadc[ch]->GetStdDev();
    ofped << ch << " " << ped << " " << sigma << endl;
    // fill histograms
    hadcmean->Fill(ped);
    hadcsigma->Fill(sigma);
  }
  ofped.close();

  // plot
  gROOT->SetBatch(kTRUE);
  TCanvas c1("c1","pedestal histograms",700,500);
  c1.Divide(4,4,0.005,0.01);
  for(int ch = 0; ch<MaxChannel; ++ch){
    Int_t ipad=ch%16 +1;
    c1.cd(ipad);
    hadc[ch]->Draw();
    c1.Update();
    if (ch == 15)
      c1.Print(splot+"(","pdf");
    else if (ch == MaxChannel-1)
      //c1.Print(splot+")","pdf");
      c1.Print(splot,"pdf");
    else if (ipad == 16 && ch != 15)
      c1.Print(splot,"pdf");
  }
  c1.Clear();
  c1.Divide(4,4);
  c1.cd(1);
  hadcmean->Draw();
  c1.cd(2);
  hadcsigma->Draw();
  c1.Update();
  c1.Print(splot+")","pdf");

  std::cout << "Write files are done." << std::endl;
  fout->Write();
  fout->Close();
  delete fout;
  fout = NULL;

  exit(EXIT_SUCCESS);  
}
