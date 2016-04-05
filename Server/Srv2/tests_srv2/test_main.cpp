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

#include <locale>
#include <algorithm>
#include "OmniBus_interface.hpp"
#include "mock\FRAMEModule_mock.hpp"
#include "mock\STUFFModule_mock.hpp"
#include "mock\MAplication_test.hpp"
#include "mock\ADSModule_mock.hpp"
#include "mock\ADSModuleDevice_mock.hpp"
#include "mock\MN8Module_mock.hpp"
#include "mock\MN8ModuleDevice_mock.hpp"
#include "Tests\ZADAT_IMIT_INF_CBK.hpp"
#include "Tests\ZADAT_IMIT_SP.hpp"
#include "Tests\ZADAT_IMIT_KVIT.hpp"
#include "Tests\ZADAT_IMIT_SCHBI.hpp"
#include "Tests\KONTROL_AI_ADS.hpp"
#include "Tests\KONTROL_AI_LINIYA.hpp"

OmniDriver_interface* omni;// = new OmniDriver_mock();

int main(int argc, char** argv)
{
	std::locale::global(std::locale(""));

  ::testing::InitGoogleMock(&argc, argv);
  return RUN_ALL_TESTS();
}