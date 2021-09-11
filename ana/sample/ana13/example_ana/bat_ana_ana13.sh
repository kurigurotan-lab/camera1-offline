#!/bin/sh
#### bat_ana_ana12.sh

#PJM -L "rscunit=common"
#PJM -L "rscgrp=A"
#####PJM -L "rscgrp=B"
#PJM -L "vnode=1"
#PJM -L "vnode-core=1"
#PJM -L "vnode-mem=5Gi"

cd /disk/gamma/cta/work/katagiri/work/gammaeye/20121801_multiple_compton/build/result3/ana13

./ana.sh ${XRES} ${ERESFACTOR} ${ENERGY} ${THRESHOLD} ${JOBID}


