#include "CBK_Tests.h"
#include "MemMapProto.h"
#include <vector>
#include <regex>
#include <string>
#include <fstream>
#include <qtextcodec>
#include <qprocess>
#include <qapplication>
#include <qfileinfo>

//#include "CBKModule.h"

class ConfigUpdater
{
public:
	void ProcessTemplate(const std::string& tmplName, const std::string& outName);
	void SetVariable(const std::string& key, const std::string& value);

private:
	std::regex BuildREForVariable(const std::string& varname);

	typedef std::pair<std::regex, std::string> ReplacementData;
	typedef std::vector<ReplacementData> Configuration;

	Configuration m_vars;
};

//////////////////////////////////////////////////////////////////////////

std::regex ConfigUpdater::BuildREForVariable(const std::string& varname)
{
	return std::regex(std::string("^(") + varname + "\\s*=\\s*)([^;]+)(;.*)$");
}

void ConfigUpdater::SetVariable(const std::string& key, const std::string& value)
{
	m_vars.push_back(ReplacementData(BuildREForVariable(key), std::string("$1 ") + value + std::string("$3")));  // $13$3
}

void ConfigUpdater::ProcessTemplate(const std::string& tmplName, const std::string& outName)
{
	std::fstream ifs, ofs;
	std::string buf;
	
	ifs.open(tmplName, std::ios::in);
	ofs.open(outName, std::ios::out);
	
	while (std::getline(ifs, buf))
	{
		bool matched = false;
		std::for_each(m_vars.begin(), m_vars.end(), [&](const ReplacementData& repData)
		{
			if (!matched && (matched = std::regex_match(buf, std::get<0>(repData))))
				ofs << std::regex_replace(buf, std::get<0>(repData), std::get<1>(repData)) << std::endl;
		});
		if (!matched)
			ofs << buf << std::endl;
	}

	ifs.close();
	ofs.close();
}

//////////////////////////////////////////////////////////////////////////

MemShareClass::MemShareClass(MemShareClass::pfnLogger p_Logger) : pLogger(p_Logger)
{
	InitStates();
}

/*!
 * \brief
 * Обработчик установки соединения
 * 
 * \param server
 * Указатель на объект соединения с отладчиком.
 * 
 * \returns
 * Код нового состояния сервера.
 * 
 * Выполняется отправка текущей конфигурации крейта, относящейся к ЦБК, отладчику.
 * 
 */
MemShareClass::servstate MemShareClass::cbConnecting(MemMapServer* server)
{
	if (server->RxMsg()->bStart)
	{
		pLogger("Установка нового соединения.");
		server->TxMsg()->Clear();
		server->TxMsg()->bStart = true;
		memcpy(server->TxMsg()->data, &pko_addr, 4);
		memcpy(server->TxMsg()->data+4, &foi_addr, 4);
		memcpy(server->TxMsg()->data+8, &mfsk_addr, 4);
		memcpy(server->TxMsg()->data+0xc, &mfsk_z_addr, 4);
		memcpy(server->TxMsg()->data+0x10, &mds_addr, 4);
		server->PostData();
		return eHandshake;
	}
	return eError;
}

/*!
 * \brief
 * Обработчик этапа авторизации
 * 
 * \param server
 * Указатель на объект соединения с отладчиком.
 * 
 * \returns
 * Код нового состояния сервера.
 */
MemShareClass::servstate MemShareClass::cbHandshake(MemMapServer* server)
{
	if (server->RxMsg()->bSuccess)
	{
		pLogger("Соединение успешно.");
		return eRead;
	}
	return eError;
}

/*!
 * \brief
 * Обработчик операции чтения
 * 
 * \param server
 * Указатель на объект соединения с отладчиком.
 * 
 * \returns
 * Код нового состояния сервера.
 */
MemShareClass::servstate MemShareClass::cbRead(MemMapServer* server)
{
	if (server->RxMsg()->bFinal)
	{
		testSucceeded = server->RxMsg()->bSuccess;
		pLogger(QString("Вывод: %1\nУспех: %2\nЗакрытие соединения...").arg(QString(server->RxMsg()->data)).arg(server->RxMsg()->bSuccess));
		return eFin;
	}
	else
	{
		static QTextCodec* codec = QTextCodec::codecForName("CP1251");
		//SCBKModule::Instance().testEmit(QString("%1\n").arg(codec->toUnicode(server->RxMsg()->data)));
		pLogger(codec->toUnicode(server->RxMsg()->data));
	}
	return eRead;
}

/*!
 * \brief
 * Инициализация внутренних состояний
 * 
 */
void MemShareClass::InitStates()
{
	states[eConnecting] = &MemShareClass::cbConnecting;
	states[eHandshake]  = &MemShareClass::cbHandshake;
	states[eRead]		= &MemShareClass::cbRead;
}

/*!
 * \brief
 * Запуск тестирования ЦБК
 * 
 * \param testName
 * Путь до скрипта тестирования.
 * 
 * \returns
 * Результат тестирования.
 * 
 */
bool MemShareClass::RunTests(const QString& testName)
{
	QFileInfo info("S:\\Install_CBK.bat");
	if (!info.exists())
	{
		if (system("subst S: D:\\SM") != 0)
			throw std::exception(QString("Не удалось смонтировать диск S: (%1)").arg(GetLastError()).toLocal8Bit(), -1);
	};

	testSucceeded = false;
	MemMapServer server;
	server.Init();
	server.TxMsg()->Clear();
	server.TxMsg()->SetMessage("Testing...\nLine2");
	servstate state = eConnecting;

	QProcess proc;
	proc.setWorkingDirectory(QCoreApplication::applicationDirPath());
	proc.start(testName);
	
	if(!proc.waitForStarted(3000))
		throw std::exception(QString("Не удалось запустить '%1'.").arg(testName).toLocal8Bit(), -1);

	int nTries = 0;
	const int MAX_TRIES = 5;
	while (state != eFin)
	{
		if (!server.GetData(5000))
		{
			//if (state == eConnecting) //connection timeout processing
			{
				if (++nTries == MAX_TRIES)
					throw std::exception("Разрыв соединения", -1);
			}
			continue;
		}

		if (server.RxMsg()->m_code == DBG_KEEPALIVE)
			continue;

		statecb func = states[state];
		state = (this->*func)(&server);
		
		if (state == eError)
			throw std::exception("Ошибка протокола. Выход.", -1);
	}
	
	return testSucceeded;
}