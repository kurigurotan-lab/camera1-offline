#!/usr/bin/env python

"""
makeADCdist_final.py
Generated in Jan 26, 2022
Author: H. Katagiri
Updated on xxxxxxxxx

An example shell to use makeADCdist command, generating histograms of ADC distributions.

Just to make the ADC distribution of the calibration with calibrated HV parameters.

You can copy this file to your own directory and edit it freely.

"""
import os

def execAna(ana_shell,rawdata,outroot, plot, pedestal_table, logfile, nbin=1000, minadc=-100,maxadc=900):
    cmd=ana_shell  \
        + " " + rawdata + " " + outroot \
        + " " + plot + " " + pedestal_table \
        + " " + str(nbin) + " " + str(minadc) + " " + str(maxadc)
    if not logfile == False:
        cmd = cmd + " >& "+logfile
    print "executed command is ",cmd
    os.system(cmd)
    #try:
    #    subprocess.check_call(cmd)
    #except:
    #    print("subprocess.check_call() failed")


def checkDir(result_dir):
    if not os.path.isdir(result_dir):
        os.makedirs(result_dir,0755)



#### main
# this example assumes that you are in example/ directory.
ana_shell="../bin/makeADCdist"

nbin=500
minadc=-100
maxadc=400

data_dir="../test/scatterer_calib/"
data_prefix="20220125_"
pedestal_table="../test/scatterer_calib/20220125.ped"
datas=["final"]

for data in datas:
    rawdata=data_dir+data_prefix+str(data)+".dat"
    outroot=data_dir+data_prefix+str(data)+"_adc.root"
    plot=data_dir+data_prefix+str(data)+"_adc.pdf"
    logfile=data_dir+data_prefix+str(data)+"_adc.log"

    execAna(ana_shell,rawdata,outroot, plot, pedestal_table, logfile, nbin,minadc,maxadc)
