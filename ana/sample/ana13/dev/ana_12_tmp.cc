/*
  ana12_.cc  
  Author: H. Katagiri
  Date: Jan 17, 2021
  analysis for /disk/gamma/cta/work/katagiri/work/gammaeye/20121801_multiple_compton/build/result1/ana12
  original: ana11_recon.cc

  (icrhome02) % ./ana
  enter input filename > gen.root
  enter output filename > ana.root

  You can use ./ana.sh

  If the analysis is heavy, you can use the batch firm through ./bat_ana_all.py using ./bat_ana.sh

  You can use multiple input files by gen1.root,gen2.root
 
  Default units in ROOT geometry
  Angle : degree
  Length : cm 

 */

#include "../../../include/User.hh"
#include <iostream>
#include "TVector3.h"
#include "CLHEP/Vector/ThreeVector.h"
#include "TFile.h"
#include "TTree.h"
#include "TChain.h"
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
#include "TApplication.h"
#include "TRandom3.h"
#include "TRandom.h"

#include <string>
#include <sstream>

#include "gImath.h"
#include "gImc.h"
#include "gIrecon.h"
#include "gIIP.h"
#include "userExp.h"

#include "split.h"
using namespace std;

//// user configuration
TF1 EresCALET("eresCALET","[0]*TMath::Sqrt(30.*x)/30.",0.,10.);// Energy resolution estimated by CALET, 6p.e./MIP, 2MeV/g cm^-2 => ~ 6p.e./0.2MeV => N=30p.e. (E/MeV)
//TF1 Eres("eres","TMath::Sqrt(30.*x)/3000.",0.,10.);
// This is similar to fiber and photon detector specifications, fiber 8000ph/MeV => print 8000 *0.05/2(fiber efficiency) * 0.2 (quantum efficiency) = 40, actually, this is too optimistic.

TF1 EresNE102("eresNE102","[0]*0.29604*TMath::Exp(-2.*x) / (2.*TMath::Sqrt(2.*TMath::Log(2.)))*x ",0.,10.);// Energy resolution estimated by Limkitjaroenporrn et al. (Applied Radiation and Isotopes,Volume 68, Issue 9,2010,Pages 1780-1784,ISSN 0969-8043,https://doi.org/10.1016/j.apradiso.2010.02.015.) using compton coincidence technique, 

TF1 Eres=EresNE102;

TF3 *Xres=new TF3("xres",gI::Math::Gaus3D,-10.,10.,-10.,10.,-10.,10.,3);// isotropic 3D Gaussian distribution in cm, if range is too large, say 1000., it does not work for some reason. It depends on XresSigma. 
//const Double_t XresSigma = 1.; // in cm
//TF3 *Xres=new TF3("xres",gI::Math::Gaus3D,-0.1,0.1,-0.1,0.1,-0.1,0.1,3);// isotropic 3D Gaussian distribution in cm, if range is too large, say 1000., it does not work for some reason. It depends on XresSigma. 
//const Double_t XresSigma = 0.001; // in cm

const Double_t PixelThreshold = 0.01; // in MeV

const Bool_t IsKnownE=false;
const Int_t PermutationK=5; // more than 2, should be more than 3., if this is 0, Nint is used, i.e., all orders are considered
const Int_t minNinteraction=3;// more than 2
const Int_t maxNinteraction=10;// it depends on the detector size; if the size is large, it takes too much time to analyze.

//const Bool_t IsKnownE=true;
//const Int_t minNinteraction=3;// more than 2

//const Int_t maxNinteraction=8; // permutation is too large for large No. interactons, for example,  print 6!=720. maxNinteraction! x ntimes calculations are done in FindOrder, Nint=7 => a few min./event. maxNinteraction=8 can be really painful (100min), maxNinteraction=9 exceeds the limit of batch firm (4hr) for 10000 events
//const Int_t maxNinteraction=6;
//const Int_t maxNinteraction=9;

const TVector3 incidentPos(0.,0.,10.); //mm, see gun.mac macro for Geant4

const Double_t Zprojection=-1.e+10;// assumed to be negative 
const TVector3 Camera(0.,0.,0.); //
const Double_t ConeWidth=1.; // degree
const Double_t ConeWidthForConvolve=4.; // degree


