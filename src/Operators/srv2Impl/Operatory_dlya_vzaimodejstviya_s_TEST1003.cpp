#include "application.h"
#include <QFileInfo>
//int MApplication::SVYAZ_TEST1003_impl(){return NOT_IMPLEMENTED;}
//int MApplication::VKLYUCHIT_TEST1003_impl(){return NOT_IMPLEMENTED;}

int MApplication::VREMYA_TEST1003_impl()
{
	TEST1003Module& mod = getModuleReference<TEST1003Module>();
	(*mod)->SetTime();
	return SUCCESS;
}

int MApplication::SAMOKONTROL_TEST1003_impl()
{
	TEST1003Module& mod = getModuleReference<TEST1003Module>();
	QString tmp;
	if (!(*mod)->SelfTest(tmp))
		LOG_AND_RETURN(tmp, LOGIC_ERROR);
	return SUCCESS;
}

int MApplication::SBROS_TEST1003_impl()
{
	TEST1003Module& mod = getModuleReference<TEST1003Module>();
	(*mod)->Reset();
	return SUCCESS;
}

int MApplication::PROGRAMMA_TEST1003_impl(int N, QString IMYA)
{
	QString app_dir = QCoreApplication::applicationDirPath();
	QString fullPath = app_dir + "/TEST1003/" + IMYA;
	if (!QFileInfo(fullPath).exists())
		LOG_AND_RETURN(QString("Файл с программой не найден по пути %1").arg(fullPath), LOGIC_ERROR);

	QFile prog(fullPath);
	if(!prog.open(QIODevice::ReadOnly | QIODevice::Text))
		LOG_AND_RETURN("Ошибка открытия файла программы", LOGIC_ERROR);

	auto code = prog.readAll();
	prog.close();

	TEST1003Module& mod = getModuleReference<TEST1003Module>();
	(*mod)->SetProgram(N, code);
	return SUCCESS;
}

int MApplication::PUSK_TEST1003_impl(int NOMER, int CIKL)
{
	TEST1003Module& mod = getModuleReference<TEST1003Module>();
	(*mod)->RunProgram(NOMER, CIKL);
	return SUCCESS;
}

int MApplication::STOP_TEST1003_impl()
{
	TEST1003Module& mod = getModuleReference<TEST1003Module>();
	(*mod)->Stop();
	return SUCCESS;
}

int MApplication::ZAPROS_TEST1003_impl()
{
	TEST1003Module& mod = getModuleReference<TEST1003Module>();
	auto lastErrState = (*mod)->GetLastErrorState();
	if (lastErrState.get())
	{
		if (lastErrState->state == TEST1003ModuleDevice::T1003_Error)
		{
			toProtocol(lastErrState->message);
			LOG_AND_RETURN("Аварийное состояние ТЕСТ1003. Работа невозможна", LOGIC_ERROR);
		}
	}
	auto state = (*mod)->QueryExecutionState();
	if ((state.state == TEST1003ModuleDevice::T1003_Error) && (state.message.isEmpty()))
		LOG_AND_RETURN("Аварийное состояние ТЕСТ1003. Работа невозможна", DRIVER_ERROR);

	toProtocol(QString("Состояние ТЕСТ1003: процент выполнения %1, сообщение '%2'")
		.arg(state.progress).arg(state.message));

	if ((fabs((*mod)->getJobProgress() - 100) < 1) || ((*mod)->isReady()))
		LOG_AND_RETURN("Предыдущая программа выполнена успешно", SUCCESS);

	return (state.state == TEST1003ModuleDevice::T1003_Ready) ? SUCCESS : LOGIC_ERROR;
}

