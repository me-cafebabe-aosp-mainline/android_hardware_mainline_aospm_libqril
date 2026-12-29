/*
 * Copyright (C) 2022, Linaro Ltd.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <errno.h>

#include "qril_qmi_types.h"

ssize_t qril_qmi_encode_message(void *buf, size_t bsz, int txn_id, void *msg)
{
	struct qmi_message_header *hdr = msg;
	struct qrtr_packet pkt = { .data = buf, .data_len = bsz };
	ssize_t len;

	if (!buf || !hdr || !hdr->ei)
		return -EINVAL;

	len = qmi_encode_message(&pkt, hdr->qmi_header.type, hdr->qmi_header.msg_id,
				 txn_id, msg, hdr->ei);
	if (len > 0) {
		hdr->qmi_header.txn_id = txn_id;
		hdr->qmi_header.msg_len = len - sizeof(hdr->qmi_header);
	}

	return len;
}

ssize_t qril_qmi_decode_message(const void *buf, size_t bsz, void *msg)
{
	struct qmi_message_header *hdr = msg;
	struct qrtr_packet pkt = { .data = (void *)buf, .data_len = bsz };
	unsigned int txn_id;
	int rc;

	if (!buf || !hdr || !hdr->ei)
		return -EINVAL;

	rc = qmi_decode_message(msg, &txn_id, &pkt, hdr->qmi_header.type,
				hdr->qmi_header.msg_id, hdr->ei);
	if (rc >= 0)
		hdr->qmi_header.txn_id = txn_id;

	return rc;
}
