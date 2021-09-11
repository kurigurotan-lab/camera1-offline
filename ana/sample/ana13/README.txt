28-1-2021
Author: H. Katagiri

ana13
Development of an algorithm of determination of the order of multiple Compton scatterings produced by gamma rays based on the patent by Kamae and Enomoto.

4cm cube of CsI
analysis

*** preparations
** working directory
/disk/gamma/cta/work/katagiri/work/gammaeye/20121801_multiple_compton/build/result3/ana13

copied from 
/disk/gamma/cta/work/katagiri/work/gammaeye/20121801_multiple_compton/build/result2/ana12

largely modified

* files
- README.txt
this file.

- ./include/
The include files of gI libraries.
(icrhome02)~/work/gammaeye2/20121801_multiple_compton/build/result3/ana13 % ls ./include/
gIexp.h   gIIP.h    gImath.h~  gImc.h~    gIrecon.h~
gIexp.h~  gImath.h  gImc.h     gIrecon.h  split.h

gIexp class is important for the analysis of (pseudo) experimental data,
which is inherited to UserExp class in ./userExp.h defined by a user for thier own purpose.

- ./src/
The source files of gI libraries.
(icrhome02)~/work/gammaeye2/20121801_multiple_compton/build/result3/ana13 % ls ./src/
gIexp.cc   gIIP.cc    gImath.cc~  gImc.cc~    gIrecon.cc~
gIexp.cc~  gImath.cc  gImc.cc     gIrecon.cc  split.cc

- ./obj/
The temporal object files are stored here.

- ./Makefile
The configuration of make.

- ./clean.sh
(icrhome02)~/work/gammaeye2/20121801_multiple_compton/build/result3/ana13 % cat ./clean.sh
#!/bin/sh 

rm -f bat_ana.sh.* ana*.root ana*.pdf plot*.pdf


- ./example_ana/    You should copy and edit it to ./ana.cc and bat_ana_all.py for your own purpose.

(icrhome02)~/work/gammaeye2/20121801_multiple_compton/build/result3/ana13 % ls example_ana/
ana10_clustering_temporary.cc  bat_ana_all_ana13.py  userExp_ana13.cc
ana13_recon_expmc.cc           bat_ana_ana13.sh      userExp_ana13.h
ana13.sh                       tmp.sh

bat_ana_all.py calls bat_ana.sh multiple times to submit jobs.
Each job actually execute ana.sh.

userExp.h, cc is the user defined class dealing with experimental data, including detector geometry using ROOT geometry class.

- macro
ROOT macro
(icrhome02)~/work/gammaeye2/20121801_multiple_compton/build/result3/ana13 % ls macro/
old  plotReconExpMC.C

** In this analysis,
Assuming fibers, estimate the correctness of the estimation of the order of interactions, energy reconstruction, reconstruction of arrival direction.
(icrhome02)~/work/gammaeye2/20121801_multiple_compton/build/result3/ana13/example_ana % cp ana13_recon_expmc.cc ../ana.cc
and start from bat_ana_all_ana13.py.
=> 
ana13_recon_expmc.cc, bat_ana_ana13.sh, ana13.sh

* Edit 
- bat_ana.sh
  cd /disk/gamma/cta/work/katagiri/work/gammaeye/20121801_multiple_compton/build/result3/ana13
  #PJM -L "rscgrp=A"  this controls which system you use.

- userExp.cc
In setGeom(),
  SetNxNyNz(4,4,4);
  SetPixelSize(2.); // full size, in cm                                          SetPixelName("PlasticScintillatorCube");


and make again

- bat_ana_all.py

xress=[2] # cm

eres_factors=[1.0]
energies=[1.333,4.438]

threshold=0.02 # MeV; 20keV is sigma_abs = sigma_comp for plastic scintilator
Perhaps we should optimize this threshold.

nmin=1
nmax=100 # up to nmax

If there are 10000 events for each simulation file, it takes a few minutes to complete the analysis.

- ana.sh
size=8cm8cmt


  ...
  ../gen${size}${e}MeV_${jobid}.root
  ./ana${size}${e}MeV${xres_sigma}cm${eres_factor}eres${threshold}th_${jobid}.root
  ...
  size is prefix of file name.

