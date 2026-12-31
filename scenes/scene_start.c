#include "../airtag_reader_i.h"

static void airtag_reader_scene_start_submenu_callback(void* context, uint32_t index) {
    AirtagReader* app = context;
    view_dispatcher_send_custom_event(app->view_dispatcher, index);
}

/** Let the user pick a saved copy and load its link. */
static bool airtag_reader_scene_start_open_saved(AirtagReader* app) {
    DialogsFileBrowserOptions options;
    dialog_file_browser_set_basic_options(&options, AIRTAG_READER_FILE_EXTENSION, NULL);
    options.base_path = furi_string_get_cstr(app->folder);

    bool loaded = false;
    FuriString* path = furi_string_alloc_set(app->folder);
    if(dialog_file_browser_show(app->dialogs, path, path, &options)) {
        loaded = tag_copy_load(&app->link, furi_string_get_cstr(path));
        if(!loaded) dialog_message_show_storage_error(app->dialogs, "No link found\nin this file");
    }
    furi_string_free(path);

    return loaded;
}

void airtag_reader_scene_start_on_enter(void* context) {
    AirtagReader* app = context;

    submenu_set_header(app->submenu, "Reader for AirTag");
    submenu_add_item(
        app->submenu,
        "Read",
        AirtagReaderEventMenuRead,
        airtag_reader_scene_start_submenu_callback,
        app);
    submenu_add_item(
        app->submenu,
        "Saved",
        AirtagReaderEventMenuSaved,
        airtag_reader_scene_start_submenu_callback,
        app);
    submenu_add_item(
        app->submenu,
        "About",
        AirtagReaderEventMenuAbout,
        airtag_reader_scene_start_submenu_callback,
        app);
    submenu_set_selected_item(
        app->submenu, scene_manager_get_scene_state(app->scene_manager, AirtagReaderSceneStart));

    view_dispatcher_switch_to_view(app->view_dispatcher, AirtagReaderViewSubmenu);
}

bool airtag_reader_scene_start_on_event(void* context, SceneManagerEvent event) {
    AirtagReader* app = context;
    if(event.type != SceneManagerEventTypeCustom) return false;

    AirtagReaderScene next_scene;
    if(event.event == AirtagReaderEventMenuRead) {
        next_scene = AirtagReaderSceneRead;
    } else if(event.event == AirtagReaderEventMenuSaved) {
        next_scene = AirtagReaderSceneResult;
    } else if(event.event == AirtagReaderEventMenuAbout) {
        next_scene = AirtagReaderSceneAbout;
    } else {
        return false;
    }

    scene_manager_set_scene_state(app->scene_manager, AirtagReaderSceneStart, event.event);
    if(event.event == AirtagReaderEventMenuSaved && !airtag_reader_scene_start_open_saved(app)) {
        return true;
    }
    scene_manager_next_scene(app->scene_manager, next_scene);
    return true;
}

void airtag_reader_scene_start_on_exit(void* context) {
    AirtagReader* app = context;
    submenu_reset(app->submenu);
}
