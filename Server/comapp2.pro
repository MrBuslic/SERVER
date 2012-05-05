include(comapp_common.pro)

DEFINES += SECOND_SERVER

Release:DESTDIR = srv2/release
Release:OBJECTS_DIR = srv2/release/.obj
Release:MOC_DIR = srv2/release/.moc
Release:RCC_DIR = srv2/release/.rcc
Release:UI_DIR = srv2/release/.ui

Debug:DESTDIR = srv2/debug
Debug:OBJECTS_DIR = srv2/debug/.obj
Debug:MOC_DIR = srv2/debug/.moc
Debug:RCC_DIR = srv2/debug/.rcc
Debug:UI_DIR = srv2/debug/.ui