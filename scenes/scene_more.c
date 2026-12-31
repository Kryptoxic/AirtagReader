#include "../airtag_reader_i.h"

static void airtag_reader_scene_more_submenu_callback(void* context, uint32_t index) {
    AirtagReader* app = context;
    view_dispatcher_send_custom_event(app->view_dispatcher, index);
}

void airtag_reader_scene_more_on_enter(void* context) {
    AirtagReader* app = context;

    submenu_add_item(
        app->submenu,
        "Show Link",
        AirtagReaderEventShowLink,
        airtag_reader_scene_more_submenu_callback,
        app);

    if(app->link.message_len <= TAG_COPY_MESSAGE_MAX_SIZE) {
        submenu_add_item(
            app->submenu,
            "Emulate",
            AirtagReaderEventEmulate,
            airtag_reader_scene_more_submenu_callback,
            app);
        submenu_add_item(
            app->submenu,
            "Save",
            AirtagReaderEventSave,
            airtag_reader_scene_more_submenu_callback,
            app);
    }
    submenu_set_selected_item(
        app->submenu, scene_manager_get_scene_state(app->scene_manager, AirtagReaderSceneMore));

    view_dispatcher_switch_to_view(app->view_dispatcher, AirtagReaderViewSubmenu);
}

bool airtag_reader_scene_more_on_event(void* context, SceneManagerEvent event) {
    AirtagReader* app = context;
    if(event.type != SceneManagerEventTypeCustom) return false;

    AirtagReaderScene next_scene;
    if(event.event == AirtagReaderEventShowLink) {
        next_scene = AirtagReaderSceneLink;
    } else if(event.event == AirtagReaderEventEmulate) {
        next_scene = AirtagReaderSceneEmulate;
    } else if(event.event == AirtagReaderEventSave) {
        next_scene = AirtagReaderSceneSaveName;
    } else {
        return false;
    }

    scene_manager_set_scene_state(app->scene_manager, AirtagReaderSceneMore, event.event);
    scene_manager_next_scene(app->scene_manager, next_scene);
    return true;
}

void airtag_reader_scene_more_on_exit(void* context) {
    AirtagReader* app = context;
    submenu_reset(app->submenu);
}
