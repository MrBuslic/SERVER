#include "application.h"
/**
 * \page Операторы_сверки_и_загрузки_данных_программирования_ПЛИС_УСУ
 */

int MApplication::PLIS_Action(QString _action, int NOMER_PLIS, QString PUT)
{
	QSettings config("settings.ini", QSettings::IniFormat);
	m_config.SetString("test", "test");
	QFile script(QString("c:/ksoi_bkoi_scripts/%1.tcl").arg(_action));

	//say my name
	QString plisname;
	if (NOMER_PLIS == 1)
		plisname = "-name {APA1000}";
	else
		plisname = QString("-name {APA1000 (%1)}").arg(NOMER_PLIS);
	// you goddamn right!


	if (!script.open(QIODevice::WriteOnly | QIODevice::Text))
		return LOGIC_ERROR;



	QTextStream writeStream(&script);
	//пути в ини файле должны быть с двойным флешем
	writeStream << QString("open_project -project {%1}\n").arg(config.value("project_path").toString()); //тянем проект в самый одинокий порт
	writeStream << "construct_chain_automatically -name {FPL31LPT1}\n";//обновляем порт
	writeStream << "refresh_prg_list \n";//обновляем список программаторов
	writeStream << QString("enable_device %1 -enable 1 \n").arg(plisname); //включаем нужное устройство
	writeStream << QString("set_programming_file %1 -file {%2} \n").arg(plisname).arg(PUT); //тянем файл прошивки
	writeStream << QString("set_programming_action %1 -action {%2} \n").arg(plisname).arg(_action);// -свет мой, флэшкапро, скажи, да всю правду доложи
	writeStream << "run_selected_actions \n"; //(с) Гагарин

	script.close();
	QString tmppath = QCoreApplication::applicationDirPath();
	QProcess proc;
	proc.start(QString("\"%1\" SCRIPT:%2").arg(config.value("flashpro_path").toString()).arg(script.fileName()));
	proc.waitForFinished(-1);
	QString result_string = proc.readAllStandardOutput();
	bool res = true;
	if (result_string.contains("FAILED"))
		res = false;
	toLog(result_string);

	return res ? SUCCESS : LOGIC_ERROR;
}

/**
 * \brief Оператор сверки данных программирования ПЛИС

 *
Оператор должен посредством программатора Actel FlashProLite и ПО MicroSemi FlashPro обеспечить сверку загруженных данных программирования выбранной ПЛИС с выбранным эталонным файлом.  Выбор программатора через выбор порта LPT. 

\param НОМЕР_ПРОГР - номер порта LPT,  к которому подключен выбранный программатор 
\param ТИП_ПЛИС - тип ПЛИС для программирования 
\param НОМЕР_ПЛИС - номер ПЛИС в цепочке 
\param ПУТЬ - путь к файлу прошивки 

 */
int MApplication::OBNAR_PLIS(int NOMER_PROGR, QString TIP_PLIS, int NOMER_PLIS, QString PUT)
{
	return PLIS_Action("DEVICE_INFO", NOMER_PLIS, PUT);
}
/**
* \brief Оператор сверки данных программирования ПЛИС

*
Оператор должен посредством программатора Actel FlashProLite и ПО MicroSemi FlashPro обеспечить сверку загруженных данных программирования выбранной ПЛИС с выбранным эталонным файлом.  Выбор программатора через выбор порта LPT.

\param НОМЕР_ПРОГР - номер порта LPT,  к которому подключен выбранный программатор
\param ТИП_ПЛИС - тип ПЛИС для программирования
\param НОМЕР_ПЛИС - номер ПЛИС в цепочке
\param ПУТЬ - путь к файлу прошивки

*/
int MApplication::SVERKA_PLIS(int NOMER_PROGR, QString TIP_PLIS, int NOMER_PLIS, QString PUT)
{
	return PLIS_Action("VERIFY", NOMER_PLIS, PUT);
}
/**
 * \brief Оператор программирования ПЛИС

 *
Оператор должен посредством программатора Actel FlashProLite и ПО MicroSemi FlashPro обеспечить загрузку указанных данных программирования в выбранную ПЛИС.  Выбор программатора через выбор порта LPT


\param НОМЕР_ПРОГР - номер порта LPT,  к которому подключается выбранный программатор 
\param ТИП_ПЛИС - тип ПЛИС для программирования 
\param НОМЕР_ПЛИС - номер ПЛИС в цепочке JTAG chain 
\param ПУТЬ - путь к файлу прошивки 

 */
int MApplication::PROGR_PLIS(int NOMER_PROGR, QString TIP_PLIS, int NOMER_PLIS, QString PUT)
{
	return PLIS_Action("PROGRAM", NOMER_PLIS, PUT);
}


