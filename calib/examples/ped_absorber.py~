#!/usr/bin/env python

"""
ped.py
Generated in Sep 2, 2021
Author: H. Katagiri

An example shell to use pedestal command. You can copy this file to your own directory and edit it freely.

"""
import os

def execAna(ana_shell,rawdata,pedestal_table,pedestal_root, plot, logfile):
    cmd=ana_shell  \
        + " " + rawdata + " " + pedestal_table \
        + " " + pedestal_root + " " + plot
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
ana_shell="../bin/pedestal"
rawdata="../test/20210901_ped.dat"
pedestal_table="../test/20210901.ped"
pedestal_root="../test/20210901_ped.root"
plot="../test/20210901_ped.pdf"
logfile="../test/20210901_ped.log"

execAna(ana_shell,rawdata,pedestal_table,pedestal_root, plot, logfile)
