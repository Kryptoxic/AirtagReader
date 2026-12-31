#pragma once

#include "reader/tag_copy.h"
#include "reader/tag_reader.h"
#include "scenes/scenes.h"

#include <dialogs/dialogs.h>
#include <gui/gui.h>
#include <gui/modules/popup.h>
#include <gui/modules/submenu.h>
#include <gui/modules/text_input.h>
#include <gui/modules/validators.h>
#include <gui/modules/widget.h>
#include <gui/scene_manager.h>
#include <gui/view_dispatcher.h>
#include <nfc/nfc.h>
#include <nfc/nfc_listener.h>
#include <notification/notification_messages.h>
#include <storage/storage.h>

#define AIRTAG_READER_FILE_EXTENSION ".nfc"
#define AIRTAG_READER_FILE_NAME_SIZE (32U)

// Text areas that show only whole lines, on an empty screen and above the button row
#define TEXT_AREA_FULL         0, 2, 128, 56
#define TEXT_AREA_WITH_BUTTONS 0, 2, 128, 45

typedef enum {
    AirtagReaderViewSubmenu,
    AirtagReaderViewPopup,
    AirtagReaderViewWidget,
    AirtagReaderViewTextInput,
} AirtagReaderView;

typedef enum {
    AirtagReaderEventMenuRead,
    AirtagReaderEventMenuSaved,
    AirtagReaderEventMenuAbout,
    AirtagReaderEventRetry,
    AirtagReaderEventMore,
    AirtagReaderEventShowLink,
    AirtagReaderEventEmulate,
    AirtagReaderEventSave,
    AirtagReaderEventNameEntered,
    AirtagReaderEventSavedTimeout,
    /** Offset for TagReaderEvent values. Such an event may still arrive after its scene was left,
     * so it must not be mistaken for one of the events above. */
    AirtagReaderEventReader,
} AirtagReaderEvent;

typedef struct {
    Gui* gui;
    DialogsApp* dialogs;
    NotificationApp* notifications;
    ViewDispatcher* view_dispatcher;
    SceneManager* scene_manager;

    Submenu* submenu;
    Popup* popup;
    Widget* widget;
    TextInput* text_input;
    ValidatorIsFile* file_validator; /**< Not NULL while a file name is entered. */

    Nfc* nfc;
    TagReader* reader;
    NfcListener* listener; /**< Not NULL while a copy is emulated. */

    TagLink link; /**< From the last tag that was read or opened. */
    FuriString* folder; /**< Full path of the folder with the saved copies. */
    char file_name[AIRTAG_READER_FILE_NAME_SIZE];
} AirtagReader;
