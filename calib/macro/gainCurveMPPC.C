/*
  gainCurveMPPC.C  (calib/macro/gainCurveMPPC.C)
  author: H. Katagiri (Ibaraki Univ.)
  Generated on Sep 24, 2021
  Updated on Jan 25, 2022

  This ROOT macro obtains gain curves for each channel by fitting gain-HV dependences and the HV configurations where the gain (conversion factor) is the same for all channels. You can get the final HV configuration as a text file, copy and paste them on the HV setting files of EASIROC (Input8bitDAC1.txt, Input8bitDAC2.txt), and do the calibration again to obtain the final calibration file.

  This macro assumes ROOT ver.5. You can copy this macro to your analysis directory and edit it freely at your own risk. Enjoy!

  How to use:

(1) Configuration
You should edit the configuration at the beginning of void gainCurveMPPC().

(2) execution
[katagiri@heag05 scatterer_calib]$  root -q -b gainCurveMPPC.C >& gainCurveMPPC.log

  A lot of messages are dumped. If you want see these messages, 
  you first use "script (log file)" command before invoking ROOT.
  After quiting ROOT, you enter "exit". You can obtain a log file.

(3)  check results
- log file
[katagiri@heag05 scatterer_calib]$ less gainCurveMPPC.log 

  If you see the warning message
  "Warning in HVToDAC(). The DAC (except for 9bit, i.e., DAC=dac value - 256) should be above 0. The value of hv_bias_final is too low?", the hv_bias value may be too low, which depends on conv_fac_calibrated, i.e., target gain. HV values for each pixel can be ajusted as HV = hv_bias_final - DAC adjustment within DAC adjustment < 4.5V. If they are out of range, we cannot set HV values of EASIROC.

- calibration data
[katagiri@heag05 scatterer_calib]$ less calibrated_hvconfig.txt
- plot
  [katagiri@heag05 scatterer_calib]$ evince gain_curve.pdf &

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
  if (dac < 0 )
    cout << "Warning in HVToDAC(). The DAC (except for 9bit, i.e., DAC=dac value - 256) should be above 0. The value of hv_bias_final is too low?"  << endl;

  dac += 256;
  return dac;  // 9bit is 1 (ON)
}

void  gainCurveMPPC(){
  //// configuration
  const Int_t ndata=3;

  const TString caldata[ndata]={"./20220125_udp48v.cal","./20220125_udp49v.cal","./20220125_udp50v.cal"};
  const TString hvdata1[ndata]={"./Input8bitDAC1.txt","./Input8bitDAC1.txt","./Input8bitDAC1.txt"}; // Input8bitDAC1.txt 0-31ch 
  const TString hvdata2[ndata]={"./Input8bitDAC2.txt","./Input8bitDAC2.txt","./Input8bitDAC2.txt"}; // Input8bitDAC2.txt 32-63ch
  const TString hvdata_cal="./calibrated_hvconfig.txt"; // output hv configuration data
  TString plot="./gain_curve.pdf";

  const Double_t hv_bias[ndata]={48.,49.,50.};
  const Double_t conv_fac_calibrated=30.; // new hv configuration data are ajusted in order for the conversion factor to be conv_fac_calibrated. Conversion factors of scatterers are defined as ch/photoelectron. This value largely affect the resolution, noise level and spectral shape. So you should determine this by checking the spectrums and pedestal tables. 
  const Double_t hv_bias_final=50.; // This depends on conv_fac_calibrated, i.e., target gain. HV values for each pixel can be ajusted as HV = hv_bias_final - DAC adjustment within DAC adjustment < 4.5V. If they are out of range, we cannot set HV values of EASIROC.
  const Int_t hv_type=1; // used in DACToHV(). see manual p.52 internal: 0 (2.5V), external: 1 (4.5V) 
  const Double_t hv_error=0.01; // we do not know this value. But I set +-0.01V since the precision of DAC is 20mV.
  
  const Double_t hv_diff=6.5; // assumed difference of HV values between EASIROC setup and real values based on the measurement by Harada.

  const Double_t plot_xmin=30.; // also used in fitting
  const Double_t plot_xmax=55.; // also used in fitting
  
  //// end of configuration

  const Int_t max_channel=64;
  Double_t conv_fac[max_channel][ndata];
  Double_t hv[max_channel][ndata];

  Double_t hv_cal[max_channel];
  Double_t dac_cal[max_channel];
  Double_t hv_cal_real[max_channel];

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
      Double_t tmp_conv_fac, tmp_meanph, tmp_meanph_err; 
      if ( ! (ss >> tmp_ch >> tmp_conv_fac >> tmp_meanph >> tmp_meanph_err ) ) continue;
      if ( tmp_ch < 0  || tmp_ch >= max_channel) {
	std::cout << "Warning: calibration data may be not correctly formatted. Channel ID is not correctly given." << std::endl;
	return;
      }
      conv_fac[tmp_ch][idata] = tmp_conv_fac;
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
    Double_t tmp_hv[64];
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
	  tmp_hv[i]=DACToHV(dac[i],hv_bias[idata], hv_type);
	  if (idata == 0) {
	    hv_cal[i]=tmp_hv[i];
	    dac_cal[i]=dac[i];
	    hv_cal_real[i]=tmp_hv[i]+hv_diff;
	  }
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
	  Int_t ii=i+32;
	  tmp_hv[ii]=DACToHV(dac[i],hv_bias[idata], hv_type);
	  if (idata == 0) {
	    hv_cal[ii]=tmp_hv[ii];
	    dac_cal[ii]=dac[i];
	    hv_cal_real[ii]=tmp_hv[ii]+hv_diff;
	  }
	}
	break;
      }
    }
    ifhv2.close();
    
    for (Int_t ichannel=0;ichannel<max_channel;ichannel++) {
      hv[ichannel][idata] = tmp_hv[ichannel];
    }
  }

  // fit, plot and obtain calibrated hv configurations
  // gROOT->SetBatch(kTRUE);
  gStyle->SetPadLeftMargin(0.2);
  gStyle->SetPadBottomMargin(0.15);
  gStyle->SetPadRightMargin(0.01);
  TCanvas c1("c1","gain curve",0,0,700,500);
  c1.Print(plot+"[","pdf");
  c1.Divide(4,4,0.01,0.01);
  for (Int_t ichannel=0;ichannel<max_channel;ichannel++) {
    cout << "Start channel " << ichannel << " fit..." << endl;
    Double_t tmp_xerror[ndata];
    for (Int_t idata=0;idata<ndata;idata++) tmp_xerror[idata] = hv_error;
    //    TGraphErrors *g=new TGraphErrors(ndata,hv[ichannel], conv_fac[ichannel], tmp_xerror, conv_fac_err[ichannel]);
    TGraph *g=new TGraph(ndata,hv[ichannel], conv_fac[ichannel]);
    TString gtitle="channel "; gtitle += ichannel; 
    g->SetTitle(gtitle);
    g->SetMarkerStyle(20);
    g->SetMarkerSize(1);
    TAxis *ax=g->GetXaxis();
    ax->SetTitle("EASIROC HV (V)");
    ax->SetTitleSize(0.06);
    ax->SetLabelSize(0.06);
    ax->SetRangeUser(plot_xmin,plot_xmax);

    TAxis *ay=g->GetYaxis();
    ay->SetTitle("Conversion factor (ADC/photoelectron)");
    ay->SetTitleSize(0.06);
    ay->SetLabelSize(0.06);
    ay->SetTitleOffset(1.5);
    g->SetMinimum(0.);

    TF1 *func = new TF1("func","[0]*(x-[1])",plot_xmin,plot_xmax);
    func->SetParameters(1, 53.-hv_diff); // from MPPC manual, breakdown voltage=53V
    func->SetParLimits(0,0.,1.e+3);
    func->SetParLimits(1,plot_xmin,plot_xmax);
    Int_t ipad=ichannel%16 +1;

    c1.cd(ipad);
    g->Draw("AP");
    g->Fit(func);
    if (ipad == 16) {
      c1.Update();
      c1.Print(plot,"pdf");
    }
    // calibrated DAC and HV values
    Double_t tmp_x=func->GetX(conv_fac_calibrated);
    dac_cal[ichannel]=HVToDAC(tmp_x,hv_bias_final,hv_type);
    hv_cal[ichannel]=DACToHV(dac_cal[ichannel],hv_bias_final,hv_type);// this value is not the same as tmp_x because the precision of DAC is 20mV.
    hv_cal_real[ichannel]=hv_cal[ichannel]+hv_diff;
  }

  c1.Clear();
  c1.Divide(4,4,0.01,0.01);
  for (Int_t ichannel=0;ichannel<max_channel;ichannel++) {
    cout << "Start channel " << ichannel << " plot with actual HV value..." << endl;
    Double_t tmp_xerror[ndata];
    for (Int_t idata=0;idata<ndata;idata++) tmp_xerror[idata] = hv_error;
    Double_t tmp_hv[ndata];
    for (Int_t idata=0;idata<ndata;idata++) tmp_hv[idata] = hv[ichannel][idata]+hv_diff;
    //  TGraphErrors *g=new TGraphErrors(ndata,tmp_hv, conv_fac[ichannel], tmp_xerror, conv_fac_err[ichannel]);
    TGraph *g=new TGraphErrors(ndata,tmp_hv, conv_fac[ichannel]);
    TString gtitle="channel "; gtitle += ichannel; 
    g->SetTitle(gtitle);
    g->SetMarkerStyle(20);
    g->SetMarkerSize(1);
    TAxis *ax=g->GetXaxis();
    ax->SetTitle("HV (V)");
    ax->SetTitleSize(0.06);
    ax->SetLabelSize(0.06);
    ax->SetRangeUser(plot_xmin,plot_xmax);

    TAxis *ay=g->GetYaxis();
    ay->SetTitle("Conversion factor (ADC/photoelectron)");
    ay->SetTitleSize(0.06);
    ay->SetLabelSize(0.06);
    ay->SetTitleOffset(1.5);
    g->SetMinimum(0.);

    TF1 *func = new TF1("func","[0]*(x-[1])",plot_xmin+hv_diff,plot_xmax+hv_diff);
    func->SetParameters(1 ,53.); // from MPPC manual, breakdown voltage=53V
    func->SetParLimits(0,0.,1.e+3);
    func->SetParLimits(1,plot_xmin,plot_xmax);
    Int_t ipad=ichannel%16 +1;

    c1.cd(ipad);
    g->Draw("AP");
    g->Fit(func);
    if (ipad == 16) {
      c1.Update();
      c1.Print(plot,"pdf");
    }
  }
  c1.Print(plot+"]","pdf");

  // output hv configuration file
  cout << "hv configrations with the conversion factor of around " 
       << conv_fac_calibrated << " is being written in " << hvdata_cal << endl;
  std::ofstream ofcal(hvdata_cal.Data());

  ofcal << "# " << hvdata_cal.Data() << " this file is automatically generated by gainCurveMPPC() in gainCurveMPPC.C" <<endl;
  ofcal << "# parameters (No. data, hv reference bias of this calibration tabel, hv type, the assumed conversion factor, differece between EASIROC HV and real HV): " << ndata << " " << hv_bias_final << " " << hv_type << " " << conv_fac_calibrated << " " << hv_diff << endl;
  ofcal << "# calibration data are " ;
  for (Int_t idata=0;idata<ndata;idata++) ofcal << caldata[idata] << " ";
  ofcal << endl;
  ofcal << "# hv data (0-31ch) are " ;
  for (Int_t idata=0;idata<ndata;idata++) ofcal << hvdata1[idata] << " ";
  ofcal << endl;
  ofcal << "# hv data (32-63ch) are " ;
  for (Int_t idata=0;idata<ndata;idata++) ofcal << hvdata2[idata] << " ";
  ofcal << endl;
  ofcal << "# this file originates from " << hvdata1[0] << " , only the data on the channels used for the absorbers are modified." << endl;
  ofcal << "# 0-31 channel hv DAC  with the conversion factor of around "
	<< conv_fac_calibrated << endl;
  for (Int_t ich=0;ich<32;ich++) ofcal << dac_cal[ich]  << " ";
  ofcal << endl;
  ofcal << "# 0-31 channel HV with the conversion factor of around "
	<< conv_fac_calibrated << endl;
  for (Int_t ich=0;ich<32;ich++) ofcal << hv_cal[ich] << " " ;
  ofcal << endl;
  ofcal << "# 0-31 channel real HV with the conversion factor of around "
	<< conv_fac_calibrated << endl;
  for (Int_t ich=0;ich<32;ich++) ofcal << hv_cal_real[ich] << " " ;
  ofcal << endl;
  ofcal << "# 32-63 channel hv DAC  with the conversion factor of around "
	<< conv_fac_calibrated << endl;
  for (Int_t ich=32;ich<64;ich++) ofcal << dac_cal[ich]  << " ";
  ofcal << endl;
  ofcal << "# 32-63 channel HV with the conversion factor of around "
	<< conv_fac_calibrated << endl;
  for (Int_t ich=32;ich<64;ich++) ofcal << hv_cal[ich]  << " ";
  ofcal << endl;
  ofcal << "# 32-63 channel real HV with the conversion factor of around "
	<< conv_fac_calibrated << endl;
  for (Int_t ich=32;ich<64;ich++) ofcal << hv_cal_real[ich]  << " ";
  ofcal << endl;
  cout << "You can copy and paste the calibrated DAC data from " << conv_fac_calibrated << " to Input8bitDACx.txt (EASIROC configuration file)." << endl;
  cout << "At that time, you must use " << hv_bias_final << " V as a UDP HV value." << endl;
  ofcal.close();
}
