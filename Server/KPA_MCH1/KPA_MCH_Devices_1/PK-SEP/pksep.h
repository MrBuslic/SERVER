// pksep.h - заголовочный файл класса Pksep
//
// Объект класса Pksep используется для работы со стойкой ПК-СЭП.
// Обмен данными между МЧ КСУС и ПК-СЭП реализован с помощью текстовых сообщений.
// Команда - сообщение от МЧ КСУС в адрес ПК-СЭП;
// Донесение - сообщение от ПК-СЭП в адрес МЧ КСУС;
//
// Перечень команд МЧ КСУС:
// 1) Запрос состояния ПК-СЭП - "stat";
// 2) Команда включения/выключения питания ША1140 - "outp:stat <Boolean>";
// 3) Команда изменения настроек источника питания ПК-СЭП - ":chan1:volt <NR2>;curr <NR2>;prot:curr <Boolean>;prot:volt <NR2>",
// где <Boolean> и <NR2> - числа определенного формата в соответствии с командами управления источником питания ПК-СЭП.
//
// Единственное донесение ПК-СЭП:
// "Поле_0;Поле_1;Поле_2;Поле_3;Поле_4;Поле_5;Поле_6;Поле_7;Поле_8;Поле_9;Поле_10;Поле_11;Поле_12;Поле_13;Поле_14;Поле_15;",
// где значение поля в соответствии с его номером:
// 0. Состояние подключения источника питания (True/False);
// 1. Состояние подключения амперметра (True/False);
// 2. Состояние подключения вольтметра (True/False);
// 3. Состояние подключения блока управления термодатчиков (True/False);
// 4. Статут подачи питания (0/1);
// 5. Текущий ток источника питания (99,9);
// 6. Текущее напряжение источника питания (99,9);
// 7. Значение установленного напряжения источника питания (99,9);
// 8. Значение установленного тока источника питания (99,9);
// 9. Значение перенапряжения источника питания (99,9);
// 10. Значение защиты по току источника питания (0/1);
// 11. Текущий ток амперметра (99,99);
// 12. Текущее напряжение вольтметра (99,99);
// 13. Температура 1 датчика (99,9);
// 14. Температура 2 датчика (99,9);
// 15. Температура 3 датчика (99,9);
//
// Обмен сообщениями (начинается сразу после подключения):
// 1) МЧ КСУС посылает команду ПК-СЭП (sendMesssage());
// 2) Прием и обработка донесения ПК-СЭП (readReport());
// 3) Проверка того, прошла ли 1с (время обновления параметров состояния ПК-СЭП) с момента отправки предыдущей команды, если нет - простой;
// 4) Пункт 1 и т.д.
//
// Команду, которую посылает МЧ КСУС, определяется следующим образом:
// 1) По умолчанию всегда посылается запрос состояния ПК-СЭП;
// 2) Если перед отправкой сообщения были нажаты кнопки "Включить/Выключить питание" или "Изменить настройки", отправляется соответствующая команда.
//
// Обработка донесения ПК-СЭП:
// 1) Проверка подключения приборов:
// - processSupplyStatus();
// - processAmpermeterStatus();
// - processVoltmeterStatus();
// - processThermometerStatus();
//
// 2) Обновление индикаторов для всех подключенных приборов:
// - updateSupplyWidgets();
// - updateAmpermeterWidgets();
// - updateVoltmeterWidgets();
// - updateThermometerWidgets();
//
// 3) Проверка выполнения отправленных команд:
// - checkOnOffCommand();
// - checkConfigurationCommand();

#ifndef PKSEP_H_
#define PKSEP_H_

#include <ksusrack.h>
#include <QTextStream>
#include <QTimer>
//#include <application.h>

class Pksep : public KsusRack
{
	Q_OBJECT

public:
	Pksep(const QString &ip, quint16 port, QObject *parent = 0);
	virtual ~Pksep() {}
		
	QStringList get_new_state() const { return new_state_; }

	// Запускает таймер опроса состояния
	void Start_Ping_timer() { ping_timer_.start(); }
	// Останавливает таймер опроса состояния
	void Stop_Ping_timer() { ping_timer_.stop(); }

	const float get_sep_u() { return new_state_[12].toFloat(); }
	const float get_sep_i() { return new_state_[11].toFloat(); }
	const float get_sep_p() { return new_state_[12].toFloat()*new_state_[11].toFloat(); }

private:
	// Обрабатывает полученное донесение ПК-СЭП
	int processReport(KsusRackCommand::Ptr command);
	// Проверяет выполнение команды на включение/выключение питания
	int checkPowerCommand(bool status);
	
	// Список строк с текущей конфигурацией ПК-СЭП
	QStringList current_state_;
	// Список строк с полученной конфигурацией ПК-СЭП
	QStringList new_state_;
	// Список строк с настройками ПК-СЭП для команды изменения настроек
	QStringList configuration;
	// таймер опроса состояния
	QTimer ping_timer_;
	// имя файла для записи лога ПК-СЭП, формируется при каждом запуске сервера, дата+время
	QString sep_log_filename_;
	ksus_rack_codes report_check_;
	//ERROR_CODES report_check_;
	quint32 report_message_length_;

protected:
	virtual KsusRackCommand::Ptr makeCommand(quint16 number, QString name, QVariantList arg, bool chain = false, bool need_report = true, int report_timeout = 30000);
	virtual QString receive();

public slots:
	// Проверяет подключение приборов ПК-СЭП
	int checkConnectedDevices();
	// Проверяет выполнение команды изменения настроек источника питания
	int checkConfigurationCommand(QStringList config);
private slots:
	// Слот опроса состояния для вывода данных в клиент
	void ping();
	
protected slots:
	// Переопределение функций ksusrack для управления таймером
	virtual void connectedOnEntry();
	virtual void disconnectedOnEntry();
signals:
	// Сигнал с данными для клиента
	void SEPdata(QString new_data);
};

#endif