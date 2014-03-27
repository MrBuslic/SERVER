#ifndef BU_ARRAYIDS_H
#define BU_ARRAYIDS_H

#include <map>
#include <tuple>
#include <QString>
#include <QVariantList>

namespace BU_Data
{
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

	
	class ArrayDescriptionsHolder
	{
	public:
		// can throw
		static QString DumpArray(const DataArrayId arrId, const QVariantList& vals);

		static bool CheckArray(const DataArrayId arrId, const QVariantList& vals, 
			const QVariantList& refVals, QString& messages);

	private:
		enum ArrayElementType
		{
			et_ShortValue,
			et_Float,
			et_UTCTime,
			et_BitValue
		};

		typedef std::tuple<ArrayElementType, 
			int /*№ начального слова (в нумерации с 0)*/, 
			QVariant 
			/*для float - допуск, 
			для битового значения - 
				(# начального битa в нумерации с 0 ) | (# конечного бита << 8) */ > 
				ArrayElementDescription;

		typedef std::map<int /*номер эл-та массива (не слова!)*/, 
			ArrayElementDescription> ArrayStructure;
		typedef std::map<DataArrayId, ArrayStructure> ArrayDescriptions;

		static ArrayStructure MakeDummyArrayStructure(int elemCount);

		// can throw
		static QString DumpElement(const ArrayElementDescription& descr, const QVariantList& vals);
		static bool CheckElement(const QString& refVal, const ArrayElementDescription& descr, 
			const QVariantList& vals, QString& message);


		static ArrayDescriptions ARRAYS;
		static ArrayDescriptions MakeArrays();
	};

	class NameResolver
	{
	public:
		static DataArrayId GetId(const QString& src);
	private:
		static const std::map<QString, BU_Data::DataArrayId> IdMap;
	};
}

#endif