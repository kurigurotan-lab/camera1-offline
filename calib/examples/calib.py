#!/usr/bin/env python

"""
calib.py
Generated in Oct 4, 2021
Author: H. Katagiri

An example shell to use calib command, generating calibrated root file using a calibration table.
You can copy this file to your own directory and edit it freely.

"""
import os

def execAna(ana_shell,rawdata,outroot,pedtable,caltable, logfile):
    cmd=ana_shell  \
        + " " + rawdata + " " + outroot \
        + " " + pedtable + " " + caltable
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
ana_shell="../bin/calib"
rawdata="../test/muon/20220126_muon.dat"
outroot="../test/muon/20220126_muon.root"
pedtable="../test/scatterer_calib/20220125.ped"
caltable="../test/scatterer_calib/20220125_final.cal"
logfile="../test/muon/20220126_muon_cal.log"

execAna(ana_shell,rawdata,outroot, pedtable, caltable, logfile)
