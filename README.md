# Libqril

Libqril is a high-level library which encompasses event handling, async, service
discovery, and state management for QMI messages. It is built on top of
linux-msm [QRTR](https://github.com/linux-msm/qrtr) and the aospm fork of
[QMIC](https://github.com/aospm/qmic). It's
designed to offer a simple high level interface for communication with Qualcomm
DSPs like the modem found on devices like the OnePlus 6 which use QRTR/QMI.

## Status

The primary user and motivation for this project is
[qrild](https://github.com/aospm/qrild). Please refer to the README there for
more information.

Refer to [libqril.h](/lib/libqril.h) for the API definition, and see
[examples](/examples/) for example usage.

[old](/old/) contains some old code which may still serve as a useful reference for future work. The whole old version of libqril [can be seen here](https://github.com/aospm/qrild/tree/main/libqril)

## Dependencies

Libqril builds against the linux-msm QRTR library and the aospm fork of
[QMIC](https://github.com/aospm/qmic). QMI headers and sources under `qmi/`
are generated with `qmi/generate.sh`. Generated headers include
`qril_qmi_types.h`, which provides the qmic `qmi_message_header` layout and
the encode/decode helpers that sit on top of the current QRTR QMI API.

QRTR APIs used only by this stack are prefixed with `qril_` in libqrtr:
`qmi_header` and `qril_qmi_get_header()`. Signed QMI integer types
(`QMI_SIGNED_*_BYTE`) are part of the shared codec because the generated
NAS tables use them.
