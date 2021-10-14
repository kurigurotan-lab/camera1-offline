#!/bin/sh


RECOMPILE="true" # if "true", this executes recompile before analysis. 

echo "Start ana.sh..."
date

if $RECOMPILE = "true" ; then
make clean
make
fi

input_data=../calib/test/2021030201_muon.root
output_root=./ana.root

./ana ${input_data} ${output_root}


echo "End ana.sh."
date


