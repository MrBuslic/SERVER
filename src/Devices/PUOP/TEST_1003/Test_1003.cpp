#include "Test_1003.h"

extern "C"
{
	#include "test1003.h"
};

#include "Settings.h"

#include <QTextCodec>
#include <QTime>
#include <QDate>
#include <QApplication>
#include <QTextCodec>

// Callback processing
/*!
 * \brief
 * Класс, обеспечивающий обработку сообщений ТЕСТ1003.
 * 
 */
class T1003_CbProxy
{
public:
	typedef boost::shared_ptr<T1003_CbProxy> Ptr;
	T1003_CbProxy(TEST1003ModuleDevice* pParent) : parent(pParent) {} ;
	/*!
	 * \brief
	 * Прокси-метод, передающий объекту-владельцу сообщение о новом состоянии.
	 * 
	 * \param state
	 * Код состояния.
	 * 
	 * \param message
	 * Указатель на тело сообщения.
	 * 
	 * \param procent
	 * Процент выполнения задачи.
	 * 
	 */
	void SubmitState(unsigned int state, char* message, float procent)
	{
		parent->RegisterStateUpdate(state, message, procent);
	}
protected:
	TEST1003ModuleDevice* parent;
};

/*!
 * \brief
 * Функция-коллбэк для обработки сообщений драйвера ТЕСТ1003.
 * 
 * \param gTCPConnectionHandle
 * Хэндл соединения, для которого пришло сообщение.
 * 
 * \param use_data
 * Указатель на объект класса T1003_CbProxy
 * 
 * \param state
 * Код состояния.
 * 
 * \param message
 * Указатель на тело сообщения.
 * 
 * \param procent
 * Процент выполнения задачи.
 * 
 * \returns
 * 0
 * 
 */
static int __stdcall T1003CbProc(int gTCPConnectionHandle, void* use_data, 
	unsigned int state, char* message, float procent)
{
	T1003_CbProxy* proxy = static_cast<T1003_CbProxy*>(use_data);
	proxy->SubmitState(state, message, procent);
	return 0;
}

/*!
 * \brief
 * Приёмник асинхронных сообщений от ТЕСТ1003.
 * 
 * \param state
 * Код состояния.
 * 
 * \param message
 * Указатель на тело сообщения.
 * 
 * \param procent
 * Процент выполнения задачи.
 * 
 * Выдаёт полученные сообщения в журнал. 
 * Сохраняет повторяющиеся сообщения в буфере и выдаёт их число при превышении 
 * maxRepeatedMsgCount. При получении сообщения с кодом ошибки сохраняет его.
 * Выставляет флаг окончания операции при получении сообщения о готовности или 
 * проценте выполнения задачи болееп 99.5%.
 */
void TEST1003ModuleDevice::RegisterStateUpdate(unsigned int state, char* message, float procent)
{
	//states.push_back(ExecState(state, message, procent)); // FIXME?
	static QTextCodec* codec = QTextCodec::codecForName("CP1251");
	QString msg = codec->toUnicode(message);
	if (msg.compare(lastMessage)) 
	{
		SSignalClass::Instance().toLog(QString("%1% : %2").arg(procent).arg(msg),
			ClientMessage::msgDebugLogging);
		lastMessage = msg;
	}
	else
	{
		if (++repeatedMsgCount > maxRepeatedMsgCount)
		{
			repeatedMsgCount = 0;
			SSignalClass::Instance().toLog(QString("(%1%) Сообщение %2 повторилось %3 раз.")\
				.arg(procent).arg(msg).arg(maxRepeatedMsgCount),
				ClientMessage::msgDebugLogging);
		}
	}

	if ((state == T1003_Error) || (state == T1003_NotReady))
		lastError = ExecState::Ptr(new ExecState(state, message, procent));
	percentComplete = procent;
	if ((state == T1003_Ready) || (state == T1003_LocalControl) || (procent > 99.5))
		ready = true;
}

