/*
  gainCurveMPPC.C  (calib/macro/gainCurveMPPC.C)
  author: H. Katagiri (Ibaraki Univ.)
  Generated on Sep 26, 2021
  Update date on Nov 8, 2021
  
  This ROOT macro obtains gain curves for each channel by fitting gain-HV dependences and the HV configurations where the gain (conversion factor) is the same for all channels. You can get the final HV configuration as a text file, copy and paste them on the HV setting files of EASIROC (Input8bitDAC1.txt, Input8bitDAC2.txt), and do the calibration again to obtain the final calibration file.

  This macro assumes ROOT ver.5. You can copy this macro to your analysis directory and edit it freely at your own risk. Enjoy!

  How to use:

  Edit the configurations at the head of gainCurve() and
  [katagiri@heag05 test]$ root -b -q gainCurveMPPC.C >& ./gainCurveMPPC.log

  A lot of messages are dumped. If you want see these messages, 
  you first use "script (log file)" command before invoking ROOT.
  After quiting ROOT, you enter "exit". You can obtain a log file.

*/

#include<iostream>
#include<fstream>
#include<sstream>
#include<cstdlib>

  Double_t DACToHV(Int_t dac, Double_t hv_bias=55., Int_t hvtype=1){
    // dac : 9 bit dac value. 
    // reference of bias voltage  
    // hv type: see manual p.52 internal: 0 (2.5V), external: 1 (4.5V). They are given by setup/ref8bitDAC.txt.
    Double_t hv=0.;
    if (dac < 256 ) {
      cout << "In DACToHV(). Unexpected DAC setting? According to the manual, HV should be off since it does not work when HV is off." << endl;
      return hv;
    }
    dac -= 256;
    hv=hv_bias;
    if (hvtype == 1) hv -= 4.5 - (Double_t)dac * 0.02;
    else if (hvtype == 0) hv -= 2.5 - (Double_t)dac * 0.02; 
    else {
      cout << "Unexpected hvtype in DACToHV(). hytype must be 0 or 1." << endl;
      return hv;
    }
    return hv;
     };

Int_t HVToDAC(Double_t hv, Double_t hv_bias=55., Int_t hvtype=1){
  // hv: HV value
  // reference of bias voltage  
  // hv type: see manual p.52 internal: 0 (2.5V), external: 1 (4.5V). They are given by setup/ref8bitDAC.txt.
  // dac : 9 bit dac value. 
  const Int_t max_dac=240; // a dac value above this value should not be used according to the manual p.54
  Double_t dhv = hv - hv_bias;
  Int_t dac=0;
  if (hvtype == 1) dac=(Int_t) ((dhv+4.5)/0.02);
  else if (hvtype == 0) dac=(Int_t) ((dhv+2.5)/0.02);
  else {
    cout << "Unexpected hvtype in HVToDAC(). hytype must be 0 or 1." << endl;
    return dac;
  }
  // assuming HV is ON
  if (dac > max_dac) 
    cout << "Warning in HVToDAC(). The DAC (except for 9bit, i.e., DAC=dac value - 256) should be below " << max_dac << " according to the manual p.55." << endl;
  dac += 256;
  return dac;  // 9bit is 1 (ON)
}

