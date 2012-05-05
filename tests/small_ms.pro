TEMPLATE = app
QT += network

# Input
INCLUDEPATH += "$$(LOKI_HOME)/include" \
			      "$$(BOOST_HOME)" \
			      "$$(VISA_HOME)/INCLUDE" \
			      "$$(OMNIBUS_HOME)/INCLUDE" \
			      TZ/WordParser/interfaces
SOURCES += 	small_ms.cpp \
			MSModule.cpp \
			MBASEModule.cpp \
			CRC/CrcUnit.cpp \
			kpi/mkpa.c

HEADERS += 		HWModule.h \
			MSModule.h \
			MBASEModule.h \
			kpi/general.h \
			kpi/mkpa.h \
			Settings.h

RC_FILE  = comapp.rc


LIBS += -L"$$(BOOST_HOME)/stage/lib"
LIBS += -L"$$(VISA_HOME)/LIB/MSC"
LIBS += -L"$$(OMNIBUS_HOME)/LIB"

LIBS += -lunmbase_32
LIBS += -lunms_32
LIBS += -lVISA32
DEFINES += LOKI_CLASS_LEVEL_THREADING
DEFINES += BOOST_ALL_NO_LIB
DEFINES += _CRT_SECURE_NO_WARNINGS