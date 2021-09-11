/*
  ana_ql_image.cc  
  Author: H. Katagiri
  Date: Mar 22, 2021
  QL analysis for Fiber Camera 1

  (icrhome02) % ./ana
  enter input filename > dat.root
  enter output filename > ana.root

  You can use ./ana.sh

  You can use multiple input files by dat1.root,dat2.root
 
  Default units in ROOT geometry
  Angle : degree
  Length : cm 

 */

#include <iostream>
#include "TVector3.h"
#include "TFile.h"
#include "TTree.h"
#include "TChain.h"
#include "TH1F.h"

#include "TH1D.h"
#include "TH2D.h"
#include "TMath.h"
#include "TCanvas.h"
#include "TROOT.h"
#include "TStyle.h"
#include "TArrow.h"
#include "TLatex.h"
#include "TGraphErrors.h"
#include "TApplication.h"
#include "TRandom3.h"
#include "TRandom.h"
#include "TList.h"

#include <string>
#include <sstream>

#include "gIfiber_camera1.h"
#include "split.h"

using namespace std;

//// user configuration
const TString TreeName="tree"; // object name of tree. This should be the same as TreeName in ./calib/calibEASIROC.C

const Int_t DumpNevents=100; 

//// end of user configuration

int main(int argc, char* argv[]) {
  /////// arguments
  TString sin="cal.root";
  cout<<"enter input filename > ";cin>>sin;
  cout << sin << endl;
  TString sout="ana.root";
  cout<<"enter output filename > ";cin>>sout;
  cout << sout << endl;

  cout<<"Reading arguments is done. " << endl;

  //// open output file
  TFile *fout = new TFile(sout, "RECREATE", "analysis results of fiber camera 1");

  //// histograms
  TH2D *himage_x[DumpNevents];
  TH2D *himage_y[DumpNevents];
  //  for (Int_t i=0;i<DumpNevent;i++)
  //  himage[i]=new TH2D(Form("himage%d",i),Form("pe image of %d event",i), ,8,0,8,8,0,8 );


  ////// preparation for reading tree using TChain
  TChain *tree=new TChain(TreeName);
  const char delim= ',';
  string str_data = sin.Data();
  for (const auto subStr : split(str_data, delim)) {
    tree->Add(TString(subStr));
    std::cout << subStr << " is added to the chain." << std::endl;
  }
  
  gI::FiberCamera1 ana(tree);

  ////// main loop
  Int_t nevents=(Int_t)ana.GetEntries();
  cout<<"number of events = "<<nevents<<endl;
  cout <<"Start event loop in main ..."<<endl;
  for(Int_t ievent=0;ievent<nevents;ievent++){
    Int_t iprint=ievent%1000;
    if(iprint==0){ cout<<"nevent = "<<ievent<<endl; }
    ana.GetEntry(ievent);
    if (ievent < DumpNevents) {
      TString himage_name_prefix="himage";
      himage_name_prefix += ievent;
      ana.CreateRawImage(himage_x[ievent],himage_y[ievent],himage_name_prefix);
    }
  } // for
  cout <<"End event loop in main."<<endl;

  fout->Delete("tree");
  fout->Write();
  fout->Close();

}
