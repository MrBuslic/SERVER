TEMPLATE = app
QT += testlib

# Input
INCLUDEPATH +=  $$(OMNIBUS_HOME)/INCLUDE \
				$$(BOOST_HOME)	

SOURCES += 	main_test.cpp \
			../omnibus.cpp \
			../OMNI_abonent.cpp \
			../OMNI_controller.cpp \
			../OMNI_monitor.cpp

HEADERS += 	main_test.h \
			../omnibus.h \
			../OMNI_abonent.h \
			../OMNI_controller.h \
			../OMNI_monitor.h

LIBS += -L$$(OMNIBUS_HOME)/LIB

LIBS += -lBTICARD
LIBS += -lBTI1553