const bool Debug=false; //true;//false;
const Int_t DebugNevents=30; //true;//false;
const bool CheckGeometry=true; // check only geometry graphically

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
  cout<<"enter gamma-ray energy (MeV) > ";cin>>senergy;
  cout << senergy << endl;
  Double_t primaryGammaE=senergy.Atof();

  TString sxressigma="0.1";
  cout<<"enter sigma of positional resolution (cm). sigma_geo is roughly (pixel size)/sqrt(12) > ";cin>>sxressigma;
  cout << sxressigma << endl;
  const Double_t xres_sigma=sxressigma.Atof();

  TString seresfactor="1.0";
  cout<<"enter scale factor of energy resolution > ";cin>>seresfactor;
  cout << seresfactor << endl;
  const Double_t eres_factor=seresfactor.Atof();

  cout<<"Reading arguments is done. " << endl;

  //// open output file
  TFile *fout = new TFile(sout, "RECREATE", "Geant4 ROOT analysis");

  //// histograms
  TH1D *hcorrect=new TH1D("correct_order","No. events with correct order",30,2.5,32.5); 
  TH1D *hfalse=new TH1D("false_order","No. events with false order",30,2.5,32.5); 
  TH1D *hnevent=new TH1D("nevent","No. events vs No. interactions",30,2.5,32.5); 

  //  TH2D *he0_correct=new TH2D("he0_correct","Reconstructed spectrum with correct order events",1200,0.,12.,12,2.5,14.5); 
  //  TH2D *he0_false=new TH2D("he0_false","Reconstructed spectrum with false order events",1200,0.,12.,12,2.5,14.5);
  //  TH2D *he0_correct_convolve=new TH2D("he0_correct_convolve","Reconstructed spectrum with correct order events with resolutions",1200,0.,12.,12,2.5,14.5);
  //  TH2D *he0_false_convolve=new TH2D("he0_false_convolve","Reconstructed spectrum with false order events with resolutions",1200,0.,12.,12,2.5,14.5); 
  TH1D *he0_correct=new TH1D("he0_correct","Reconstructed spectrum with correct order events",1200,0.,12.); 
  TH1D *he0_false=new TH1D("he0_false","Reconstructed spectrum with false order events",1200,0.,12.);
  TH1D *he0_all=new TH1D("he0_all","Reconstructed spectrum",1200,0.,12.);

  TH1D *he0_correct_convolve=new TH1D("he0_correct_convolve","Convolved reconstructed spectrum with correct order events",1200,0.,12.);
  TH1D *he0_false_convolve=new TH1D("he0_false_convolve","Convolved reconstructed spectrum with false order events",1200,0.,12.); 
  TH1D *he0_all_convolve=new TH1D("he0_all_convolve","Convolved reconstructed spectrum",1200,0.,12.); 

  TH2D *himage_correct=new TH2D("himage_correct","Image with correct order events",60,-30.,30.,60,-30.,30.); 
  TH2D *himage_false=new TH2D("himage_false","Image with false order events",60,-30.,30.,60,-30.,30.);
  TH2D *himage_all=new TH2D("himage_all","Image",60,-30.,30.,60,-30.,30.);

  TH2D *himage_correct_convolve=new TH2D("himage_correct_convolve","Image with correct order events using convolved energies",60,-30.,30.,60,-30.,30.); 
  TH2D *himage_false_convolve=new TH2D("himage_false_convolve","Image with false order events using convolved energies",60,-30.,30.,60,-30.,30.);
  TH2D *himage_all_convolve=new TH2D("himage_all_convolve","Image using convolved energies",60,-30.,30.,60,-30.,30.);
  
  ////// preparation for reading tree using TChain
  TChain *tree=new TChain("treeout");
  const char delim= ',';
  string str_data = sin.Data();
  for (const auto subStr : split(str_data, delim)) {
    tree->Add(TString(subStr));
    std::cout << subStr << " is added to the chain." << std::endl;
  }

  if (!gI::MC::IsMCdata(tree)) {
    cout << sin << " does not seem to be a MC data." << endl;    
    exit(EXIT_FAILURE);
  }
  gI::MC mc(tree);

  // define energy resolution and positional resolution
  Xres->SetParameter(0,1.); // normalization
  Xres->SetParameter(1,0.); // mean
  Xres->SetParameter(2,xres_sigma); // energy dependence can be added to function if you want
  Eres.SetParameter(0,eres_factor); 

  gI::Math::CheckXres(Xres);
  // here, set detecor for exp
  gI::UserExp exp("userExpCube","(Pseudo) experiment data using user defined geometry of the detector consisting of cubes");
  std::cout << "Set detector geometry." << std::endl;
  exp.SetGeom();
  if (CheckGeometry) {
    TGeoVolume *top=exp.GetTopVolume();
    top->SetLineColor(kMagenta);
    //  exp.SetTopVisible(); // the TOP is invisible
    TApplication app( "app", &argc, argv );
    top->Draw();
    app.Run();
    //  exit(EXIT_SUCCESS);
  }

  ////// main loop
  Int_t nevents=(Int_t)mc.GetEntries();
  cout<<"number of events = "<<nevents<<endl;
  cout <<"Start event loop in main ..."<<endl;
  if (Debug) nevents=DebugNevents;
  for(Int_t i=0;i<nevents;i++){
    Int_t iprint=i%10000;
    if(iprint==0){ cout<<"nevent = "<<i<<endl; }
    mc.GetEntry(i);
    //// here, make experimental data from MC
    exp.MCtrackEdepToPixelEdep(mc);
    exp.EnergyDispersion(&Eres);
    // interaction points are fixed (center of pixel) => randomization is not needed. 
    exp.HitPixelToIP(PixelThreshold);

    /////
    //    gI::Recon rec(primaryGammaE,mc);
    gI::Recon rec(exp.GetIP());

    if (rec.Nint() < minNinteraction || rec.Nint() > maxNinteraction) continue; // if Nint is large, the number of permutations is too large
    if (Debug) cout << "No. interactions is " << rec.Nint() << endl;
    Int_t permutation_k=PermutationK;
    if (permutation_k == 0) permutation_k = rec.Nint();
    rec.FindOrder(&Eres, Xres,IsKnownE,permutation_k);
    // if (rec.IsCorrectOrder()) hcorrect->Fill((Double_t)rec.Nint()); // this checks up to permutation_k

    Double_t e0=rec.E0();// if MC, this uses true energy
    //    Double_t e0_convolve=rec.E0Convolve(&Eres,Xres);// especially for MC, smeared by re_solution
    hnevent->Fill((Double_t)rec.Nint());
    he0_all->Fill(e0);
    rec.BackProjConeAllsky
      (himage_all,Zprojection, Camera, ConeWidth,IsKnownE);
    if (rec.IsCorrectOrderFirstThreeTerms()) {
      hcorrect->Fill((Double_t)rec.Nint()); 
      // he0_correct->Fill(e0,(Double_t)rec.Nint());
      he0_correct->Fill(e0);
      rec.BackProjConeAllsky
	(himage_correct,Zprojection, Camera, ConeWidth,IsKnownE);
    } else { 
      hfalse->Fill((Double_t)rec.Nint());
      // he0_false->Fill(e0,(Double_t)rec.Nint());
      he0_false->Fill(e0);
      rec.BackProjConeAllsky
	(himage_false,Zprojection, Camera, ConeWidth,IsKnownE);
    }
    
    // after convolution
    rec.Convolve(&Eres,Xres);
    Double_t e0_convolve=rec.E0();// especially for MC, smeared by resolution
    he0_all_convolve->Fill(e0_convolve);
    rec.BackProjConeAllsky
      (himage_all_convolve,Zprojection, Camera, ConeWidthForConvolve,IsKnownE);
    if (rec.IsCorrectOrderFirstThreeTerms()) {
      //he0_correct_convolve->Fill(e0_convolve,(Double_t)rec.Nint());
      he0_correct_convolve->Fill(e0_convolve);
      rec.BackProjConeAllsky
	(himage_correct_convolve,Zprojection, Camera, ConeWidthForConvolve,IsKnownE);
    } else { 
      //he0_false_convolve->Fill(e0_convolve,(Double_t)rec.Nint());
      he0_false_convolve->Fill(e0_convolve);
      rec.BackProjConeAllsky
	(himage_false_convolve,Zprojection, Camera, ConeWidthForConvolve,IsKnownE);
    }

  } // for
  cout <<"End event loop in main."<<endl;

  fout->Delete("treeout");
  fout->Write();
  fout->Close();

}
