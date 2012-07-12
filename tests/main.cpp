#include <winsock2.h>
#include <windows.h>
#include <qtextcodec.h>
#include "TestCases.hpp"
#include "tests_mkprm.hpp"
#include "tests_vnekadr_inf.hpp"
#include "tests_power.hpp"

int main(int argc, char* argv[])
{
	QCoreApplication app(argc, argv);//Для получения пути к приложению

	int result = 0;
	MKPRMTester mkprm_tests;
	result |= QTest::qExec(&mkprm_tests, argc, argv);

	PowerTester power_tests;
	result |= QTest::qExec(&power_tests, argc, argv);

	VneKadrInfTester vki_tests;
	result |= QTest::qExec(&vki_tests, argc, argv);

	OKTester ok_tests;
	result |= QTest::qExec(&ok_tests, argc, argv);

	return result;
}