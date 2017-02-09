#include "application.h"
/**
 * \page Операторы_сверки_и_загрузки_данных_программирования_ПЛИС_УСУ
 */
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

	QFile script("tmp.tcl");
	if (!script.open(QIODevice::WriteOnly | QIODevice::Text))
		return;
	QTextStream writeStream(&script); 

		writeStream << "open_project -project {../../../Microsemi/FlashPro_v11.6/bin/666/666.pro} -connect_programmers 1 \n";
		writeStream << "refresh_prg_list \n";
		writeStream << "set_programming_file -file{./maksim_prob.stp } \n";
		writeStream << "set_programming_action -action{VERIFY} \n";
		writeStream << "run_selected_actions \n";
		
	script.close();




	return NOT_IMPLEMENTED;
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
	return NOT_IMPLEMENTED;
}


