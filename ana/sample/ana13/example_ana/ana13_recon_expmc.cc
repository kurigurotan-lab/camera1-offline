/*
  ana13_recon_expmc.cc  
  Author: H. Katagiri
  Date: Jan 27, 2021
  analysis for /disk/gamma/cta/work/katagiri/work/gammaeye/20121801_multiple_compton/build/result3/ana13
  original: ana12_recon.cc
  Modified on Jan 28, 2021

  You have to define the detector geometry through userExp.h, cc.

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
#include "TGeometry.h"
#include "TList.h"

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
//TF1 *Eres=gI::Math::EresCsIKagayaD();
TF1 *Eres=gI::Math::EresNE102();

TF3 *XresMC=new TF3("xres_mc",gI::Math::Gaus3D,-10.,10.,-10.,10.,-10.,10.,3);// isotropic 3D Gaussian distribution in cm, if range is too large, say 1000., it does not work for some reason. It depends on XresSigma. 
//const Double_t XresSigma = 1.; // in cm
//TF3 *Xres=new TF3("xres",gI::Math::Gaus3D,-0.1,0.1,-0.1,0.1,-0.1,0.1,3);// isotropic 3D Gaussian distribution in cm, if range is too large, say 1000., it does not work for some reason. It depends on XresSigma. 
//const Double_t XresSigma = 0.001; // in cm
TF3 *XresExp=new TF3("xres_exp",gI::Math::Uniform3D,-10.,10.,-10.,10.,-10.,10.,4);// 3D uniform distribution with ranges in cm, i.e. cube.

const Bool_t IsKnownE=false;
const Int_t PermutationK=5; // more than 2, should be more than 3., if this is 0, Nint is used, i.e., all orders are considered
const Int_t minNinteraction=3;// more than 2
const Int_t maxNinteraction=10;// it depends on the detector size; if the size is large, it takes too much time to analyze.
//const Int_t maxNinteraction=3;// limit to 3, due to pixelazation



//const Bool_t IsKnownE=true;
//const Int_t minNinteraction=3;// more than 2

//const Int_t maxNinteraction=8; // permutation is too large for large No. interactons, for example,  print 6!=720. maxNinteraction! x ntimes calculations are done in FindOrder, Nint=7 => a few min./event. maxNinteraction=8 can be really painful (100min), maxNinteraction=9 exceeds the limit of batch firm (4hr) for 10000 events
//const Int_t maxNinteraction=6;
//const Int_t maxNinteraction=9;

const Double_t Zprojection=-1.e+10;// assumed to be negative 
const TVector3 Camera(0.,0.,0.); //
const Double_t ConeWidth=1.; // degree
const Double_t ConeWidthForConvolve=4.; // degree

const Bool_t IsGeomVerbose=true;
const bool Debug=false; //true;//false;
const Int_t DebugNevents=100; //true;//false;
const TString DebugFile="debugFile.pdf"; // images for each event. PDF format.
const bool CheckGeometry=false; // check only geometry graphically. If check geometry, you don't have to give any argument. The resulting PDF is automatically created.
const TString CheckGeomFile="checkDetectorGeom.pdf"; // graphical view

//// end of user configuration

int main(int argc, char* argv[]) {

  // Set detecor for exp. In order to check geometry graphically without any argument, this is executed first.
  gI::UserExp exp("userExpCube","(Pseudo) experiment data using user defined geometry of the detector consisting of cubes");
  std::cout << "Set detector geometry." << std::endl;
  exp.SetGeom(IsGeomVerbose);
  if (CheckGeometry) {
    // if check geometry, you don't have to give any argument.
    TGeoVolume *top=exp.GetTopVolume();
    //  top->SetLineColor(kMagenta);
    //  exp.SetTopVisible(); // the TOP is invisible
    TApplication app( "app", &argc, argv );
    TCanvas canvas;
    canvas.Draw();
    top->Draw();
    canvas.Update();
    canvas.Print(CheckGeomFile);
    std::cout << "You can browse the geometry on the pad such as rotation. This figure is printed to " << CheckGeomFile << " You have to press ctrl+C to exit." << std::endl;
    app.Run();
    // need to press Ctrl+C to exit
  }

  /////// arguments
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

  TString sxres="0.1";
  cout<<"enter pixel size (cm), which is used for uncertainty of position in finding the order > ";cin>>sxres;
  cout << sxres << endl;
  const Double_t xres=sxres.Atof();

  TString seresfactor="1.0";
  cout<<"enter scale factor of energy resolution > ";cin>>seresfactor;
  cout << seresfactor << endl;
  const Double_t eres_factor=seresfactor.Atof();

  TString spixelthreshold="1.0";
  cout<<"enter the threshold energy of pixel hit (MeV) > ";cin>>spixelthreshold;
  cout << spixelthreshold << endl;
  const Double_t pixel_threshold=spixelthreshold.Atof();

  cout<<"Reading arguments is done. " << endl;

  //// open output file
  TFile *fout = new TFile(sout, "RECREATE", "Geant4 ROOT analysis");

  //// histograms
  // exp
  TH1D *hnevent_exp=new TH1D("nevent_exp","No. events vs No. interactions",30,2.5,32.5); 
  TH1D *he0_exp=new TH1D("he0_exp","Reconstructed spectrum",1200,0.,12.);
  TH2D *himage_exp=new TH2D("himage_exp","Image",60,-30.,30.,60,-30.,30.);

  // MC
  TH1D *hcorrect=new TH1D("correct_order","No. events with correct order (simulation)",30,2.5,32.5); 
  TH1D *hfalse=new TH1D("false_order","No. events with false order (simulation)",30,2.5,32.5); 
  TH1D *hnevent=new TH1D("nevent","No. events vs No. interactions (simulation)",30,2.5,32.5); 

  TH1D *he0_correct=new TH1D("he0_correct","Reconstructed spectrum with correct order events (simulation)",1200,0.,12.); 
  TH1D *he0_false=new TH1D("he0_false","Reconstructed spectrum with false order events (simulation)",1200,0.,12.);
  TH1D *he0_all=new TH1D("he0_all","Reconstructed spectrum (simulation)",1200,0.,12.);

  TH2D *himage_correct=new TH2D("himage_correct","Image with correct order events (simulation)",60,-30.,30.,60,-30.,30.); 
  TH2D *himage_false=new TH2D("himage_false","Image with false order events (simulation)",60,-30.,30.,60,-30.,30.);
  TH2D *himage_all=new TH2D("himage_all","Image (simulation)",60,-30.,30.,60,-30.,30.);

  // MC with convolution
  TH1D *he0_correct_convolve=new TH1D("he0_correct_convolve","Convolved reconstructed spectrum with correct order events (simulation)",1200,0.,12.);
  TH1D *he0_false_convolve=new TH1D("he0_false_convolve","Convolved reconstructed spectrum with false order events (simulation)",1200,0.,12.); 
  TH1D *he0_all_convolve=new TH1D("he0_all_convolve","Convolved reconstructed spectrum (simulation)",1200,0.,12.); 

  TH2D *himage_correct_convolve=new TH2D("himage_correct_convolve","Image with correct order events using convolved energies",60,-30.,30.,60,-30.,30.); 
  TH2D *himage_false_convolve=new TH2D("himage_false_convolve","Image with false order events using convolved energies",60,-30.,30.,60,-30.,30.);
  TH2D *himage_all_convolve=new TH2D("himage_all_convolve","Image using convolved energies",60,-30.,30.,60,-30.,30.);

  // exp and mc
  TH2D *hnint_expmc =new TH2D("hnint_expmc","No. IP (MC vs exp.)",30,2.5,32.5,30,2.5,32.5);


  TH2D *hedep[3];
  for (Int_t i=0;i<3;i++)
    hedep[i]=new TH2D(Form("hedep%d",i+1),Form("Energy deposit at the point %d (MC vs exp.)",i+1), 1200,0.,12.,1200,0.,12.);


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
  // positional resolution for MC (without pixelization)
  XresMC->SetParameter(0,1.); // normalization
  XresMC->SetParameter(1,0.); // mean
  XresMC->SetParameter(2,xres/TMath::Sqrt(12.)); // 1/sqrt(12) is the effective sigma (see CaF2 paper) energy dependence can be added to function if you want
  // for pseudo experimental data
  XresExp->SetParameter(0,0.); // x0
  XresExp->SetParameter(1,0.); // y0
  XresExp->SetParameter(2,0.); // z0
  XresExp->SetParameter(3,xres/2.); // half size
  // energy resolution
  Eres->SetParameter(0,eres_factor); 

  std::cout << "Check Xres MC" << std::endl;
  gI::Math::CheckXres(XresMC);
  std::cout << "Check Xres Exp." << std::endl;
  gI::Math::CheckXres(XresExp);
 
  ////// main loop
  Int_t nevents=(Int_t)mc.GetEntries();
  cout<<"number of events = "<<nevents<<endl;
  cout <<"Start event loop in main ..."<<endl;
  gStyle->SetPadLeftMargin(0.15);
  gStyle->SetPadBottomMargin(0.15);
  TCanvas canvas("canvas","canvas",700,350); // for debug
  canvas.Divide(2,1);

  if (Debug) {
    cout << "Debug mode. The limitted number (DebugNevents) of images for each event are printed to the PDF file." << endl;
    nevents=DebugNevents;
    canvas.Print(DebugFile+"[","pdf");
  }
  for(Int_t i=0;i<nevents;i++){
    Int_t iprint=i%10000;
    if(iprint==0){ cout<<"nevent = "<<i<<endl; }
    mc.GetEntry(i);
    
    //// here, make experimental data from MC
    exp.MCtrackEdepToPixelEdep(mc);
    exp.EnergyDispersion(Eres);
    // interaction points are fixed (center of pixel) => randomization is not needed. 
    if (Debug) {
      cout << "Experimental data after pixelization and convolution." << endl; 
      for (Int_t j=0;j<exp.Npixel();j++) {
	if (exp.Edep(j) > 0.) 
	  cout << "Pixel =" << j << " Edep = " << exp.Edep(j) << endl; 
      }
    }
    exp.HitPixelToIP(pixel_threshold);
    //// exp
    //    gI::Recon rec(exp.GetIP()); 
    exp.InitRecon();
    gI::Recon rec=exp.GetRecon();
    if (Debug) cout << "No. interactions for exp-like data is " << rec.Nint() << endl;
    
    if (rec.Nint() >= minNinteraction && rec.Nint() <= maxNinteraction) {
      // if Nint is large, the number of permutations is too large
      Int_t permutation_k=PermutationK;
      if (permutation_k == 0) permutation_k = rec.Nint();
      rec.FindOrder(Eres, XresExp,IsKnownE,permutation_k);
      Double_t e0=rec.E0();
      hnevent_exp->Fill((Double_t)rec.Nint());
      he0_exp->Fill(e0);
      rec.BackProjConeAllsky
	(himage_exp,Zprojection, Camera, ConeWidthForConvolve,IsKnownE);
    }
    //// MC
    // without convolution
    gI::Recon rec_mc(primaryGammaE,mc);
    
    if (Debug) cout << "No. interactions for MC data is " << rec_mc.Nint() << endl;
    if (rec_mc.Nint() >= minNinteraction && rec_mc.Nint() <= maxNinteraction) {
      // if Nint is large, the number of permutations is too large
      Int_t permutation_k=PermutationK;
      if (permutation_k == 0) permutation_k = rec_mc.Nint();
      rec_mc.FindOrder(Eres, XresMC,IsKnownE,permutation_k);
      Double_t e0=rec_mc.E0();// if MC, this uses true energy
      hnevent->Fill((Double_t)rec_mc.Nint());
      he0_all->Fill(e0);
      rec_mc.BackProjConeAllsky
	(himage_all,Zprojection, Camera, ConeWidth,IsKnownE);
      if (rec_mc.IsCorrectOrderFirstThreeTerms()) {
	hcorrect->Fill((Double_t)rec_mc.Nint()); 
	// he0_correct->Fill(e0,(Double_t)rec_mc.Nint());
	he0_correct->Fill(e0);
	rec_mc.BackProjConeAllsky
	  (himage_correct,Zprojection, Camera, ConeWidth,IsKnownE);
      } else { 
	hfalse->Fill((Double_t)rec_mc.Nint());
	// he0_false->Fill(e0,(Double_t)rec_mc.Nint());
	he0_false->Fill(e0);
	rec_mc.BackProjConeAllsky
	  (himage_false,Zprojection, Camera, ConeWidth,IsKnownE);
      }
    }
    // exp + MC, before MC with convolution.
    if (rec.Nint() >= minNinteraction && rec.Nint() <= maxNinteraction) {
      hnint_expmc->Fill(rec_mc.Nint(),rec.Nint()); // if exp data triggers.
      for (Int_t j=0;j<3;j++) 
	if (rec_mc.Nint() >= 3)
	  hedep[j]->Fill(rec_mc.EdepTruth(j),rec.EdepOrder(j));// MC without convolution	
      if (Debug) {
	//TGeoVolume *top=exp.GetTopVolume();
	//top->SetLineColorAlpha(kBlack,0.1);
	//top->Draw();
	//TGeometry *expip=exp.GetExpIPGeometry();
	//expip->Draw();
	//TGeometry *mctrack=exp.GetMCtrackGeometry(mc);
	//mctrack->Draw("same");
	//TGeoVolume *top_expmc=exp.GetExpMCTopVolume();
	// top_expmc->Draw("same");
	TH2F *hxz=new TH2F("_track_image_xz","Exp. hit and MC track image",1,exp.PixelXmin(),exp.PixelXmax(),1,exp.PixelZmin(),exp.PixelZmax());
	//
	hxz->SetStats(kFALSE);
	canvas.cd(1);
	hxz->SetTitle("XZ");
	TAxis *ax=hxz->GetXaxis();
	ax->SetTitle("X (cm)");
	ax->SetTitleSize(0.07);
	ax->SetLabelSize(0.07);
	ax->SetNdivisions(505);
	TAxis *ay=hxz->GetYaxis();
	ay->SetTitle("Z (cm)");
	ay->SetTitleSize(0.07);
	ay->SetLabelSize(0.07);
	ay->SetNdivisions(505);
	hxz->Draw();
	exp.DrawExpMCtrackImage(mc);
	canvas.cd(2);
	TH2F *hyz=(TH2F *)hxz->Clone("_track_image_yz");
	hyz->SetTitle("YZ");
	ax=hyz->GetXaxis();
	ax->SetTitle("Y (cm)");
	hyz->Draw();
	exp.DrawExpMCtrackImage(mc,"YZ");
	canvas.Update();
	canvas.Print(DebugFile,"pdf");
	//	delete expip;
	//	delete mctrack;
	delete hxz;
	delete hyz;
      }
    }

    // MC with convolution including finding order
    if (rec_mc.Nint() >= minNinteraction && rec_mc.Nint() <= maxNinteraction) {
      rec_mc.Convolve(Eres,XresMC);
      Int_t permutation_k=PermutationK;
      if (permutation_k == 0) permutation_k = rec_mc.Nint();
      rec_mc.FindOrder(Eres, XresMC,IsKnownE,permutation_k);
      Double_t e0_convolve=rec_mc.E0();// especially for MC, smeared by resolution
      he0_all_convolve->Fill(e0_convolve);
      rec_mc.BackProjConeAllsky
	(himage_all_convolve,Zprojection, Camera, ConeWidthForConvolve,IsKnownE);
      if (rec_mc.IsCorrectOrderFirstThreeTerms()) {
	//he0_correct_convolve->Fill(e0_convolve,(Double_t)rec_mc.Nint());
	he0_correct_convolve->Fill(e0_convolve);
	rec_mc.BackProjConeAllsky
	  (himage_correct_convolve,Zprojection, Camera, ConeWidthForConvolve,IsKnownE);
      } else { 
	//he0_false_convolve->Fill(e0_convolve,(Double_t)rec_mc.Nint());
	he0_false_convolve->Fill(e0_convolve);
	rec_mc.BackProjConeAllsky
	  (himage_false_convolve,Zprojection, Camera, ConeWidthForConvolve,IsKnownE);
	
      }
    }
  } // for
  cout <<"End event loop in main."<<endl;

  if (Debug) canvas.Print(DebugFile+"]","pdf");
  fout->Delete("treeout");
  fout->Write();
  fout->Close();

}
