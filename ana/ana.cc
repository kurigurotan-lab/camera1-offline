/*
  ana_image_muon.cc  
  Author: H. Katagiri
  Date: Oct 14, 2021
  QL analysis for Fiber Camera 1

  how to use:

  An example shell is ./examples/ana_image_muon.sh

  You can use multiple input files by ana1.root,ana2.root
 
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
const Int_t DumpNevents=100; 

/////// analysis configuration. Since tree branch does not allow constant values, they are not set as constants.
// hit threshold
Double_t HitTh=0.5;
// event threshold
Double_t SumPeTh=100.;
Double_t SumPeXTh=20.;
Double_t SumPeYTh=20.;
Int_t NhitTh=5;
Int_t NhitXTh=2;
Int_t NhitYTh=2;
///////

const TString TreeName="tree"; // object name of tree in calibrated ROOT file
const TString TreeNameConfig="tree_config"; // object name of tree for analysis configuration (this is not a good way...)
const TString TreeNameDumpedEvent="tree_dumped_event"; // object name of tree for dumped events. This tree is written to the output file.

//// end of user configuration

int main(int argc, char* argv[]) {
  TApplication app("app", &argc, argv);
  /////// arguments
  // $1 raw data filename like 20210901_muon.root
  TString sin="./calibrated.root";
  if (app.Argc() > 1) sin=app.Argv()[1];
  cout << "calibrated data filename: " << sin << endl;
  
  // $2 output root filename for histograms like 20210901_adc.root
  TString sout="./ana.root";
  if (app.Argc() > 2) sout=app.Argv()[2];
  cout<<"output root filename: " << sout << endl;

  cout<<"Reading arguments is done. " << endl;

  //// open output file
  TFile *fout = new TFile(sout, "RECREATE", "analysis results of fiber camera 1");

  //// definitions of histograms
  TH2D *himage_x[DumpNevents];
  TH2D *himage_y[DumpNevents];
  TH1D *hsumpe=new TH1D("sumpe","sum of photoelectrons",100,-50.,950.);
  TH1D *hsumpe_hit=new TH1D("sumpe_hit","sum of photoelectrons for hit channels",100,-50.,950.);
  TH1D *hsumpe_hit_x=new TH1D("sumpe_hit_x","sum of photoelectrons for hit channels on X",100,-50.,950.);
  TH1D *hsumpe_hit_y=new TH1D("sumpe_hit_y","sum of photoelectrons for hit channels on Y",100,-50.,950.);
  TH2D *hsumpe_hit_xy=new TH2D("sumpe_hit_xy","sum of photoelectrons for hit channels on X and Y",100,-50.,950.,100,-50.,950.);

  TH1D *hnhit=new TH1D("nhit","number of hit channels",40,-0.5,39.5);
  TH1D *hnhit_x=new TH1D("nhit_x","number of hit channels on X",25,-0.5,24.5);
  TH1D *hnhit_y=new TH1D("nhit_y","number of hit channels on Y",25,-0.5,24.5);
  TH2D *hnhit_xy=new TH2D("nhit_xy","number of hit channels on X and Y",25,-0.5,24.5,25,-0.5,24.5);

  ////// preparation for reading tree using TChain
  TChain *tree=new TChain(TreeName);
  const char delim= ',';
  string str_data = sin.Data();
  for (const auto subStr : split(str_data, delim)) {
    tree->Add(TString(subStr));
    std::cout << subStr << " is added to the chain." << std::endl;
  }

  gI::FiberCamera1 ana(tree);

  // prepare tree for dumped events
  TTree *tree_dumped = new TTree(TreeNameDumpedEvent,TreeNameDumpedEvent);
  Int_t eventid_dumped;
  tree_dumped->Branch("event_id",&eventid_dumped);

  // tree for analysis configuration
  TTree *tree_config = new TTree(TreeNameConfig,TreeNameConfig);

  Int_t nstring;
  char fname[1024];
  tree_config->Branch("nstring",&nstring,"nstring/I");
  tree_config->Branch("input_file",fname,"input_file[nstring]/C");
  sprintf(fname,sin.Data());
  nstring=strlen(fname);

  tree_config->Branch("hit_th",&HitTh);
  tree_config->Branch("sumpe_th",&SumPeTh);
  tree_config->Branch("sumpe_x_th",&SumPeXTh);
  tree_config->Branch("sumpe_y_th",&SumPeYTh);
  tree_config->Branch("nhit_th",&NhitTh);
  tree_config->Branch("nhit_x_th",&NhitXTh);
  tree_config->Branch("nhit_y_th",&NhitYTh);
  tree_config->Fill();//only 1 event
  
  ////// main loop
  Int_t nevents=(Int_t)ana.GetEntries();
  cout<<"number of events = "<<nevents<<endl;
  cout <<"Start event loop in main ..."<<endl;
  Int_t ntriggered=0;
  for(Int_t ievent=0;ievent<nevents;ievent++){
    Int_t iprint=ievent%1000;
    if(iprint==0){ cout<<"nevent = "<<ievent<<endl; }
    ana.GetEntry(ievent);
    Double_t sumpe=ana.SumPe();
    hsumpe->Fill(sumpe);

    ana.MakeHitChannel(HitTh);
    // sumpe
    Double_t sumpe_hit=ana.SumPe("HitOnly");
    hsumpe_hit->Fill(sumpe_hit);
    Double_t sumpe_hit_x=ana.SumPe("HitOnly","X");
    hsumpe_hit_x->Fill(sumpe_hit_x);
    Double_t sumpe_hit_y=ana.SumPe("HitOnly","Y");
    hsumpe_hit_y->Fill(sumpe_hit_y);    
    hsumpe_hit_xy->Fill(sumpe_hit_x, sumpe_hit_y);
    // nhit 
    Int_t nhit=ana.NHitChannel();
    hnhit->Fill((Double_t)nhit);
    Int_t nhit_x=ana.NHitChannel("X");
    hnhit_x->Fill((Double_t)nhit_x);
    Int_t nhit_y=ana.NHitChannel("Y");
    hnhit_y->Fill((Double_t)nhit_y);
    hnhit_xy->Fill((Double_t)nhit_x,(Double_t)nhit_y);

    if (sumpe_hit > SumPeTh
	&& sumpe_hit_x > SumPeXTh
	&& sumpe_hit_y > SumPeYTh
	&& nhit >= NhitTh
	&& nhit_x >= NhitXTh
	&& nhit_y >= NhitYTh
	) {
      // analysis for selected events

      // some of the selected events are dumped and monitored
      if (ntriggered < DumpNevents) {
	eventid_dumped=ievent; // for dumped tree
	std::cout << "ID of triggered event used for dump: " << ievent << std::endl;
	ana.CreateRawImage(himage_x[ntriggered],himage_y[ntriggered],
			   Form("himage_%d",ievent),"HitOnly");
	// print hit channels and sumpe
	for (Int_t ich=0;ich<64;ich++)
	  if (ana.IsHitChannel(ich))
	    cout << "channel " << ich << ":" << ana.Pe(ich) << " " ;
	cout << endl;
	cout << "sumpe, sumpe_hit, sumpe_hit_x, sumpe_hit_y : " 
	     <<  sumpe << " " << sumpe_hit 
	     << " " << sumpe_hit_x << " " << sumpe_hit_y 
	     << endl;
	cout << "nhit, nhit_x, nhit_y : " 
	     <<  nhit <<  " " << nhit_x << " " << nhit_y << endl;
	// fill tree
	tree_dumped->Fill();
      }
      ntriggered++;
    }

  } // for
  cout <<"End event loop in main."<<endl;

  fout->Delete("tree"); // to avoid generating a large-size root file
  fout->Write();
  fout->Close();
}
