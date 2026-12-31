#pragma once

#include "ndef_tag.h"

/** The link of a tag, together with the NDEF message that it came from. */
typedef struct {
    uint8_t message[NDEF_MESSAGE_MAX_SIZE];
    size_t message_len;
    char url[NDEF_MESSAGE_MAX_SIZE]; /**< Null-terminated. */
} TagLink;
