#include "../airtag_reader_i.h"

#include "../reader/find_my_url.h"

#include <toolbox/name_generator.h>

static void airtag_reader_scene_save_name_text_input_callback(void* context) {
    AirtagReader* app = context;
    view_dispatcher_send_custom_event(app->view_dispatcher, AirtagReaderEventNameEntered);
}

static bool airtag_reader_scene_save_name_save(AirtagReader* app) {
    FuriString* path = furi_string_alloc_printf(
        "%s/%s%s", furi_string_get_cstr(app->folder), app->file_name, AIRTAG_READER_FILE_EXTENSION);
    const bool saved = tag_copy_save(&app->link, furi_string_get_cstr(path));
    furi_string_free(path);
    return saved;
}

void airtag_reader_scene_save_name_on_enter(void* context) {
    AirtagReader* app = context;

    // Date and time tell the copies apart, because the link of a paired AirTag changes
    name_generator_make_detailed(
        app->file_name,
        sizeof(app->file_name),
        find_my_url_get_item(app->link.url) == FindMyItemAirTag ? "AirTag" : "FindMy");

    // Refuses the names of existing files
    app->file_validator = validator_is_file_alloc_init(
        furi_string_get_cstr(app->folder), AIRTAG_READER_FILE_EXTENSION, NULL);
    text_input_set_validator(app->text_input, validator_is_file_callback, app->file_validator);
    text_input_set_header_text(app->text_input, "Name the copy");
    text_input_set_result_callback(
        app->text_input,
        airtag_reader_scene_save_name_text_input_callback,
        app,
        app->file_name,
        sizeof(app->file_name),
        false);

    view_dispatcher_switch_to_view(app->view_dispatcher, AirtagReaderViewTextInput);
}

bool airtag_reader_scene_save_name_on_event(void* context, SceneManagerEvent event) {
    AirtagReader* app = context;

    if(event.type == SceneManagerEventTypeCustom && event.event == AirtagReaderEventNameEntered) {
        scene_manager_set_scene_state(
            app->scene_manager, AirtagReaderSceneSaved, airtag_reader_scene_save_name_save(app));
        scene_manager_next_scene(app->scene_manager, AirtagReaderSceneSaved);
        return true;
    }

    return false;
}

void airtag_reader_scene_save_name_on_exit(void* context) {
    AirtagReader* app = context;

    text_input_reset(app->text_input);
    validator_is_file_free(app->file_validator);
    app->file_validator = NULL;
}