/*!
 * \brief
 * Конструктор модуля взаимодействия с ТЕСТ1003.
 * 
 * \param addr
 * IP адрес и порт ТЕСТ1003, в форме 192.168.0.1:12345.
 * 
 */
TEST1003ModuleDevice::TEST1003ModuleDevice(char* addr) : handler(0), repeatedMsgCount(0)
{
	QString temp = QString(addr);
	tcpPort = 59876;
	QStringList connData = temp.split(":");
	if (connData.length() > 2)
		throw TEST1003_Err("Ошибка в адресе ТЕСТ-1003", 0);
	if (connData.length() == 2)
		tcpPort = connData[1].toUInt();
	tcpAddr = connData[0];

	Initialize();
}

TEST1003ModuleDevice::~TEST1003ModuleDevice()
{
	Deinitialize();
}

void TEST1003ModuleDevice::init()
{
	Initialize();
}

void TEST1003ModuleDevice::deinit()
{
	Deinitialize();
}
/*!
 * \brief
 * Форматирование сообщения об ошибке и дополнение его информацией от драйвера.
 * 
 * \param msg
 * Текст сообщения
 * 
 * \param err_code
 * Код ошибки драйвера
 * 
 * \throws TEST1003_Err
 * 
 */
void TEST1003ModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size] = {0};
	test1003_error_message(handler, err_code, tmp);
	static QTextCodec* codec = QTextCodec::codecForName("CP1251");
	throw TEST1003_Err((boost::format(msg) 
		% err_code 
		% codec->toUnicode(tmp).toLocal8Bit().data()).str().c_str()
		, err_code);
}

/*!
 * \brief
 * Синхронный запуск самотестирования
 * 
 * \param err_msg
 * Сообщение с результатом тестирования
 * 
 * \returns
 * True при успешном прохождении тестов, иначе False
 * 
 */
bool TEST1003ModuleDevice::SelfTest(QString& err_msg)
{
	lastError.reset();
	ready = false;

	if (int err = test1003_run_selftest(handler))
		format_message("Ошибка запуска самотестирования ТЕСТ-1003 %i (%s)", err);
	while (!lastError.get() && !ready)
	{
		Sleep(500);
		QApplication::processEvents();

		// workaround
		auto state = QueryExecutionState();
		switch (state.state)
		{
		case T1003_Running:
		case T1003_RunningSelfTest:
			continue;
		case T1003_Ready: 
			err_msg = "Самотестирование ТЕСТ1003 завершено успешно.";
			return true;
		case T1003_Error: 
			err_msg = QString("Самотестирование ТЕСТ1003 неуспешно: %1").arg(state.message);
			return false;
		default:
			continue;
		};
	};
	return true;
}

/*!
 * \brief
 * Установка соединения с ТЕСТ1003.
 * 
 */
bool TEST1003ModuleDevice::Initialize()
{
	if (int err = test1003_open(tcpAddr.toLocal8Bit().data(), tcpPort, &handler))
		format_message("Ошибка установки соединения с ТЕСТ-1003 %i (%s)", err);

	pProxy = T1003_CbProxy::Ptr(new T1003_CbProxy(this));
	if (int err = test1003_set_callback(
			handler,
			static_cast<void*>(&T1003CbProc),
			pProxy.get()))
		format_message("Ошибка установки обработчика событий ТЕСТ-1003 %i (%s)", err);

	return true;
}

/*!
 * \brief
 * Завершение соединения с ТЕСТ1003.
 * 
 */
bool TEST1003ModuleDevice::Deinitialize()
{
	if (int err = test1003_close(handler))
		format_message("Ошибка закрытия соединения с ТЕСТ-1003 %i (%s)", err);
	pProxy.reset();
	return true;
}

