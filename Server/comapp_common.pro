TEMPLATE = app
CONFIG  += qaxserver
CONFIG += qaxcontainer
QT += network

# Input
INCLUDEPATH += "$$(LOKI_HOME)/include" \
			      "$$(BOOST_HOME)" \
			      "$$(VISA_HOME)/INCLUDE" \
			      "$$(OMNIBUS_HOME)/INCLUDE" \
			      TZ/WordParser/interfaces
TYPELIBS = COMMonitor/TLB/common.tlb

SOURCES += 	main.cpp \
		      	application.cpp \
			KP50Module.cpp \
			KP50Device.cpp \
			FOIModule.cpp \
			VVKModule.cpp \
			IS4Module.cpp \
			OLSModule.cpp \
			KPRDModule.cpp \
			GSCHModule.cpp \
			MBASEModule.cpp \
			MDSModule.cpp \
			MN8Module.cpp \
			MN3Module.cpp \
			MFSKModule.cpp \
			OSC5Module.cpp \
			RFSWModule.cpp \
			CBKModule.cpp \
			LKAModule.cpp \
			ADSModule.cpp \
			STUFFModule.cpp \
			RS422Module.cpp \
			MSModule.cpp \
			KPRDModuleDevice.cpp \
			OmnibusKPI.cpp \
			PSModule.cpp \
			OMNIBUSModule.cpp \
			OMNIBUSModuleDevice.cpp \
			qtservice/qtservice.cpp \
			qtservice/qtservice_win.cpp \
			omnibus/omnibus.cpp \
			omnibus/OMNI_abonent.cpp \
			omnibus/OMNI_controller.cpp \
			omnibus/OMNI_monitor.cpp  \
			OKReader.cpp \
			CRC/CrcUnit.cpp \
			kpi/mkpa.c \
			ASN/ASNModule.cpp \
			table.cpp \
			kiak_table.cpp \
			Operatory_upravleniya_sredstvami_MKPA.cpp \
			Operatory_upravleniya_ustrojstvami_BKUPI.cpp \
			Operatory_imitacii_informacii.cpp \
			Operatory_kontrolya_vnekadrovoj_informacii.cpp \
			Operatory_kontrolya_kadrovoj_informacii.cpp \
			Trebovaniya_k_operatoram_upravleniya_kontrolem_ASN_E.cpp \
			Operatory_vydachi_komand_po_MKO.cpp \
			Operatory_scheta_vremeni.cpp \
			Operatory_upravleniya_pitaniem_BKUPI.cpp \
			Operatory_vydachi_informacii_po_VCH_vxodu_i_kontrolya_rezultatov_ee_priema.cpp \
			Operatory_vydachi_texnologicheskix_komand_i_signalov.cpp \
			Operatory_dlya_kontrolya_CBK_i_raboty_s_servisnymi_kanalami_CBK_i_LKA.cpp\
			MKPRMModule.cpp \
			KPRMModule.cpp \
			MBKOIModule.cpp \
			Settings.cpp \
			RRC101Module.cpp \
			serial_port/sport.cpp \
			RBStdModule.cpp


HEADERS += 	application.h \
			HWModule.h \
			KP50Module.h \
			KP50Device.h \
			FOIModule.h \
			VVKModule.h \
			IS4Module.h \
			OLSModule.h \
			KPRDModule.h \
			GSCHModule.h \
			KPRDModuleDevice.h \
			OmnibusKPI.h \
			MBASEModule.h \
			MDSModule.h \
			MN8Module.h \
			MN3Module.h \
			MFSKModule.h \
			OSC5Module.h \
			RFSWModule.h \
			CBKModule.h \
			LKAModule.h \
			ADSModule.h \
			STUFFModule.h \
			ASN/ASNModule.h \
			RS422Module.h \
			MSModule.h \
			PSModule.h \
			OMNIBUSModule.h \
			OMNIBUSModuleDevice.h \
			OKReader.h \
			qtservice/qtservice.h \
			qtservice/qtservice_p.h \
			omnibus/omnibus.h \
			omnibus/OMNI_abonent.h \
			omnibus/OMNI_controller.h \
			omnibus/OMNI_monitor.h  \
			kpi/general.h \
			kpi/mkpa.h \
			table.h \
			kiak_table.h \
			RMinit.h \
			etalons_reader.h \
			MKPRMModule.h \
			KPRMModule.h \
			MBKOIModule.h \
			Settings.h \ 
			RRC101Module.h \
			serial_port/sport.h \
			RBStdModule.h

RC_FILE  = comapp.rc


LIBS += -L"$$(BOOST_HOME)/stage/lib"
LIBS += -L"$$(VISA_HOME)/LIB/MSC"
LIBS += -L"$$(OMNIBUS_HOME)/LIB"

LIBS += -lunkp50_32
LIBS += -lunmosc5_32
LIBS += -lunfoi_32
LIBS += -lunvvk4
LIBS += -lunis4
LIBS += -lunols_32
LIBS += -lunmbase_32
LIBS += -lunmds32_32
LIBS += -lunmn8i_32
LIBS += -lunmn3i_32
LIBS += -lunmfsk24_32
LIBS += -lVtvm6068_32
LIBS += -lunrfsw_32
LIBS += -lunads128_32
LIBS += -lunms_32
LIBS += -lBTICARD
LIBS += -lBTI1553
LIBS += -lVISA32
LIBS += -lWinmm
LIBS += -lunmkprm_32
LIBS += -lunmbkoi_32
LIBS += -lunrbstd_32
LIBS += -lCBK/CBKBuild/cbk_pko
LIBS += -lCBK/CBKBuild/CBKFlash
DEFINES += LOKI_CLASS_LEVEL_THREADING
DEFINES += BOOST_ALL_NO_LIB
DEFINES += _CRT_SECURE_NO_WARNINGS
DEFINES += __WIN32__