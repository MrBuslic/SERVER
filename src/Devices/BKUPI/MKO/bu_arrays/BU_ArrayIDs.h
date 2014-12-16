#ifndef BU_ARRAYIDS_H
#define BU_ARRAYIDS_H

#include <tuple>
#include <QString>
#include <QVariantList>
#include <exception>

// Идентификаторы собираемых массивов.
// При передаче между процессами кастуются через int
#include "generated\BUArray_types.hpp"

namespace BU_Data
{
	class BuDataException : public std::runtime_error
	{
	public:
		explicit BuDataException(const char* descr) 
			: std::runtime_error(descr) {};
	};

	// Содержит описание внутренних форматов массивов, 
	// а также методы для их вывода и сравнения с эталоном по хранимому формату.
	class ArrayDescriptionsHolder
	{
	public:
		// can throw
		static QString DumpArray(const DataArrayId arrId, const QVariantList& vals);
		static QVariantList DumpArrayValues(const DataArrayId arrId, const QVariantList& vals);

		static bool VerifyValues(const DataArrayId arrId, const QVariantList& vals, 
			const QVariantList& refVals, QString& messages);

	private:
		// Поддерживаемые типы элементов массивов
		enum ArrayElementType
		{
			et_ShortValue,
			et_Float,
			et_UTCTime,
			et_BitValue,
			et_Double
		};

		// Описатель элемента массива
		typedef std::tuple<
				/*0*/ ArrayElementType, 
				/*1*/ int /*№ начального слова (в нумерации с 0)*/, 
				/*2*/ QVariant 
					/*для float/double - допуск, 
					для битового значения - 
					(# начального битa в нумерации с 0 ) | (# конечного бита << 8) */,
				/*3*/ QString /*название элемента*/,
				/*4*/ QString /*единица измерения*/,
				/*5*/ QString /*описание элемента*/> 
					ArrayElementDescription;

		// Мап "номер элемента->описание"
		typedef std::map<int /*номер эл-та массива (не слова!)*/, 
			ArrayElementDescription> ArrayStructure;

		// Мап "ИД массива -> структура"
		typedef std::map<DataArrayId, ArrayStructure> ArrayDescriptions;

		// Заглушка под формат массива из elemCount значений типа short
		static ArrayStructure MakeDummyArrayStructure(int elemCount);

		// can throw
		// Выводит отформатированный элемент массива vals, описываемый descr
		static QString DumpElement(const ArrayElementDescription& descr, const QVariantList& vals);

		// can throw
		// Проверяет на соответствие эталону refVal элемента массива vals, описываемого descr
		// При несовпадении возвращает false и заполняет message описанием причины несоответствия
		static bool CheckElement(const QString& refVal, const ArrayElementDescription& descr, 
			const QVariantList& vals, QString& message);

		static bool CheckBitValue(const QString &refVal, QString &message, 
			const QVariantList& vals, int wordNum, const ArrayElementDescription& descr);
		static bool CheckUTC(const QString& refVal, QString &message, 
			const QVariantList &vals, int wordNum);
		static bool CheckDouble(const QString &refVal, QString &message, 
			const QVariantList &vals, int wordNum, const ArrayElementDescription& descr);
		static bool CheckFloat(const QString &refVal, QString &message, 
			const QVariantList &vals, int wordNum, const ArrayElementDescription& descr);
		static bool CheckShort(const QString &refVal, QString &message, 
			const QVariantList &vals, int wordNum);

		static ArrayDescriptions ARRAYS;
		static ArrayDescriptions MakeArrays();
	};

	// Преобразует строчное имя массива в его идентификатор и обратно
	class NameResolver
	{
	public:
		static DataArrayId GetId(const QString& src);
		static QString GetName(const DataArrayId& id);
	};
}

#endif