include(comapp_common.pro)

QT += testlib
CONFIG  -= qaxserver

########## Список срр-файлов, подменяющих оригинальные в тестовой сборке. 
########## Указанные файлы должны быть в папке tests\

TESTING = main.cpp  \
 			OMNIBUSModule.cpp \
 			OMNIBUSModuleDevice.cpp \
			MDSModule.cpp \
			PSModule.cpp \
			omnibus/OMNI_controller.cpp \
			OSC5Module.cpp \
			RFSWModule.cpp \
			OLSModule.cpp \
			GSCHModule.cpp
 			
HEADERS += tests/TestCases.hpp \
	   tests/mkprm_tests.hpp
################################################################################
########## Ниже ничего менять не надо.

defineReplace(makeTest) {
    names = $$ARGS
    files =

    for(name, names) {
        newName = tests/$${name}
        files += $$newName
    }
    return($$files)
}

SOURCES -= 	$$TESTING
SOURCES +=  $$makeTest($$TESTING)

DEFINES += TEST_ENV


Release:DESTDIR = testenv/release
Release:OBJECTS_DIR = testenv/release/.obj
Release:MOC_DIR = testenv/release/.moc
Release:RCC_DIR = testenv/release/.rcc
Release:UI_DIR = testenv/release/.ui

Debug:DESTDIR = testenv/debug
Debug:OBJECTS_DIR = testenv/debug/.obj
Debug:MOC_DIR = testenv/debug/.moc
Debug:RCC_DIR = testenv/debug/.rcc
Debug:UI_DIR = testenv/debug/.ui