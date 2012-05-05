TEMPLATE = app
CONFIG  += qaxserver

# Input
INCLUDEPATH += $$(LOKI_HOME)/include \
			      "$$(BOOST_HOME)" \
			      "$$(OMNIBUS_HOME)"/INCLUDE \

SOURCES += 	main.cpp \
		      	application.cpp \
			OMNIBUSModule.cpp \
		  	qtservice/qtservice.cpp \
			qtservice/qtservice_win.cpp \
			omnibus/omnibus.cpp \
			omnibus/OMNI_abonent.cpp \
			omnibus/OMNI_controller.cpp \
			omnibus/OMNI_monitor.cpp

HEADERS += 	application.h \
			OMNIBUSModule.h \
			qtservice/qtservice.h \
			qtservice/qtservice_p.h \
			omnibus/omnibus.h \
			omnibus/OMNI_abonent.h \
			omnibus/OMNI_controller.h \
			omnibus/OMNI_monitor.h  

RC_FILE  = icon.rc


LIBS += -L"$$(OMNIBUS_HOME)"/LIB

LIBS += -lBTICARD
LIBS += -lBTI1553
DEFINES += LOKI_CLASS_LEVEL_THREADING
DEFINES += BOOST_ALL_NO_LIB