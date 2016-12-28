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


