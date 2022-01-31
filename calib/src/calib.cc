/*
  calib.cc
  author: H. Katagiri (Ibaraki Univ.)
      originally provided by Open-It
  Ver.: 1.0 (Oct 4, 2021)
  Update on Jan 31, 2022

  Read a raw data of EASIROC, calibrate them (pedestal subtraction and conversion from ADC to photoelectron), and create a ROOT file with a event tree and some quick-look histograms.

  How to use with ROOT 5
  
  - conversion

[katagiri@heag05 examples]$  ../bin/calib ../test/20210901_cal.dat ../test/20210901_cal.root ../test/20210901.ped ../test/20210901.cal >& ../test/20210901_cal.log

  // $1 raw data filename of calibration like 20210901_cal.dat
  // $2 output filename of calibrated data like 20210901_cal.root
  // $3 input filename of pedestal table like 20210901.ped
  // $4 input filename of calibration table like 20210901.cal
  // >& xxx.log is a log file to check the execution.

  - check
[katagiri@heag05 calib]$ cat test/20210901_cal.log 
...


  root
  root [1] TBrowser a;
   select the obtained root file.
   You can see the tree "tree" with pe (photoelectron) branch, 
   histograms hpe_0, hpe_1,..., hpe_63 (p.e. spectrum for 64 channels of chip 1,2. 0-31 are chip 1, 32-63 are chip 2.), and hsumpe (64 channel sum).

 */

#include<iostream>
#include<fstream>
#include<sstream>
#include<cstdlib>
#include<vector>
#include<string>
#include <numeric>

#include"TH1.h"
#include"TH2.h"
#include"TTree.h"
#include"TFile.h"
#include "TString.h"
#include "TAxis.h"
#include "TStyle.h"
#include <TApplication.h>

#include "EASIROC.h"

using namespace std;
using namespace gI::EASIROC;

const TString TreeName="tree"; // object name of tree
// for p.e. histrogram. If there is not a calibration file, these parameters may be changed.
Double_t MaxPe=100.;
Double_t MinPe=-5.;
//Int_t PeBin=105;
Int_t PeBin=105*10;// too crude for low energy 

