#include "../airtag_reader_i.h"

#include <airtag_reader_icons.h>

#define TEXT_X (89U)

void airtag_reader_scene_emulate_on_enter(void* context) {
    AirtagReader* app = context;

    popup_set_icon(app->popup, 0, 8, &I_hold_to_tag_48x48);
    popup_set_header(app->popup, "Emulating", TEXT_X, 14, AlignCenter, AlignTop);
    popup_set_text(app->popup, "Hold phone to\nFlipper's back", TEXT_X, 28, AlignCenter, AlignTop);
    view_dispatcher_switch_to_view(app->view_dispatcher, AirtagReaderViewPopup);

    notification_message(app->notifications, &sequence_blink_start_magenta);

    // The menu offers this only if the message fits. The listener keeps its own copy of the data.
    NfcDevice* device = tag_copy_alloc(&app->link);
    furi_check(device);
    app->listener = nfc_listener_alloc(
        app->nfc, NfcProtocolMfUltralight, nfc_device_get_data(device, NfcProtocolMfUltralight));
    nfc_device_free(device);
    nfc_listener_start(app->listener, NULL, NULL);
}

bool airtag_reader_scene_emulate_on_event(void* context, SceneManagerEvent event) {
    UNUSED(context);
    UNUSED(event);
    return false;
}

void airtag_reader_scene_emulate_on_exit(void* context) {
    AirtagReader* app = context;

    nfc_listener_stop(app->listener);
    nfc_listener_free(app->listener);
    app->listener = NULL;

    notification_message(app->notifications, &sequence_blink_stop);
    popup_reset(app->popup);
}
