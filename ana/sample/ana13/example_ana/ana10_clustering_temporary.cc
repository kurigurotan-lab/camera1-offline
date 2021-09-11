/*
  Author: H. Katagiri
  Date: May 3, 2019
  analysis for /disk/gamma/cta/work/katagiri/work/gammaeye/19030201_track_in_scinti_scatnum/build/result1/ana10

  (icrhome02) % ./ana
  enter input filename > gen.root
  enter output filename > ana.root

  You can use ./ana.sh

  If the analysis is heavy, you can use the batch firm through ./bat_ana_all.py using ./bat_ana.sh
 
 */

#include "../../../include/User.hh"
#include <iostream>
#include "TVector3.h"
#include "CLHEP/Vector/ThreeVector.h"
#include "TFile.h"
#include "TTree.h"
#include "TH1F.h"

#include "TH1D.h"
#include "TH2D.h"
#include "TH3D.h"
#include "TMath.h"
#include "TCanvas.h"
#include "TROOT.h"
#include "TStyle.h"
#include "TArrow.h"
#include "TLatex.h"
#include "TLorentzVector.h"
#include "TGraphErrors.h"

#include <string>
#include <sstream>

#include "gImath.h"
#include "gImc.h"
#include "gIrecon.h"

using namespace std;

//// user configuration

const TVector3 incidentPos(0.,0.,10.); //mm, see gun.mac macro for Geant4
//// clustering
const Double_t HitThreshold=1.e-3;// MeV
const Double_t PixelSize=1.; // mm
const TVector3 DetectorOffset(0.,0.,0.); // offset of the center of the detector front from the origin of the coordinates used in the simulation
const Int_t Nx=1000;  // number of pixels for x,y,z axes
const Int_t Ny=1000;  // 
const Int_t Nz=200;   // these should corresponds with the detector size
                      // ex. Nz x PixelSize = 200mm thickness 

const Int_t minNinteraction=3;// more than 2

const bool Debug=false; //true;//false;
const Int_t DebugNevents=30; //true;//false;

//// end of user configuration

int main(int argc, char* argv[])
{

  TString sin="gen.root";
  cout<<"enter input filename > ";cin>>sin;
  cout << sin << endl;
  TString sout="ana.root";
  cout<<"enter output filename > ";cin>>sout;
  cout << sout << endl;

  TString senergy="4.0";  // MeV 
  cout<<"enter output filename > ";cin>>senergy;
  cout << senergy << endl;
  Double_t primaryGammaE=senergy.Atof();

  TString sxressigma="1.0";
  cout<<"enter sigma of positional resolution (mm) > ";cin>>sxressigma;
  cout << sxressigma << endl;
  const Double_t xres_sigma=sxressigma.Atof();

  TString seresfactor="1.0";
  cout<<"enter scale factor of energy resolution > ";cin>>seresfactor;
  cout << seresfactor << endl;
  const Double_t eres_factor=seresfactor.Atof();

  cout<<"Reading arguments is done. " << endl;

  //// open data and output file
  TFile *f=new TFile(sin);
  TFile *fout = new TFile(sout, "RECREATE", "Geant4 ROOT analysis");

  //// histograms
  TH1D *hdiff_ncluster_nint=new TH1D("diff_ncluster_nint","Difference between No. clusters and No. interactions",20,-4.5,15.5); 

  ////// preparation for reading tree
  TTree *tree=(TTree*)f->Get("treeout");
  gI::MC mc(tree);

  ////// main loop
  Int_t nevents=(Int_t)tree->GetEntries();
  cout<<"number of events = "<<nevents<<endl;
  cout <<"Start event loop in main ..."<<endl;
  if (Debug) nevents=DebugNevents;
  for(Int_t i=0;i<nevents;i++){
    Int_t iprint=i%10000;
    if(iprint==0){ cout<<"nevent = "<<i<<endl; }
    tree->GetEntry(i);
    gI::Recon rec(primaryGammaE,mc);
    if (rec.Nint() < minNinteraction) continue;
    if (Debug) cout << "No. interactions is " << rec.Nint() << endl;
    
    rec.MakeClusterCubeFromMC(HitThreshold,PixelSize,DetectorOffset,
			      Nx,Ny,Nz,mc);
    hdiff_ncluster_nint->Fill(rec.NCluster()-rec.Nint());
  } // for
  cout <<"End event loop in main."<<endl;

  fout->Delete("treeout");
  fout->Write();
  fout->Close();
  f->Close();
}
