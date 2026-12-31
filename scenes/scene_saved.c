#include "../airtag_reader_i.h"

#define SAVED_TIMEOUT_MS (2000U)

static void airtag_reader_scene_saved_popup_callback(void* context) {
    AirtagReader* app = context;
    view_dispatcher_send_custom_event(app->view_dispatcher, AirtagReaderEventSavedTimeout);
}

void airtag_reader_scene_saved_on_enter(void* context) {
    AirtagReader* app = context;
    const bool saved = scene_manager_get_scene_state(app->scene_manager, AirtagReaderSceneSaved);

    popup_set_header(app->popup, saved ? "Saved" : "Not saved", 64, 18, AlignCenter, AlignTop);
    popup_set_text(
        app->popup,
        saved ? "Open it from Saved\nin the main menu" : "Check the SD card",
        64,
        32,
        AlignCenter,
        AlignTop);
    popup_set_context(app->popup, app);
    popup_set_callback(app->popup, airtag_reader_scene_saved_popup_callback);
    popup_set_timeout(app->popup, SAVED_TIMEOUT_MS);
    popup_enable_timeout(app->popup);
    view_dispatcher_switch_to_view(app->view_dispatcher, AirtagReaderViewPopup);

    notification_message(app->notifications, saved ? &sequence_success : &sequence_error);
}

bool airtag_reader_scene_saved_on_event(void* context, SceneManagerEvent event) {
    AirtagReader* app = context;

    if(event.type == SceneManagerEventTypeBack || (event.type == SceneManagerEventTypeCustom &&
                                                   event.event == AirtagReaderEventSavedTimeout)) {
        return scene_manager_search_and_switch_to_previous_scene(
            app->scene_manager, AirtagReaderSceneMore);
    }

    return false;
}

void airtag_reader_scene_saved_on_exit(void* context) {
    AirtagReader* app = context;
    popup_reset(app->popup);
}