- ana.cc
If you estimate the order of interaction,
 const Int_t maxNinteraction
 is important.  Permutation is too large for large No. interactons, for example,  print 6!=720. maxNinteraction! x ntimes calculations are done in FindOrder, Nint=7 => a few min./event. maxNinteraction=8 can be really painful (100min), maxNinteraction=9 exceeds the limit of batch firm (4hr) for 10000 events

  TChain added. So you can multiple input files by gen1.root,gen2.root

  const Bool_t IsKnownE=false;
  const Int_t PermutationK=5; // more than 2, should be more than 3., if this is 0, Nint is used, i.e., all orders are considered
   const Int_t minNinteraction=3;// more than 2
  const Int_t maxNinteraction=10;// If permutation !=0, events with any no. interactions can be analyzed.

//TF1 *Eres=gI::Math::EresCsIKagayaD();                
TF1 *Eres=gI::Math::EresNE102();

//const Int_t minNinteraction=3;// more than 2     
const Int_t maxNinteraction=10;// it depends on the detector size; if the size is large, it takes too much time to analyze.


** data
(icrhome02)~/work/gammaeye2/20121801_multiple_compton/build/result3/ana13 % ls ../*.root
...
gen8cm8cmt1.333MeV_81.root   gen8cm8cmt4.438MeV_82.root 
gen8cm8cmt1.333MeV_82.root   gen8cm8cmt4.438MeV_83.root 

...

* compile
make clean <= You need this if you edit header files only, for example userExp.h.
make

*** analysis
./ana.sh or ./bat_ana_all.py
You should use batch firm by bat_ana_all.py because it takes CPU time to find the orders of interactions.

- If you dump some images of each event, you set in ana.cc
const bool Debug=true; //true;//false;
const Int_t DebugNevents=100; //true;//false;
const TString DebugFile="debugFile.pdf"; // images for each event. PDF format.
and make.
In this case, tmp.sh is useful for a single root data.
You get debugFile.pdf.

Also, in ana.cc if you set
const bool CheckGeometry=true; // check only geometry graphically. If check geometry, you don't have to give any argument. The resulting PDF is automatically created.
const TString CheckGeomFile="checkDetectorGeom.pdf"; // graphical view

make, run by tmp.sh, you can get
checkDetectorGeom.pdf, which only shows detector geometry.

*** merge ROOT files after ./bat_ana_all.py
If you analyze multiple data using the batch system, it is easy to merge the resulting data before plotting.


(icrhome02)~/work/gammaeye2/20121801_multiple_compton/build/result2/ana12 % hadd ana16cm16cmt1.333MeV1.155cm1.0eres0.02th_all.root ana16cm16cmt1.333MeV1.155cm1.0eres0.02th_*.root

(icrhome02)~/work/gammaeye2/20121801_multiple_compton/build/result2/ana12 % hadd ana16cm16cmt4.438MeV1.155cm1.0eres0.02th_all.root ana16cm16cmt4.438MeV1.155cm1.0eres0.02th_*.root

Notice that if you already analyzed, you should first execute clean.sh to remove old files.

* check using ROOT macro
Edit plotReconExpMC.C

const TString prefixFilename="16cm16cmt";
const Double_t Eres = 1.0; // just used for identification of a file name.  
const Double_t Xres = 1.155; // just used for identification of a file name.

root -b plotReconExpMC.C
=> plotReconExpMC.pdf



*** gamma I utilities
* namespace, class
namespace gI {
  namespace Math  {}
      frequently used mathmatical functions, constants for Compton analysis.

  class MC {}
      handling MC data. This depends on MC data structure.

  class Recon {}
      Reconstruction including the determination of the order of interactions, etc.       

}  

* user defined class UserExp
This class is defined in userExp.h, cc.
This is the user defined class dealing with experimental data, including detector geometry using ROOT geometry class.
At the moment, this is closely related to the detector geometry in Geant 4. So perhaps you have to edit them according to the geometry in Geant 4.

* units
   Unit of energy : MeV
   Angle : degree for arguments 
   Length : mm, the same as Geant4 (mm) => cm in ROOT, we use cm.

*** Other technical issues.
* 
gIrecon is inherited from gIexp

* ./debug/
You can dump messages and some histograms with small number of events.
In ana.cc,

const bool Debug=false; //true;//false;
const Int_t DebugNevents=30; //true;//false;

In gIrecon.cc,

const Bool_t _debug_in_girecon = false;
static Bool_t _debug_in_girecon_draw = false;
static Int_t _debug_in_girecon_draw_no = 0;
static Int_t _debug_in_girecon_draw_no_max = 30;

I put the resulting root file and log file in ./debug
to see the PDF histograms.

* ./dev/
Check various things with the files in this directory.

*** A/I
* Efficiency = Probability of interaction x accuracy of order determination.
