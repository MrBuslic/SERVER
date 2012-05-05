#include "main_test.h"
void OmnibusTest::f1_test()
{	
	try
	{
		OMNIBUS_INTERFACE omnibus(CARD_1, CORE_1);
		OMNI_Controller* omni_bc = omnibus.addController(CHANNEL_1);
		OMNI_Abonent* omni_ab = omnibus.addAbonent(CHANNEL_1,1);

		save_listener* tmp_listener = new save_listener;
	QVERIFY(tmp_listener->buff.count() == 1);

		omni_ab->add_listener(4, tmp_listener);
	QVERIFY(tmp_listener->buff.first().word_count == 3);

		omni_bc->send_data(1, 4, 3, words_to_send);
		
		omni_ab->read_data(4);
	for (int i=0;i<3;i++)
		QVERIFY(tmp_listener->buff.first().words[i] == words_to_send[i]);

		QVERIFY(tmp_listener->buff.count() == 1);

		QVERIFY(tmp_listener->buff.first().word_count == 3);

		for (int i=0;i<3;i++)
			QVERIFY(tmp_listener->buff.first().words[i] == words_to_send[i]);
		
	}
	catch(std::exception& err)
	{
		printf(err.what());
	}

}

void OmnibusTest::f2_test()

{
	try
	{
		OMNIBUS_INTERFACE omnibus(CARD_1, CORE_1);
		OMNI_Controller* omni_bc = omnibus.addController(CHANNEL_1);
		OMNI_Abonent* omni_ab = omnibus.addAbonent(CHANNEL_1,1);
/*
	OMNIBUS_INTERFACE omnibus;
	int corenum = 0;
	omnibus.init_device(1, &corenum);
	
	omnibus.config_bc();
	omnibus.config_rt(1);

		unsigned short words_to_send[3];
		for (int i=0;i<3;i++)
			words_to_send[i] = 2*i+3;
	unsigned short words_to_send[3];
	for (int i=0;i<3;i++)
		words_to_send[i] = 2*i+3;
	omnibus.f2_prepare_data(1, 1, 3, words_to_send); 

		omni_ab->send_data_async(4, 3, words_to_send);
		
		unsigned short words_received[3];
	omnibus.start_cores();

		omni_bc->query_data(1, 4, 3, words_received);
	unsigned short words_received[3];

		for (int i=0;i<3;i++)
			QVERIFY(words_received[i] == words_to_send[i]);
		
	}
	catch(std::exception& err)
	{
		printf(err.what());
	}
	omnibus.f2_query_data(1, 1, 3, words_received);

	for (int i=0;i<3;i++)
		QVERIFY(words_received[i] == words_to_send[i]);

	omnibus.card_close();
	*/
}

void OmnibusTest::monitor_test()
{
	try
	{
		OMNIBUS_INTERFACE omnibus(CARD_1, CORE_1);
		OMNI_Controller* omni_bc = omnibus.addController(CHANNEL_1);
		OMNI_Abonent* omni_ab = omnibus.addAbonent(CHANNEL_1,1);
	/*
	OMNIBUS_INTERFACE omnibus;
	int corenum = 0;
	omnibus.init_device(1, &corenum);
	
	omnibus.config_bc();
	omnibus.config_rt(1);

	OMNIBUS_INTERFACE omnibus_mon;
	int corenum3 = 1;
	omnibus_mon.init_device(1, &corenum3);
	omnibus_mon.config_mon();

		OMNIBUS_INTERFACE omnibus_mon(CARD_1, CORE_2);
		OMNI_Monitor* omni_mon = omnibus_mon.addMonitor(CHANNEL_1);
	save_listener* tmp_listener = new save_listener;
	std::vector<std::pair<int,Listener*> > tmp_vector;
	tmp_vector.push_back(std::pair<int, Listener*>(4, tmp_listener));
	omnibus.listen_subaddress(1, tmp_vector);
	omnibus.start_cores();
	omnibus_mon.start_cores();
	unsigned short words_to_send[3];
	for (int i=0;i<3;i++)
		words_to_send[i] = 2*i+3;
	omnibus.controller_send(1, 4, 3, words_to_send); 
	
	omnibus.read_lists();
	QStringList tmp_str = omnibus_mon.read_monitor();

		unsigned short words_to_send[3];
		for (int i=0;i<3;i++)
			words_to_send[i] = 2*i+3;
	QVERIFY(tmp_str.count() == 1);

		save_listener* tmp_listener = new save_listener;
	QString etalon_str = tr("передача на терминал с адресом 1 подадресом 4  3сл.");
	QVERIFY(tmp_str[0].contains(etalon_str));

		omni_ab->add_listener(4, tmp_listener);
	omnibus.card_close();
	omnibus_mon.card_close();
	*/
}

		omni_bc->send_data(1, 4, 3, words_to_send);
		
		omni_ab->read_data(4);

		std::list<std::string> tmp_list;
		omni_mon->read_monitor(tmp_list);

		QVERIFY(tmp_list.size() == 1);
	}
	catch(std::exception& err)
	{
		printf(err.what());
	}

}
void OmnibusTest::cbk_imit()
void OmnibusTest::default_abonent()
{
	try
	{
		OMNIBUS_INTERFACE omnibus(CARD_1, CORE_2);
		OMNI_Controller* omni_bc = omnibus.addController(CHANNEL_1);

		unsigned short* words = new unsigned short[2];
		if(omni_bc->query_data(1, 1, 2, words))
			printf("%04XH %04XH\n", words[0], words[1]);
		else
			printf("no responce\n");

		unsigned short* words2 = new unsigned short[2];
		if(omni_bc->query_data(1, 2, 2, words2))
			printf("%04XH %04XH\n", words2[0], words2[1]);
		else
			printf("no responce\n");

		omni_bc->send_data(1, 4, 2, words);
		omni_bc->send_data(1, 5, 2, words2);
//		omni_bc->send_data(1, 4, 2, words);


	}
	catch(std::exception& err)
	{
		printf(err.what());
	}
}


QTEST_MAIN(OmnibusTest)