/*!
 * \brief
 * Опрос текущего состояния ТЕСТ1003.
 * 
 * \returns
 * Структуру ExecState с описанием текущего состояния.
 * 
*/
TEST1003ModuleDevice::ExecState TEST1003ModuleDevice::QueryExecutionState()
{
	ExecState ret;
	char tmp[25600];
	memset(tmp, 0, 25600);

	if (int err = test1003_state_Q(handler, 
			reinterpret_cast<unsigned int*>(&ret.state),
			tmp,
			&ret.progress
			))
		format_message("Ошибка запроса состояния ТЕСТ-1003 %i (%s)", err);
	ret.message = QString(tmp);
	return ret;
}

/*!
 * \brief
 * Установка текущего времени на ТЕСТ1003.
 * 
 */
void TEST1003ModuleDevice::SetTime()
{
	QString currTime = QTime::currentTime().toString("hh:mm:ss");
	//QString currDate = QDate::currentDate().toString("dd-MM-yyyy");
	// HACKHACKHACK: FIXME: hedger - не соответствует руководству, но работает
	QString currDate = QDate::currentDate().toString("MM-dd-yyyy");
	if (int err = test1003_set_time(handler,
																	currDate.toLocal8Bit().data(),
																	currTime.toLocal8Bit().data()))
			format_message("Ошибка установки времени в ТЕСТ-1003 %i (%s)", err);
}

/*!
 * \brief
 * Загрузка программы в ТЕСТ1003.
 * 
 * \param id
 * Идентификатор слота программы.
 * 
 * \param code
 * Код программы.
 * 
 */
void TEST1003ModuleDevice::SetProgram(int id, QString code)
{
	if ((id > 8) || (id < 1))
		throw TEST1003_Err("Неверный идентификатор программы", 0);
	if (int err = test1003_set_programm(handler, id, code.length(), code.toLocal8Bit().data()))
		format_message("Ошибка загрузки программы в ТЕСТ-1003 %i (%s)", err);
}

/*!
 * \brief
 * Запуск программы в ТЕСТ1003.
 * 
 * \param id
 * Идентификатор слота программы.
 * 
 * \param cycleCount
 * Число циклов исполнения.
 * 
 */
bool TEST1003ModuleDevice::RunProgram(int id, int cycleCount)
{
	if ((id > 8) || (id < 1))
		throw TEST1003_Err("Неверный идентификатор программы", 0);
	if ((cycleCount > 100) || (cycleCount < 0))
		throw TEST1003_Err("Неверное число циклов исполнения программы", 0);

	lastError.reset();
	ready = false;

	if (int err = test1003_run_programm(handler, id, cycleCount))
		format_message("Ошибка запуска программы в ТЕСТ-1003 %i (%s)", err);

	return true;
}

/*!
 * \brief
 * Остановка текущего процесса в ТЕСТ1003.
 * 
 */
void TEST1003ModuleDevice::Stop()
{
	if (int err = test1003_stop(handler))
		format_message("Ошибка остановки процесса в ТЕСТ-1003 %i (%s)", err);
}

/*!
 * \brief
 * Сброс ТЕСТ1003.
 * 
 */
void TEST1003ModuleDevice::Reset()
{
	if (int err = test1003_reset(handler))
		format_message("Ошибка сброса ТЕСТ-1003 %i (%s)", err);

	lastError.reset();
	ready = false;
}

bool TEST1003Module::selfTest(const QString& device)
{
	bool test_res = false;
	try
	{
		test_res = (**this)->SelfTest(err_msg);
		if (test_res)
			err_msg = "ТЕСТ-1003 протестирован успешно";
	}
	catch(std::exception& err)
	{
		err_msg = QString(err.what());
	}
	return test_res;
}

void TEST1003Module::RenewDevices()
{
	#ifdef SECOND_SERVER
	try
	{
		AddDevice<TEST1003ModuleDevice>("ТЕСТ-1003", 
			SettingsManager("Cometa", "СПО МКПА для БКУПИ").
				GetString("t1003_addr", "192.168.1.123:59876").toLocal8Bit().data());
	}
	catch (std::exception& err)
	{
		SErrorLog::Instance().writeln(QString(err.what()));
	}
	#endif
}