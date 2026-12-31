#pragma once

#include "tag_link.h"

#include <nfc/nfc_device.h>

/**
 * Copies of a tag as an NTAG216 with the same NDEF message.
 *
 * A phone opens the same link from the copy. The UID is random and the copy is marked as
 * read-only, so that a phone does not offer to change it.
 */

/** Largest NDEF message that fits: 872 bytes of user memory without the 4 byte TLV header. */
#define TAG_COPY_MESSAGE_MAX_SIZE (868U)

/**
 * @brief Build a copy.
 *
 * @return new device with MIFARE Ultralight data, to be freed with nfc_device_free(),
 *         or NULL if the message does not fit.
 */
NfcDevice* tag_copy_alloc(const TagLink* link);

/**
 * @brief Write a copy to a file in the .nfc format of the firmware.
 */
bool tag_copy_save(const TagLink* link, const char* path);

/**
 * @brief Read the link from a .nfc file of a MIFARE Ultralight or NTAG tag.
 *
 * @return false if the file is not valid or holds no link. The link is undefined in this case.
 */
bool tag_copy_load(TagLink* link, const char* path);
