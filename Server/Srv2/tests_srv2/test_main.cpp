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

QAXFACTORY_BEGIN("{6A87DB25-4A74-4F61-9CAE-A2127178A373}", "{6EB4D387-B6F2-4697-AF22-6D38C0B96D37}")
	QAXCLASS(MApplication)
	QAXSERVICE
QAXFACTORY_END()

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

#include <algorithm>
#include "OmniBus_interface.hpp"

OmniDriver_interface* omni;// = new OmniDriver_mock();

class FRAMEModule_mock : public FRAMEModule
{
public:
	MOCK_METHOD0(is_running, bool());
};

class MAplication_test : public MApplication
{
public:
	int run_ZADAT_IMIT_INF_CBK_impl(QVariantList IMYA1)
	{
		return ZADAT_IMIT_INF_CBK_impl(IMYA1);
	}
};

/*
 * Название теста
 * Назначение
 * Входные данные
 * Ожидания
 */
TEST(first, try_test)
{
	MAplication_test app;
	FRAMEModule_mock* frm = app.addModule<FRAMEModule_mock>(false);
	
	EXPECT_CALL(*frm, is_running()).WillOnce(Return(true));
	EXPECT_THROW(app.run_ZADAT_IMIT_INF_CBK_impl(QVariantList() << 0 << 1 << 2), std::invalid_argument);
}

int main(int argc, char** argv)
{
  ::testing::InitGoogleMock(&argc, argv);
  return RUN_ALL_TESTS();
}