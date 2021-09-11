#!/bin/python
# 28/1/2021 bat_ana_all_ana13
# run multiple jobs

import os

print "You should check the directory in bat*.sh."

xress=[2] # cm

eres_factors=[1.0]
energies=[1.333,4.438]

threshold=0.02 # MeV; 20keV is sigma_abs = sigma_comp for plastic scintilator
thres="THRESHOLD="+str(threshold)

nmin=1
nmax=100 # up to nmax

for e in energies:
    energy="ENERGY="+str(e)
    for xres in xress :
        xres="XRES="+str(xres)
        for eres_factor in eres_factors:
            eres="ERESFACTOR="+str(eres_factor)
            for i in range(nmin,nmax+1):
                jobid="JOBID="+str(i)
                cmd="pjsub ./bat_ana.sh -x "+xres+","+eres+","+energy+","+thres+","+jobid
                #print cmd
                os.system(cmd)