//// main
int main(int argc, char* argv[]) {
  /////// arguments
  TApplication app("app", &argc, argv);
  if (app.Argc() < 1) {
    cout << "In calib.cc at least one argument is needed." << endl;
    cout << "How to use: calib (raw data filename of calibration like 20210901_cal.dat) () ()" << endl;
    exit(EXIT_FAILURE);
  }
  // $1 raw data filename like 20210901_cal.dat
  TString sin="./cal.dat";
  if (app.Argc() > 1) sin=app.Argv()[1];
  cout << "raw data filename: " << sin << endl;
  // $2 output filename of calibrated data like 20210901_cal.root
  TString sout="./cal.root";
  if (app.Argc() > 2) sout=app.Argv()[2];
  cout << "output calibrated filename: " << sout << endl;
  // $3 input filename of pedestal table like 20210901.ped
  TString sped="./ped.ped";
  if (app.Argc() > 3) sped=app.Argv()[3];
  cout<<"pedestal table filename: " << sped << endl;
  // $4 input filename of calibration table like 20210901.cal
  TString scal="./cal.cal";
  if (app.Argc() > 4) scal=app.Argv()[4];
  cout<<"calibration table filename: " << scal << endl;

  cout<<"Reading arguments is done. " << endl;

  // open raw data
  std::ifstream ifs(sin.Data(), std::ios::binary);
  if(!ifs.is_open()){
    std::cout << "There is not a raw file " << sin << std::endl;
    exit(EXIT_FAILURE);
  }

  // read calibration data, i.e., pedestal and adc conversion factor (ADC/p.e)
  Double_t ped[MaxChannel];
  Double_t gain[MaxChannel]; // conversion factor. ADC/p.e.
  for (Int_t i=0;i<MaxChannel;i++) {
    ped[i] = 0.;
    gain[i] = 1.;
  }

  std::ifstream ifped(sped.Data(), std::ios::in);
  if(!ifped.is_open()){
    std::cout << "There is not a pedestal file " << sped << std::endl;
    std::cout << "The pedestals are defined as 0."  << std::endl;
  } else {
    Int_t nped=0;
    Int_t tmp_ch;
    Double_t tmp_ped; 
    std::cout << "Read pedestal data (channel) (pedestal) ..." << std::endl;
    std::string line;
    while ( getline(ifped,line) ) {
      std::istringstream ss(line);
      if ( ! (ss >> tmp_ch >> tmp_ped) ) continue;
      if ( tmp_ch < 0 || tmp_ch >= MaxChannel) {
	std::cout << "Warning: calibration data may be not correctly formatted. Channel ID is not correctly given." << std::endl;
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

  std::ifstream ifcal(scal.Data(), std::ios::in);
  if(!ifcal.is_open()){
    std::cout << "There is not a calibration file " << scal << std::endl;
    std::cout << "The gains are defined as 1."  << std::endl;
  } else {
    Int_t ncal=0;
    Int_t tmp_ch;
    Double_t tmp_gain; 
    std::cout << "Read calibration data (channel) (gain=ADC/p.e.) ..." << std::endl;
    std::string line;
    while ( getline(ifcal,line) ) {
      std::istringstream ss(line);
      if ( ! (ss >> tmp_ch >> tmp_gain) ) continue;
      if ( tmp_ch < 0 || tmp_ch >= MaxChannel) {
	std::cout << "Warning: calibration data may be not correctly formatted. Channel ID is not correctly given." << std::endl;
	exit(EXIT_FAILURE);
      }
      gain[tmp_ch] = tmp_gain;
      std::cout << tmp_ch <<  " " << gain[tmp_ch] << std::endl;
      ncal ++;
    }
    std::cout << ncal << " channel calibration data were read." << std::endl;
    if (! ncal == MaxChannel) {
      std::cout << "Warning: calibration data may be not correctly formatted." << std::endl;
      std::cout << MaxChannel << " lines of (channel) (gain) are required." << std::endl;
      exit(EXIT_FAILURE);
    }
  }

  if (!ifped.is_open() && !ifcal.is_open()) {
    MaxPe = 4000.;
    MinPe = 0.;
    //    PeBin=4000; // too crude for low energy 
    PeBin=4000*10; 
  } else if (!ifped.is_open()) {
    MaxPe = 100.;
    MinPe = 0.;
    //    PeBin=100;
    PeBin=100*10;
  } else if (!ifcal.is_open()) {
    MaxPe = 3900.;
    MinPe = -100.;
    //    PeBin=4000;
    PeBin=4000*10;
  }
  ifped.close();
  ifcal.close();

  // create output calibrated ROOT file
  TFile *fout = new TFile(sout,"RECREATE");
  // prepare output tree and branches
  //  Double_t dpe[MaxChannel]; // chip 1 and 2
  std::vector<Double_t> dpe(MaxChannel); // chip 1 and 2

  TTree *tree = new TTree(TreeName,TreeName);
  //TString pename="pe[";
  //pename += MaxChannel;
  //pename += "]/D";
  //tree->Branch("pe", dpe, pename);
  tree->Branch("pe", &dpe);
  //// prepare histograms  
   TH1F *hpe[MaxChannel];
  for(int ch = 0; ch<MaxChannel; ++ch){
    std::ostringstream _name;
    _name << "hpe_" << ch;
    std::string ahist_name = _name.str();
    hpe[ch] = new TH1F(ahist_name.c_str(), ahist_name.c_str(),
		       PeBin,MinPe,MaxPe);
    hpe[ch]->GetXaxis()->SetTitle("Photoelectron");
    hpe[ch]->GetYaxis()->SetTitle("Number of events");
  }
  TH1F *hsumpe= new TH1F("hsumpe","hsumpe",
			 PeBin*10,MinPe*10.,MaxPe*10.);
  hsumpe->GetXaxis()->SetTitle("Sum of photoelectron");
  hsumpe->GetYaxis()->SetTitle("Number of events");
    
  // loop of reading raw data and fill the tree
  std::cout << "Start loop of event read and fill tree and histograms." << std::endl;
  while(!ifs.eof()){
    std::vector<Double_t> adc;
    if (!ReadADC(ifs,adc)) continue; // final event is always bad.    
    for(Int_t ch = 0; ch<MaxChannel; ++ch){
      Double_t cal_adc= (adc[ch] - ped[ch])/gain[ch];
      hpe[ch]->Fill(cal_adc);
      dpe[ch] = cal_adc;
    }
    Double_t sumpe=std::accumulate(dpe.begin(), dpe.end(), 0.); // if you set init value as 0 (integer), it does not work correctly
    hsumpe->Fill(sumpe);
    tree->Fill(); 
  }
  
  fout->Write();
  fout->Close();
  delete fout;
  fout = NULL;
  std::cout << "End loop and write file." << std::endl;

}
