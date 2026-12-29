#!/bin/sh
# Generate kernel-style QMI sources from the IDL files in this directory.
# qmic emits #include "libqrtr.h"; rewrite that to the libqril type header
# so generated structs can use qmi_message_header without the old qrtr fork.

set -e

dir=$(CDPATH= cd -- "$(dirname "$0")" && pwd)
out=${1:-$dir}
qmic=${QMIC:-qmic}

for qmi in "$dir"/qril_*.qmi; do
	"$qmic" -k -f "$qmi" -o "$out"
done

for hdr in "$out"/qmi_*.h; do
	sed -i 's/#include "libqrtr.h"/#include "qril_qmi_types.h"/' "$hdr"
done
