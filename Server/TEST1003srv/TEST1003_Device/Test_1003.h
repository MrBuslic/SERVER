#pragma once

#include "hwmodule.h"

/*!
* \brief
* Класс исключений, генерируемых модулем компаратора
* 
*/
class TEST1003_Err : public std::exception
{
public:
	/*!
	 * \brief
	 * Конструктор исключения
	 * 
	 * \param msg
	 * Описание возникшей ошибки
	 * 
	 * \param err_code
	 * Код ошибки, возвращённый драйвером
	 * 
	 */
	TEST1003_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

class T1003_CbProxy;

class TEST1003ModuleDevice : public HWDevice
{
	friend class T1003_CbProxy;
public:
	enum State
	{
		T1003_Ready = 0,
		T1003_NotReady,
		T1003_LocalControl,
		T1003_Error,
		T1003_Running,
		T1003_RunningSelfTest,
		T1003_Resetting
	};

	struct ExecState
	{
		typedef std::shared_ptr<ExecState> Ptr;
		friend class TEST1003ModuleDevice;

		State   state;
		QString message;
		float   progress;
	protected:
		ExecState() : state(T1003_NotReady), message(""), progress(-1) {};
		ExecState(unsigned int _state, char* _message, float _procent)
			: state(static_cast<State>(state)), message(_message), progress(_procent)
		{ };
	};

	TEST1003ModuleDevice(char* addr); //const QString& addr
	~TEST1003ModuleDevice();

	/**
	 *  \brief Выдача сообщения об ошибке
	 *  
	 *  Получение текстового сообщения об ошибке по коду ошибки err_code и присоединение его
	 * к исходному сообщению msg
	 *  
	 *  \param msg - исходное сообщение
	 *  \param err_code - код ошибки
	 */
	void format_message(const char* msg, int err_code);

	bool SelfTest(QString& err_msg);
	bool Initialize();
	bool Deinitialize();
	void init();
	void deinit();
	void SetTime();
	void SetProgram(int id, QString code);

	bool RunProgram(int id, int cycleCount);
	ExecState QueryExecutionState(State allowedState = T1003_Ready);
	void Stop();
	void Reset();

	ExecState::Ptr GetLastErrorState() const { return lastError; } ;
	bool isReady() const { return ready; } ;
	float getJobProgress() const { return percentComplete ; };

protected:
	//QList<ExecState> states;
	boost::shared_ptr<T1003_CbProxy> pProxy;
	void RegisterStateUpdate(unsigned int state, char* message, float procent);

	int handler;

	// Состояние выполнения
	//bool errorOccured;
	//float errorPercent;
	QString lastMessage;
	int repeatedMsgCount;
	static const int maxRepeatedMsgCount = 30;

	ExecState::Ptr lastError;
	bool ready;
	float percentComplete;

	// Конфигурация
	QString tcpAddr;
	unsigned int tcpPort;
	static const int max_buf_size = 256;
};

class TEST1003Module : public Dereferencer<TEST1003ModuleDevice>
{
private:
	TEST1003Module()
	{
		RenewDevices();
	}
	
public:
	void RenewDevices();
	bool selfTest(const QString& device);
	static QString getNamePrefix()
	{
		return "TЕСТ-1003";
	}

	static TEST1003Module& Instance()
	{
		static TEST1003Module inst;
		return inst;
	}
	TEST1003Module(TEST1003Module const&) = delete;
	TEST1003Module& operator= (TEST1003Module const&) = delete;

};
