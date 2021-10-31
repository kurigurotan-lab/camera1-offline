#!/usr/bin/env python

"""
makeADCdistForDACthreshold.py
Generated in Oct 20, 2021
Author: H. Katagiri

An example shell to use makeADCdist command, generating histograms of ADC distributions.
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
# this example assumes that you are in ./pedestal/ directory.
ana_shell="../bin/makeADCdist"
data_dir="../test/dac_threshold/"
data_prefix="20211007_dac_"

dac_values=[400,450,500,550,600,650,700,750,800] # int
pedestal_table="./NoPedestal.ped" # dummy name. If the file does not exists, the pedestal values are assumed to be 0.
nbin=1000
minadc=-100
maxadc=2900

for dac in dac_values:
    rawdata=data_dir+data_prefix+str(dac)+".dat"
    outroot=data_dir+data_prefix+str(dac)+"_adc.root"
    plot=data_dir+data_prefix+str(dac)+"_adc.pdf"
    logfile=data_dir+data_prefix+str(dac)+"_adc.log"
    execAna(ana_shell,rawdata,outroot, plot, pedestal_table, logfile, nbin,minadc,maxadc)


