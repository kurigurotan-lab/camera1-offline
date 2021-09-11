#!/bin/sh
### ana12.sh

echo "Start ana.sh..."
date

source ../../../init.sh

#for e in 2 4 6 8 10
#do


xres=$1
eres_factor=$2
e=$3
threshold=$4
jobid=$5

size=8cm8cmt

./ana<<EOF
../gen${size}${e}MeV_${jobid}.root
./ana${size}${e}MeV${xres}cm${eres_factor}eres${threshold}th_${jobid}.root
${e}
${xres}
${eres_factor}
${threshold}
EOF

#done

echo "End ana.sh."
date


