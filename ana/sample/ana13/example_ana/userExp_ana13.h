/*************************************************************************
Author: Hideaki Katagiri    18/01/2021
Modified on 23/01/2021

User defined class of the (pseudo) experimental data 
derived from gI::Exp base class in gIexp.h using ROOT geometry
Actual detector geometry is defined in this class through SetGeom().

For ana13.cc.
 *************************************************************************/
 
#ifndef gI_UserExp_Included
#define gI_UserExp_Included

#include <vector>

#include "TGeoManager.h"
#include "TString.h"
#include "Rtypes.h"
#include "TF1.h"
#include "TGeometry.h"
#include "TList.h"

#include "gIexp.h"
#include "gImc.h"
#include "gIIP.h"
#include "gIrecon.h"

/* technical information for users
   Default units in ROOT geometry
   Angle : degree
   Length : cm 

   Usually gamma-ray enters the detector from (0.,0.,0.) with the momentum vector (0.,0.,p) (p>0). 

format see TMath in ROOT
 constexpr is calculated when compiling => for speedup, but cannot use it by old C++

If you define functions like constants for example, you have to add "inline". Otherwise, you will get a compile error like 
   multiple definition of ...
   collect2: ld returned 1 exit status

*/

namespace gI {
  
  class UserExp : public Exp {
  public:
    // constructor
    UserExp(){};
    UserExp(const TString name, const TString title){
      SetGeoManagerNameTitle(name, title);
    };

    // destructor
    ~UserExp(){};    

    //
    void SetGeom(Bool_t IsVerbose=false); 
    
  protected:

  private:
    //// private constant
    // data type
    //static const int fDatatypeNotSet=0;
    
  };
}

#endif
