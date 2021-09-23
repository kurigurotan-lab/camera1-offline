#!/usr/bin/env python

"""
makeADCdist.py
Generated in Sep 5, 2021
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
rawdata="../test/20210901_cal.dat"
outroot="../test/20210901_adc.root"
plot="../test/20210901_adc.pdf"
pedestal_table="../test/20210901.ped"
logfile="../test/20210901_adc.log"


execAna(ana_shell,rawdata,outroot, plot, pedestal_table, logfile)

# for absorber
#nbin=1000
#minadc=-100
#maxadc=1900
#execAna(ana_shell,rawdata,outroot, plot, pedestal_table, logfile, nbin,minadc,maxadc)
