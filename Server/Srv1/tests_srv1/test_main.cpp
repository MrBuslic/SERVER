#include "application.h"
#include "QtService/qtservice.h"
#define QAXSERVICE \
	}\
	bool isService() const\
	{\
		return true;\


class ComService : public QtService<QApplication>
{
public:

#ifndef SECOND_SERVER
    ComService(int argc, char **argv)
	: QtService<QApplication>(argc, argv, "QCOMServer")
    {
        setServiceDescription("First server");
        setServiceFlags(NeedsStopOnShutdown);
    }
#else
    ComService(int argc, char **argv)
	: QtService<QApplication>(argc, argv, "QCOMServer2")
    {
        setServiceDescription("Second server");
        setServiceFlags(NeedsStopOnShutdown);
    }

#endif

protected:
    void start()
    {
		QAxFactory::startServer();
    }
	void stop()
	{
		QAxFactory::stopServer();
	}
};

#ifndef SECOND_SERVER
QAXFACTORY_BEGIN("{edd3e836-f537-4c6f-be7d-6014c155cc7a}", "{b7da3de8-83bb-4bbe-9ab7-99a05819e201}")
#else
QAXFACTORY_BEGIN("{6A87DB25-4A74-4F61-9CAE-A2127178A373}", "{6EB4D387-B6F2-4697-AF22-6D38C0B96D37}")
#endif //SECOND_SERVER
	QAXCLASS(MApplication)
	QAXSERVICE
QAXFACTORY_END()

#include "OmniBus_interface.hpp"
#include "mocks\OmnibusModule_mock.hpp"
#include "IRQListener.hpp"

#include <gtest/gtest.h>
#include <gmock/gmock.h>

using ::testing::AtLeast;
using ::testing::_;
using ::testing::SetArrayArgument;
using ::testing::SetArgPointee;
using ::testing::Return;
using ::testing::ElementsAreArray;
using ::testing::Sequence;
using ::testing::ElementsAre;
using ::testing::Args;
using ::testing::Eq;
using ::testing::WithArgs;
using ::testing::InSequence;

class OmniDriver_mock : public OmniDriver_interface
{
public:
	MOCK_METHOD4(ListMultiBlockRd, BOOL(LPUSHORT buf, LPINT blkcountptr, LISTADDR listaddr, HCORE handleval));
	MOCK_METHOD4(MsgDataWr, void(LPUSHORT buf,INT count,MSGADDR msgaddr,HCORE handleval));
};

OmniDriver_interface* omni;// = new OmniDriver_mock();

class FOI_Interface_mock : public FOI_Interface
{
public:
	MOCK_METHOD0(CBK_interupt, int());
};

class OmniModuleT : public OMNIBUSModule
{
public:
	OmniModuleT() : OMNIBUSModule()
	{
	}
};

#include <algorithm>

TEST(OmnibusModule, SendBigDataTest_1)
{
	omni = new OmniDriver_mock();

	FOI_Interface_mock foi;
	OmniModuleT test;
	
	MSGFIELDS1553 packet;
	
	packet.data[0] = 0x19;
	std::fill(packet.data + 1, packet.data + OMNIBUSModule::SUBADDR_DATA_SIZE, 0);
	packet.datacount = OMNIBUSModule::SUBADDR_DATA_SIZE;

	Sequence s1;

	unsigned short data[] = {10};
	unsigned short command[] = {0x12,2,0,0,0,0,0,0};
	command[7] = CalcCrc16(data,    2);
	command[6] = CalcCrc16(command, 6*2);

	//Ожидаемые для передачи данные
	EXPECT_CALL(*static_cast<OmniDriver_mock*>(omni), MsgDataWr(_, 1, _, _)).With(Args<0,1>(ElementsAreArray(data)));
	EXPECT_CALL(*static_cast<OmniDriver_mock*>(omni), MsgDataWr(_, 8, _, _)).With(Args<0,1>(ElementsAreArray(command)));

	//Задаем ответ от ТПО
	EXPECT_CALL(*static_cast<OmniDriver_mock*>(omni), ListMultiBlockRd(_,_,_,_)).
				WillRepeatedly(DoAll(SetArrayArgument<0>((USHORT*)&packet, (USHORT*)&packet + sizeof(MSGFIELDS1553)), SetArgPointee<1>(1), Return(true)));

	test.AddDevice<OMNIBUSModuleDevice>("МКО", "0");
	test.addDefaultAbonent(CHANNEL_2);
	test.setInterrupter(&foi);
	
	test.SendBigData(0x12, QVariantList() << 10, 3000);

	delete omni;
}

TEST(OmnibusModule, SendBigDataTest_2)
{
	omni = new OmniDriver_mock();

	FOI_Interface_mock foi;
	OmniModuleT test;
	
	MSGFIELDS1553 packet;
	
	packet.data[0] = 0x19;
	std::fill(packet.data + 1, packet.data + OMNIBUSModule::SUBADDR_DATA_SIZE, 0);
	packet.datacount = OMNIBUSModule::SUBADDR_DATA_SIZE;

	Sequence s1;

	unsigned short data[OMNIBUSModule::SUBADDR_DATA_SIZE] = {10};
	unsigned short command[] = {0x12,2,0,0,0,0,0,0};

	std::vector<unsigned short> v;
	std::generate_n(std::back_inserter(v), OMNIBUSModule::BIGDATA_BLOCK_SIZE * 2, []()->unsigned short{static unsigned short i = 0; return ++i;});

	//Задаем ответ от ТПО
	EXPECT_CALL(*static_cast<OmniDriver_mock*>(omni), ListMultiBlockRd(_,_,_,_)).
				WillRepeatedly(DoAll(SetArrayArgument<0>((USHORT*)&packet, (USHORT*)&packet + sizeof(MSGFIELDS1553)), SetArgPointee<1>(1), Return(true)));
	EXPECT_CALL(foi, CBK_interupt()).WillRepeatedly(Return(0));
	
	for(int j = 0; j < 2; ++j)
	{
		//Ожидаемые для передачи данные
		for(int i = 0; i < OMNIBUSModule::BIGDATA_SUBADDR_COUNT; ++i)
		{
			std::copy(v.begin() + i*OMNIBUSModule::SUBADDR_DATA_SIZE + j*OMNIBUSModule::BIGDATA_BLOCK_SIZE,
				v.begin() + (i+1)*OMNIBUSModule::SUBADDR_DATA_SIZE + j*OMNIBUSModule::BIGDATA_BLOCK_SIZE, data);
			command[1] = OMNIBUSModule::BIGDATA_BLOCK_SIZE;
			command[6] = CalcCrc16(command, 6*2);
			command[7] = CalcCrc16(&v.at(j*OMNIBUSModule::BIGDATA_BLOCK_SIZE),    2*OMNIBUSModule::BIGDATA_BLOCK_SIZE);

			EXPECT_CALL(*static_cast<OmniDriver_mock*>(omni), MsgDataWr(_, OMNIBUSModule::SUBADDR_DATA_SIZE, _, _)).With(Args<0,1>(ElementsAreArray(data))).InSequence(s1);
		}
		EXPECT_CALL(*static_cast<OmniDriver_mock*>(omni), MsgDataWr(_, 8, _, _)).With(Args<0,1>(ElementsAreArray(command))).InSequence(s1);
	}
	QVariantList vv;
	std::transform(v.begin(), v.end(), std::back_inserter(vv), [](unsigned short val){return QVariant(val);});

	test.AddDevice<OMNIBUSModuleDevice>("МКО", "0");
	test.addDefaultAbonent(CHANNEL_2);
	test.setInterrupter(&foi);

	test.SendBigData(0x12, vv, 3000);

	delete omni;
}

TEST(OmnibusModule, SendBigDataTest_3)
{
	omni = new OmniDriver_mock();

	FOI_Interface_mock foi;
	OmniModuleT test;
	
	MSGFIELDS1553 packet;
	
	packet.data[0] = 0x19;
	std::fill(packet.data + 1, packet.data + OMNIBUSModule::SUBADDR_DATA_SIZE, 0);
	packet.datacount = OMNIBUSModule::SUBADDR_DATA_SIZE;

	Sequence s1;

	unsigned short data[OMNIBUSModule::SUBADDR_DATA_SIZE] = {10};
	unsigned short command[] = {0x12,2,0,0,0,0,0,0};

	std::vector<unsigned short> v;
	std::generate_n(std::back_inserter(v), 641, []()->unsigned short{static unsigned short i = 0; return ++i;});

	//Задаем ответ от ТПО
	EXPECT_CALL(*static_cast<OmniDriver_mock*>(omni), ListMultiBlockRd(_,_,_,_)).
				WillRepeatedly(DoAll(SetArrayArgument<0>((USHORT*)&packet, (USHORT*)&packet + sizeof(MSGFIELDS1553)), SetArgPointee<1>(1), Return(true)));
	EXPECT_CALL(foi, CBK_interupt()).WillRepeatedly(Return(0));
	
	for(int j = 0; j < 2; ++j)
	{
		//Ожидаемые для передачи данные
		for(int i = 0; i < OMNIBUSModule::BIGDATA_SUBADDR_COUNT; ++i)
		{
			std::copy(v.begin() + i*OMNIBUSModule::SUBADDR_DATA_SIZE + j*OMNIBUSModule::BIGDATA_BLOCK_SIZE,
				v.begin() + (i+1)*OMNIBUSModule::SUBADDR_DATA_SIZE + j*OMNIBUSModule::BIGDATA_BLOCK_SIZE, data);
			command[1] = OMNIBUSModule::BIGDATA_BLOCK_SIZE;
			command[6] = CalcCrc16(command, 6*2);
			command[7] = CalcCrc16(&v.at(j*OMNIBUSModule::BIGDATA_BLOCK_SIZE),    2*OMNIBUSModule::BIGDATA_BLOCK_SIZE);

			EXPECT_CALL(*static_cast<OmniDriver_mock*>(omni), MsgDataWr(_, OMNIBUSModule::SUBADDR_DATA_SIZE, _, _)).With(Args<0,1>(ElementsAreArray(data))).InSequence(s1);
		}
		EXPECT_CALL(*static_cast<OmniDriver_mock*>(omni), MsgDataWr(_, 8, _, _)).With(Args<0,1>(ElementsAreArray(command))).InSequence(s1);
	}

	command[1] = 1;
	command[6] = CalcCrc16(command, 6*2);
	command[7] = CalcCrc16(&v.back(),    2*1);

	EXPECT_CALL(*static_cast<OmniDriver_mock*>(omni), MsgDataWr(_, 1, _, _)).With(Args<0,1>(ElementsAreArray(&v.back(),1))).InSequence(s1);
	EXPECT_CALL(*static_cast<OmniDriver_mock*>(omni), MsgDataWr(_, 8, _, _)).With(Args<0,1>(ElementsAreArray(command))).InSequence(s1);

	QVariantList vv;
	std::transform(v.begin(), v.end(), std::back_inserter(vv), [](unsigned short val){return QVariant(val);});

	test.AddDevice<OMNIBUSModuleDevice>("МКО", "0");
	test.addDefaultAbonent(CHANNEL_2);
	test.setInterrupter(&foi);

	test.SendBigData(0x12, vv, 3000);

	delete omni;
}


int main(int argc, char** argv)
{
  ::testing::InitGoogleMock(&argc, argv);
  return RUN_ALL_TESTS();
}