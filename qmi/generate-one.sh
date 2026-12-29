#!/bin/sh
set -e

qmic=$1
input=$2
outdir=$3

"$qmic" -k -f "$input" -o "$outdir"
sed -i 's/#include "libqrtr.h"/#include "qril_qmi_types.h"/' "$outdir"/qmi_*.h
