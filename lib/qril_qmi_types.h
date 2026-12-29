#ifndef __QRIL_QMI_TYPES_H__
#define __QRIL_QMI_TYPES_H__

#include <libqrtr.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * struct qmi_message_header - header at the start of each qmic message struct
 * @qmi_header: wire header used for encoding and validation
 * @ei: qmi_elem_info array for this message
 * @service: QMI service this message belongs to
 * @name: message name for debugging
 */
struct qmi_message_header {
	struct qmi_header qmi_header;
	struct qmi_elem_info *ei;
	uint16_t service;
	char *name;
};

ssize_t qril_qmi_encode_message(void *buf, size_t bsz, int txn_id, void *msg);
ssize_t qril_qmi_decode_message(const void *buf, size_t bsz, void *msg);

#ifdef __cplusplus
}
#endif

#endif
