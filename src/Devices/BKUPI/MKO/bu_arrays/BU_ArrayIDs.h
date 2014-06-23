#ifndef BU_ARRAYIDS_H
#define BU_ARRAYIDS_H

#include <tuple>
#include <QString>
#include <QVariantList>
#include <exception>

namespace BU_Data
{
	class BuDataException : public std::runtime_error
	{
	public:
		explicit BuDataException(const char* descr) 
			: std::runtime_error(descr) {};
	};

	// Идентификаторы собираемых массивов.
	// При передаче между процессами кастуются через int
	enum DataArrayId
	{
		DATA_DUMMY,

		M1 = 1,
		M2, M3, M4, M5, M6, M7, M8, M9, M10, 
		M11, M12, M13, M14, M15, M16, M17, M18, M19, M20, 
		M21, M22, M23, M24, M25, M26, M27, M28,
		MMAX,

		/*УКП*/
		UKP_VREMYA,
		UKP_NAVIG,
		UKP_ORIENT,
		UKP_KORR,
		UKP_MCI,
		UKP_UPR_INF,

		UKP_MIRPK,

		DATA_MAX
	};

	// Содержит описание внутренних форматов массивов, 
	// а также методы для их вывода и сравнения с эталоном по хранимому формату.
	class ArrayDescriptionsHolder
	{
	public:
		// can throw
		static QString DumpArray(const DataArrayId arrId, const QVariantList& vals);
		static QVariantList DumpArrayValues(const DataArrayId arrId, const QVariantList& vals);

		static bool CheckArray(const DataArrayId arrId, const QVariantList& vals, 
			const QVariantList& refVals, QString& messages);

	private:
		// Поддерживаемые типы элементов массивов
		enum ArrayElementType
		{
			et_ShortValue,
			et_Float,
			et_UTCTime,
			et_BitValue
		};

		// Описатель элемента массива
		typedef std::tuple<
				/*0*/ ArrayElementType, 
				/*1*/ int /*№ начального слова (в нумерации с 0)*/, 
				/*2*/ QVariant 
					/*для float - допуск, 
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