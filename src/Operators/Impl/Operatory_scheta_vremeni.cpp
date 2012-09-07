#include "Application.h"

/**
 * \brief Оператор пуска минутного счетчика наработки

 *
\param ИМЯ1 - имя счетчика 

 */
int MApplication::PUSK_NARABOTKI_impl(QVariantList IMYA1){return NOT_IMPLEMENTED;}
/**
 * \brief Оператор пуска счетчика

 *
\param ИМЯ - имя счетчика 
\param ЕИ - наименовании единицы счета времени 

 */
int MApplication::PUSK_impl(QString IMYA, QString EI){return NOT_IMPLEMENTED;}
/**
 * \brief Оператор пуска таймера

 *
\param ИМЯ - имя таймера 
\param T - время установки таймера 
\param ЕИ - наименовании единицы счета времени 

 */
int MApplication::PUSK_TAJMER_impl(QString IMYA, int T, QString EI){return NOT_IMPLEMENTED;}
/**
 * \brief Оператор остановки счетчика таймера

 *
\param ИМЯ1 - имя счетчика( таймера),  по умолчанию –  все глобально определенные счетчики,  имя которых начинается на СЧ_ 

 */
int MApplication::OSTANOV_impl(QVariantList IMYA1){return NOT_IMPLEMENTED;}
/**
 * \brief Оператор остановки счетчика наработки

 *
\param ИМЯ1 - имя счетчика( таймера),  по умолчанию –  все глобально определенные счетчики,  имя которых начинается на СЧ_ 

 */
int MApplication::OSTANOV_NARABOTKI_impl(QVariantList IMYA1){return NOT_IMPLEMENTED;}
/**
 * \brief Оператор ожидания заданного времени

 *
\param Т - время ожидания( плавающее,  точность до 0,  1) 
\param ЕД - единица измерения Т 

 */
int MApplication::OZHIDANIE_impl(double T, QString ED){return NOT_IMPLEMENTED;}
/**
 * \brief Оператор обнуления счетчиков

 *
\param ИМЯ1 - имя счетчика,  по -  умолчанию -  всех счетчиков,  имя которых начинается на СЧ_ 

 */
int MApplication::OBNULENIE_SCHETCHIKA_impl(QVariantList IMYA1){return NOT_IMPLEMENTED;}
/**
 * \brief Оператор чтения содержимого счетчика таймера

 *
\param ИМЯ_СЧ - имя счетчика таймера 
\param ИМЯ_ПЕР - имя переменной для записи содержимого счетчиков 

 */
int MApplication::CHTENIE_SCHETCHIKA_impl(QString IMYA_SCH, QString IMYA_PER){return NOT_IMPLEMENTED;}