void  gainCurveMPPC(){
  const Int_t ndata=3;
  const TString caldata[ndata]={"./20210901.cal","./20210901.cal","./20210901.cal"};
  const TString hvdata1[ndata]={"./easiroc_sample_setup/Input8bitDAC1.txt","./easiroc_sample_setup/Input8bitDAC1.txt","./easiroc_sample_setup/Input8bitDAC1.txt"}; // Input8bitDAC1.txt 0-31ch 
  const TString hvdata2[ndata]={"./easiroc_sample_setup/Input8bitDAC2.txt","./easiroc_sample_setup/Input8bitDAC2.txt","./easiroc_sample_setup/Input8bitDAC2.txt"}; // Input8bitDAC2.txt 32-63ch
  const TString hvdata_cal="./calibrated_hvconfig.txt"; // output hv configuration data
  const Double_t conv_fac_calibrated=100; // new hv configuration data are ajusted in order for the conversion factor to be conv_fac_calibrated. This value largely affect the resolution and noise level. So you should determine this by checking the spectrums and pedestal tables. 
  const Double_t hv_bias=50.;
  const Int_t hv_type=1; // used in DACToHV(). see manual p.52 internal: 0 (2.5V), external: 1 (4.5V) 
  const Double_t conv_fac_error=0.03; // This is used for fitting. Strictly speaking, this should be determined by the uncertainty of peak search using TSpectrum, which is difficult to estimate. So I (Katagiri) roughly set 3% from the spread of the distribution of conversion factors of all channels. So you should not seriously consider the resulting statistical values after fitting.
  const Double_t hv_error=0.01; // we do not know this value. But I set +-0.01V since the precision of DAC is 20mV.
  TString plot="./gain_curve.pdf";
  const Double_t plot_xmin=40.; // also used in fitting
  const Double_t plot_xmax=55.; // also used in fitting

  const Int_t max_channel=64;
  Double_t conv_fac[max_channel][ndata];
  Double_t hv[max_channel][ndata];
  
  for (Int_t idata=0;idata<ndata;idata++) {
    
    // calibration data
    std::ifstream ifcal(caldata[idata].Data(), std::ios::in);
    if(!ifcal.is_open()){
      std::cout << "There is not a calibration file " << caldata[idata].Data()  << std::endl;
      return;
    }
    
    std::string line;
    while ( getline(ifcal,line) ) {
      std::istringstream ss(line);
      Int_t tmp_ch;
      Double_t tmp_conv_fac, tmp_meanph; 
      if ( ! (ss >> tmp_ch >> tmp_conv_fac >> tmp_meanph ) ) continue;
      if ( tmp_ch < 0 || tmp_ch >= max_channel) {
	std::cout << "Warning: calibration data may be not correctly formatted. Channel ID is not correctly given." << std::endl;
	return;
      }
      conv_fac[tmp_ch][idata] = tmp_conv_fac;
      //      cout << "ch, conversion factor: " << tmp_ch << " " << tmp_conv_fac << endl;
    }
    ifcal.close();

    // hv setting 1 (0-31ch)
    std::ifstream ifhv1(hvdata1[idata].Data(), std::ios::in);
    if(!ifhv1.is_open()){
      std::cout << "There is not a HV data 1 file " << hvdata1[idata].Data()  << std::endl;
      return;
    }
    std::ifstream ifhv2(hvdata2[idata].Data(), std::ios::in);
    if(!ifhv2.is_open()){
      std::cout << "There is not a HV data 2 file " << hvdata2[idata].Data()  << std::endl;
      return;
    }
    //    
    while ( getline(ifhv1,line) ) {
      std::istringstream ss(line);
      Double_t tmp_header[3]; 
      Int_t dac[32]; 
      if ( ! (ss >> tmp_header[0] >> tmp_header[1] >> tmp_header[2] 
	      >> dac[0] >> dac[1] >> dac[2] >> dac[3] 
	      >> dac[4] >> dac[5] >> dac[6] >> dac[7] 
	      >> dac[8] >> dac[9] >> dac[10] >> dac[11] 
	      >> dac[12] >> dac[13] >> dac[14] >> dac[15] 
	      >> dac[16] >> dac[17] >> dac[18] >> dac[19] 
	      >> dac[20] >> dac[21] >> dac[22] >> dac[23] 
	      >> dac[24] >> dac[25] >> dac[26] >> dac[27] 
	      >> dac[28] >> dac[29] >> dac[30] >> dac[31] 
	      )) continue;
      else {
	for (Int_t i=0;i<32;i++) {
	  hv[i][idata]=DACToHV(dac[i],hv_bias, hv_type);
	  //	  cout << "ch, hv dac, hv(V): " << i << " " << dac[i] << " " << hv[idata][i] << endl;
	}
	break;
      }
    }
    ifhv1.close();
    // 
    while ( getline(ifhv2,line) ) {
      std::istringstream ss(line);
      Double_t tmp_header[3]; 
      Int_t dac[32]; 
      if ( ! (ss >> tmp_header[0] >> tmp_header[1] >> tmp_header[2] 
	      >> dac[0] >> dac[1] >> dac[2] >> dac[3] 
	      >> dac[4] >> dac[5] >> dac[6] >> dac[7] 
	      >> dac[8] >> dac[9] >> dac[10] >> dac[11] 
	      >> dac[12] >> dac[13] >> dac[14] >> dac[15] 
	      >> dac[16] >> dac[17] >> dac[18] >> dac[19] 
	      >> dac[20] >> dac[21] >> dac[22] >> dac[23] 
	      >> dac[24] >> dac[25] >> dac[26] >> dac[27] 
	      >> dac[28] >> dac[29] >> dac[30] >> dac[31] 
	      )) continue;
      else {
	for (Int_t i=0;i<32;i++) {
	  Int_t ch=i+32;
	  hv[ch][idata]=DACToHV(dac[i],hv_bias, hv_type);
	  // cout << "ch, hv dac, hv(V): " << ch << " " << dac[i] << " " << hv[idata][ch] << endl;
	}
	break;
      }
    }
    ifhv2.close();
  }

  // temporal, make pseudo data
  for (Int_t idata=1;idata<ndata;idata++) {
    for (Int_t ch=0;ch<64;ch++) {
      hv[ch][idata] += (Double_t)idata * 2.;
      conv_fac[ch][idata] *= (1.+(Double_t)idata * 2.);
    }
  }
  //

  // fit, plot and obtain calibrated hv configurations
  // gROOT->SetBatch(kTRUE);
  Double_t hv_cal[max_channel];
  Double_t dac_cal[max_channel];
  gStyle->SetPadLeftMargin(0.15);
  gStyle->SetPadBottomMargin(0.15);
  gStyle->SetPadRightMargin(0.01);
  TCanvas c1("c1","gain curve",0,0,700,500);
  c1.Divide(4,4,0.01,0.01);
  for (Int_t ch=0;ch<max_channel;ch++) {
    cout << "Start channel " << ch << " fit..." << endl;
    Double_t tmp_xerror[ndata],tmp_yerror[ndata];
    for (Int_t idata=0;idata<ndata;idata++) {
      tmp_xerror[idata] = hv_error;
      tmp_yerror[idata] = conv_fac[ch][idata] * conv_fac_error;
    }
    TGraphErrors *g=new TGraphErrors(ndata,hv[ch],conv_fac[ch], tmp_xerror, tmp_yerror);
    TString gtitle="channel "; gtitle += ch; 
    g->SetTitle(gtitle);
    TAxis *ax=g->GetXaxis();
    ax->SetTitle("HV (V)");
    ax->SetTitleSize(0.06);
    ax->SetLabelSize(0.06);
    ax->SetRangeUser(plot_xmin,plot_xmax);

    TAxis *ay=g->GetYaxis();
    ay->SetTitle("Conversion factor (ADC/p.e.)");
    ay->SetTitleSize(0.06);
    ay->SetLabelSize(0.06);
    g->SetMinimum(0.);

    TF1 *func = new TF1("func","[0]*(x-[1])",plot_xmin,plot_xmax);
    func->SetParameters(1. ,53.); // from MPPC manual, breakdown voltage=53V
    func->SetParLimits(0,0.,1.e+3);
    func->SetParLimits(1,plot_xmin,plot_xmax);
    Int_t ipad=ch%16 +1;

    c1.cd(ipad);
    g->Draw("AP");
    g->Fit(func);
    c1.Update();

    if (ch == 15)
      c1.Print(plot+"(","pdf");
    else if (ch == max_channel-1)
      c1.Print(plot+")","pdf");
    //c1.Print(plot,"pdf");
    else if (ipad == 16 && ch != 15)
      c1.Print(plot,"pdf");

    // calibrated DAC and HV values
    Double_t tmp_x=func->GetX(conv_fac_calibrated);
    dac_cal[ch]=HVToDAC(tmp_x,hv_bias,hv_type);
    hv_cal[ch]=DACToHV(dac_cal[ch],hv_bias,hv_type);// this value is not the same as tmp_x because the precision of DAC is 20mV.
  }
  // output hv configuration file
  cout << "hv configrations with the conversion factor of around " 
       << conv_fac_calibrated << " is being written in " << hvdata_cal << endl;
  std::ofstream ofcal(hvdata_cal.Data());

  ofcal << "# " << hvdata_cal.Data() << " this file is automatically generated by gainCurveMPPC() in gainCurveMPPC.C" <<endl;
  ofcal << "# parameters (No. data, hv reference bias, hv type, the assumed conversion factor): " << ndata << " " << hv_bias << " " << hv_type << " " << conv_fac_calibrated << endl;
  ofcal << "# calibration data are " ;
  for (Int_t idata=0;idata<ndata;idata++) ofcal << caldata[idata] << " ";
  ofcal << endl;
  ofcal << "# hv data (0-31ch) are " ;
  for (Int_t idata=0;idata<ndata;idata++) ofcal << hvdata1[idata] << " ";
  ofcal << endl;
  ofcal << "# hv data (32-63ch) are " ;
  for (Int_t idata=0;idata<ndata;idata++) ofcal << hvdata2[idata] << " ";
  ofcal << endl;

  ofcal << "# 0-31 channel hv DAC  with the conversion factor of around "
	<< conv_fac_calibrated << endl;
  for (Int_t ch=0;ch<32;ch++) ofcal << dac_cal[ch]  << " ";
  ofcal << endl;
  ofcal << "# 0-31 channel HV with the conversion factor of around "
	<< conv_fac_calibrated << endl;
  for (Int_t ch=0;ch<32;ch++) ofcal << hv_cal[ch] << " " ;
  ofcal << endl;
  ofcal << "# 32-63 channel hv DAC  with the conversion factor of around "
	<< conv_fac_calibrated << endl;
  for (Int_t ch=32;ch<63;ch++) ofcal << dac_cal[ch]  << " ";
  ofcal << endl;
  ofcal << "# 32-63 channel HV with the conversion factor of around "
	<< conv_fac_calibrated << endl;
  for (Int_t ch=32;ch<63;ch++) ofcal << hv_cal[ch]  << " ";
  ofcal << endl;
  cout << "You can copy and paste the calibrated DAC data from " << conv_fac_calibrated << " to Input8bitDACx.txt (EASIROC configuration file)." << endl;
  ofcal.close();

}
