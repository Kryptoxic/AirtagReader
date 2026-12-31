#pragma once

#include <gui/scene_manager.h>

typedef enum {
    AirtagReaderSceneStart,
    AirtagReaderSceneRead,
    AirtagReaderSceneResult,
    AirtagReaderSceneMore,
    AirtagReaderSceneLink,
    AirtagReaderSceneEmulate,
    AirtagReaderSceneSaveName,
    AirtagReaderSceneSaved,
    AirtagReaderSceneError,
    AirtagReaderSceneAbout,
    AirtagReaderSceneNum,
} AirtagReaderScene;

extern const SceneManagerHandlers airtag_reader_scene_handlers;

void airtag_reader_scene_start_on_enter(void* context);
bool airtag_reader_scene_start_on_event(void* context, SceneManagerEvent event);
void airtag_reader_scene_start_on_exit(void* context);

void airtag_reader_scene_read_on_enter(void* context);
bool airtag_reader_scene_read_on_event(void* context, SceneManagerEvent event);
void airtag_reader_scene_read_on_exit(void* context);

void airtag_reader_scene_result_on_enter(void* context);
bool airtag_reader_scene_result_on_event(void* context, SceneManagerEvent event);
void airtag_reader_scene_result_on_exit(void* context);

void airtag_reader_scene_more_on_enter(void* context);
bool airtag_reader_scene_more_on_event(void* context, SceneManagerEvent event);
void airtag_reader_scene_more_on_exit(void* context);

void airtag_reader_scene_link_on_enter(void* context);
bool airtag_reader_scene_link_on_event(void* context, SceneManagerEvent event);
void airtag_reader_scene_link_on_exit(void* context);

void airtag_reader_scene_emulate_on_enter(void* context);
bool airtag_reader_scene_emulate_on_event(void* context, SceneManagerEvent event);
void airtag_reader_scene_emulate_on_exit(void* context);

void airtag_reader_scene_save_name_on_enter(void* context);
bool airtag_reader_scene_save_name_on_event(void* context, SceneManagerEvent event);
void airtag_reader_scene_save_name_on_exit(void* context);

void airtag_reader_scene_saved_on_enter(void* context);
bool airtag_reader_scene_saved_on_event(void* context, SceneManagerEvent event);
void airtag_reader_scene_saved_on_exit(void* context);

void airtag_reader_scene_error_on_enter(void* context);
bool airtag_reader_scene_error_on_event(void* context, SceneManagerEvent event);
void airtag_reader_scene_error_on_exit(void* context);

void airtag_reader_scene_about_on_enter(void* context);
bool airtag_reader_scene_about_on_event(void* context, SceneManagerEvent event);
void airtag_reader_scene_about_on_exit(void* context);
