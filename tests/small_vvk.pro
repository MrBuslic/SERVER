TEMPLATE = app
QT += network

# Input
INCLUDEPATH += "$$(LOKI_HOME)/include" \
			      "$$(BOOST_HOME)" \
			      "$$(VISA_HOME)/INCLUDE" \
			      "$$(OMNIBUS_HOME)/INCLUDE" \
			      TZ/WordParser/interfaces
SOURCES += 	small_vvk.cpp \
			MBASEModule.cpp \
			VVKModule.cpp \
			IS4Module.cpp \			
			CRC/CrcUnit.cpp \
			kpi/mkpa.c

HEADERS += 		HWModule.h \
			MBASEModule.h \
			VVKModule.h \
			IS4Module.h \
			kpi/general.h \
			kpi/mkpa.h \
			Settings.h

RC_FILE  = comapp.rc


LIBS += -L"$$(BOOST_HOME)/stage/lib"
LIBS += -L"$$(VISA_HOME)/LIB/MSC"
LIBS += -L"$$(OMNIBUS_HOME)/LIB"

LIBS += -lunmbase_32
LIBS += -lunvvk4
LIBS += -lunis4
LIBS += -lVISA32
DEFINES += LOKI_CLASS_LEVEL_THREADING
DEFINES += BOOST_ALL_NO_LIB
DEFINES += _CRT_SECURE_NO_WARNINGS