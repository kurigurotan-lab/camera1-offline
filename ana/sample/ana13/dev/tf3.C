

#include "../gImath.h"
#include "../gImath.cc"

void tf3(){

  TF3 *Xres=new TF3("xres",gI::Math::Gaus3D,-2.,2.,-2.,2.,-2.,2.,3.);
  const Double_t XresSigma = 1.; // in mm                                   
  Xres->SetParameter(0,1.); // normalization                     
  Xres->SetParameter(1,0.); // mean                         
  Xres->SetParameter(2,XresSigma);
  
  //  TF3 *Xres=new TF3("xres","x*x+y*y+z*z-1",-2.,2.,-2.,2.,-2.,2.);

  cout << Xres->Eval(0.,0.,0.) << endl;;
  cout << Xres->Eval(1..,0.,0.) << endl;;
  Xres->Draw("COLZ"); // this does not work (not plot) for some reason for user function

  Double_t dxint[3];
  Xres->GetRandom3(dxint[0],dxint[1],dxint[2]);

  cout << dxint[0] << " " << dxint[1] << " " << dxint[2] << endl;

}
  
