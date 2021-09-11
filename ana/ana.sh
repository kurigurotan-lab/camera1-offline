#!/bin/sh

echo "Start ana.sh..."
date

input_data=../calib/2021030201_muon.root
output_root=./ana.root

./ana<<EOF
${input_data}
${output_root}
EOF

#done

echo "End ana.sh."
date


