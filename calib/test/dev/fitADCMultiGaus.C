/*



  [katagiri@heag05 test]$ root 'fitADCMultiGaus.C("20210901_adc.root",0,30.,6)'

 */


// configuration
const Int_t NumberOfGauss=10;
const Int_t NumberOfParameters=2*NumberOfGauss+2;   // additional 2 parameters are par[0] : conversion factor (ADC/p.e.) and par[1] : pedestal
const Double_t XrangeNsigma=10.;


Double_t MultipleGauss(Double_t *x, Double_t *par){
  // par[0] : conversion factor (ADC/p.e.)
  // par[1] : pedestal
  Double_t fitval=0.;
  for (Int_t igaus=0;igaus<NumberOfGauss;igaus++) {
    Int_t const_parid=igaus*2+2;
    Int_t sigma_parid=igaus*2+3;
    Double_t mean=par[1] + par[0] * igaus;
    Double_t deviation=(x[0]-mean)/par[sigma_parid];
    fitval += par[const_parid]*TMath::Exp(-0.5*deviation*deviation);
  }
  return fitval;
}


void LimitNumberOfGauss(TF1 *func, Int_t num_gauss){
  // fix for parameters of gaussians with igauss >= num_gauss
  for (Int_t igaus=num_gauss;igaus<NumberOfGauss;igaus++) {
    Int_t const_parid=igaus*2+2;
    Int_t sigma_parid=igaus*2+3;
    func->FixParameter(const_parid,0.);
    func->FixParameter(sigma_parid,0.);
  }
};

void fitADCMultiGaus(TString data, Int_t ch=0, Double_t conversion_factor=30., Int_t num_gauss=6, Double_t sigma=10.){
  TFile *f=new TFile(data); // like 20210901_adc.root
  TString hname = "hadc_"; hname+=ch; // ch=0-63

  TH1F *hadc = f->Get(hname);

  Double_t ymax = hadc->GetMaximum();
  Double_t mean = hadc->GetMean();
  Double_t sigma = hadc->GetStdDev();
  Double_t xmin = mean-sigma*XrangeNsigma;
  Double_t xmax = mean+sigma*XrangeNsigma;

  hadc->SetAxisRange(xmin,xmax);

  TF1 *f1=new TF1("f1",MultipleGauss,xmin,xmax,NumberOfParameters);
  LimitNumberOfGauss(f1,num_gauss);
  // initialize
  f1->SetParameter(0,conversion_factor);
  f1->SetParLimits(0,1.,1000.);
  f1->SetParameter(1,0.); // 0 photo peak
  f1->SetParLimits(1,-50.,50.);
  for (Int_t igaus=0;igaus<num_gauss;igaus++) {
    Int_t const_parid=igaus*2+2;
    Int_t sigma_parid=igaus*2+3;
    f1->SetParameter(const_parid,ymax);// peak height
    f1->SetParLimits(const_parid,0.,ymax);// peak height
    f1->SetParameter(sigma_parid,sigma);// sigma
    f1->SetParLimits(sigma_parid,0.,5.*sigma);// sigma
  }
  TCanvas *c1=new TCanvas("c1","",0,0,700,500);
  gStyle->SetOptStat(0);
  //gStyle->SetFitStat(1);
  hadc->Draw();  
  hadc->Fit(f1,"RS");
  
  //Double_t p1 = f1->GetParameter(1);
  // output conversion factor, number of gauss, parameters
  cout << "conversion factor (ADC/p.e.)" << f1->GetParameter(0) << endl;
}
