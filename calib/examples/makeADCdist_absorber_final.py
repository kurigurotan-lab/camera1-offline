#!/usr/bin/env python

"""
makeADCdist_absorber_final.py
Generated in Dec 1, 2021
Last update: 
Author: H. Katagiri

This was copied from makeADCdist_absorber.py and modified.

An example shell to use makeADCdist command, generating histograms of ADC distributions. This is almost the same as makeADCdist.py.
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

# for absorber
ana_shell="../bin/makeADCdist"
#nbin=1000
#minadc=-100
#maxadc=1900

# any 1 trigger 
# If there are multiple scintillators, each spectrum can have a large pedestal peak.
# You can cut the pedestal peaks by changing minadc.
nbin=500
minadc=50
maxadc=2550

data_dir="../test/absorber_energy_calib/"
data_prefix="20211130_"
pedestal_table="../test/absorber_energy_calib/20211126.ped"

datas=["udp53v"]

for data in datas:
    rawdata=data_dir+data_prefix+str(data)+".dat"
    outroot=data_dir+data_prefix+str(data)+"_adc.root"
    plot=data_dir+data_prefix+str(data)+"_adc.pdf"
    logfile=data_dir+data_prefix+str(data)+"_adc.log"

    execAna(ana_shell,rawdata,outroot, plot, pedestal_table, logfile, nbin,minadc,maxadc)
