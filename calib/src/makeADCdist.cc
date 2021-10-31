/*
  makeADCdist.cc
  author: H. Katagiri (Ibaraki Univ.)
  Update date: Oct 20, 2021

  Read a raw data (calibration data) of EASIROC, obtain ADC histograms, and create a ROOT file with quick-look histograms.

  How to use with ROOT 5

[katagiri@heag05 examples]$ ../bin/makeADCdist
../test/dac_threshold/20211007_dac_500.dat ../test/dac_threshold/20211007_dac_500_adc.root ../test/dac_threshold/20211007_dac_500_adc.pdf ./NoPedestal.ped 1000 -100 1900 >& ../test/dac_threshold/20211007_dac_500_adc.log


  // $1 raw data filename like 20210901_cal.dat
  // $2 output root filename for histograms like 20210901_adc.root
  // $3 output plot filename like 20210901_adc.pdf
  // $4 input pedestal filename like 20210901.ped
         if a pedestal file exists, ADC values are subtracted by pedestal values. 
  // $5 histogram parameters, No. bins
  Since the ADC in EASIROC is 12 bits, 1ch/bin is the minimum size.
  // $6 histogram parameters, Minimum of ADC bin
  // $7 histogram parameters, Maximum of ADC bin

  // >& xxx.log is a log file to check the execution.

  - check plot
[katagiri@heag05 calib]$ evince ./test/20210901_adc.pdf &

   You can see histograms hadc_0, hadc_1,..., hadc_63 (ADC spectrum for 64 channels of chip 1,2. 0-31 are chip 1, 32-63 are chip 2.).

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

//// main
int main(int argc, char* argv[]) {
  TApplication app("app", &argc, argv);
  /////// arguments
  if (app.Argc() < 2) {
    cout << "In makeADCdist.cc at least one argument is needed." << endl;
    cout << "How to use: makeADCdist (raw data filename like 20210901.dat) (output root filename for histograms like 20210901_adc.root) (output plot filename like 20210901_adc.pdf) (input pedestal filename like 20210901.ped)" << endl;
    cout << "If a pedestal file exists, ADC values are subtracted by pedestal values." << endl;
    exit(EXIT_FAILURE);
  }

  // $1 raw data filename like 20210901_cal.dat
  TString sin="./cal.dat";
  if (app.Argc() > 1) sin=app.Argv()[1];
  cout << "raw data filename: " << sin << endl;
  // $2 output root filename for histograms like 20210901_adc.root
  TString sout="./adc.root";
  if (app.Argc() > 2) sout=app.Argv()[2];
  cout<<"output root filename for histograms: " << sout << endl;
  // $3 output plot filename like 20210901_adc.pdf
  TString splot="./adc.pdf";
  if (app.Argc() > 3) splot=app.Argv()[3];
  cout<<"output plot filename: " << splot << endl;
  // $4 input pedestal filename like 20210901.ped, if it exists, ADC values are subtracted by pedestal values.
  TString sped="./ped.ped";
  if (app.Argc() > 4) sped=app.Argv()[4];
  cout << "input pedestal filename: " << sped << endl;

  // $5 histogram parameters, No. bins
  TString sadcnbin="1000";
  if (app.Argc() > 5) sadcnbin=app.Argv()[5];
  Int_t ADCBin=sadcnbin.Atof(); // Since the ADC in EASIROC is 12 bits, 1ch/bin is the minimum size.
 cout << "Number of bins of ADC histograms: " << sadcnbin << endl;
  // $6 histogram parameters, Minimum of ADC bin
  TString sminadc="-100";
  if (app.Argc() > 6) sminadc=app.Argv()[6];
  Double_t MinADC=sminadc.Atof(); 
  cout << "Minimum ADC of ADC histograms: " << sminadc << endl;
  // $7 histogram parameters, Maximum of ADC bin
  TString smaxadc="900";
  if (app.Argc() > 7) smaxadc=app.Argv()[7];
  Double_t MaxADC=smaxadc.Atof(); 
  cout << "Maximum ADC of ADC histograms: " << smaxadc << endl;

  cout<<"Reading arguments is done. " << endl;

  // open raw data
  std::ifstream ifs(sin.Data(), std::ios::binary);
  if(!ifs.is_open()){
    std::cout << "There is not a raw file " << sin << std::endl;
    exit(EXIT_FAILURE);
  }

  // read pedestal data (if it exists)  
  std::ifstream ifped(sped.Data(), std::ios::in);
  Double_t ped[MaxChannel];
  for (Int_t i=0;i<MaxChannel;i++) ped[i] = 0.;
  if(!ifped.is_open()){
    std::cout << "There is not a pedestal file " << sped << std::endl;
    std::cout << "The pedestal  are defined as 0."  << std::endl;
  } else {
    Int_t nped=0;
    Int_t tmp_ch;
    Double_t tmp_ped, tmp_sigma; 
    std::cout << "Read pedestal data (channel) (pedestal) ..." << std::endl;
    std::string line;
    while ( getline(ifped,line) ) {
      std::istringstream ss(line);
      if ( ! (ss >> tmp_ch >> tmp_ped >> tmp_sigma) ) continue;
      if ( tmp_ch < 0 || tmp_ch >= MaxChannel) {
	std::cout << "Warning: pedestal data may be not correctly formatted. Channel ID is not correctly given." << std::endl;
	exit(EXIT_FAILURE);
      }
      ped[tmp_ch] = tmp_ped;
      std::cout << tmp_ch << " " << ped[tmp_ch] << std::endl;
      nped ++;
    }
    std::cout << nped << " channel pedestal data were read." << std::endl;
    if (! nped == MaxChannel) {
      std::cout << "Warning: pedestal data may be not correctly formatted." << std::endl;
      std::cout << MaxChannel << " lines of (pedestal) are required." << std::endl;
      exit(EXIT_FAILURE);
    }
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

  // loop of reading raw data
  std::cout << "Start loop of event read." << std::endl;
  while(!ifs.eof()){
    std::vector<Double_t> adc;
    if (!ReadADC(ifs,adc)) continue; // final event is always bad.
    for (Int_t ch=0;ch<MaxChannel; ++ch) hadc[ch]->Fill(adc[ch]-ped[ch]);
  }
  ifs.close();
  std::cout << "End loop." << std::endl;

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
      c1.Print(splot+")","pdf");
    else if (ipad == 16 && ch != 15)
      c1.Print(splot,"pdf");
    
  }

  std::cout << "Write files are done." << std::endl;
  fout->Write();
  fout->Close();
  delete fout;
  fout = NULL;

  exit(EXIT_SUCCESS);  
}
