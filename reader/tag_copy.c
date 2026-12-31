#include "tag_copy.h"

#include "ndef.h"

#include <furi.h>
#include <nfc/helpers/nfc_data_generator.h>
#include <nfc/protocols/mf_ultralight/mf_ultralight.h>

#define NTAG216_CC_PAGE        (3U)
#define NTAG216_USER_PAGE      (4U)
#define NTAG216_USER_SIZE      (872U)
#define TYPE_2_TAG_CC_READONLY (0x0FU)

NfcDevice* tag_copy_alloc(const TagLink* link) {
    furi_check(link);

    if(link->message_len > TAG_COPY_MESSAGE_MAX_SIZE) return NULL;

    NfcDevice* device = nfc_device_alloc();
    nfc_data_generator_fill_data(NfcDataGeneratorTypeNTAG216, device);

    MfUltralightData* data = mf_ultralight_alloc();
    nfc_device_copy_data(device, NfcProtocolMfUltralight, data);
    data->page[NTAG216_CC_PAGE].data[3] = TYPE_2_TAG_CC_READONLY;
    const bool fits = type_2_tag_write_ndef(
        link->message, link->message_len, data->page[NTAG216_USER_PAGE].data, NTAG216_USER_SIZE);
    furi_check(fits);
    nfc_device_set_data(device, NfcProtocolMfUltralight, data);
    mf_ultralight_free(data);

    return device;
}

bool tag_copy_save(const TagLink* link, const char* path) {
    furi_check(path);

    NfcDevice* device = tag_copy_alloc(link);
    if(!device) return false;

    const bool saved = nfc_device_save(device, path);
    nfc_device_free(device);
    return saved;
}

static bool tag_copy_read(void* context, uint8_t page, uint8_t block[TYPE_2_TAG_READ_SIZE]) {
    const MfUltralightData* data = context;

    // A partial dump has fewer pages than the capability container promises
    const size_t page_count = TYPE_2_TAG_READ_SIZE / MF_ULTRALIGHT_PAGE_SIZE;
    if(page + page_count > data->pages_read) return false;

    memcpy(block, data->page[page].data, TYPE_2_TAG_READ_SIZE);
    return true;
}

bool tag_copy_load(TagLink* link, const char* path) {
    furi_check(link);
    furi_check(path);

    bool loaded = false;
    NfcDevice* device = nfc_device_alloc();

    if(nfc_device_load(device, path) &&
       nfc_device_get_protocol(device) == NfcProtocolMfUltralight) {
        MfUltralightData* data = mf_ultralight_alloc();
        nfc_device_copy_data(device, NfcProtocolMfUltralight, data);
        loaded = type_2_tag_read_ndef(tag_copy_read, data, link->message, &link->message_len) ==
                     NdefTagErrorNone &&
                 ndef_get_uri(link->message, link->message_len, link->url, sizeof(link->url));
        mf_ultralight_free(data);
    }

    nfc_device_free(device);
    return loaded;
}
