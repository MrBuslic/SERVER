#ifndef OKMONITOR_H
#define OKMONITOR_H

#include "OKReader.h"
#include "MArrayReader.h"
#include "BU_ArrayIDs.h"

#include <exception>
#include <memory>
#include <boost/circular_buffer.hpp>

#include <QMutex>
#include <QMutexLocker>

namespace BU_Data
{
	typedef QVariantList BuDataArray;

#pragma region Snapshots
	// Базовый класс для всех хранилищ массивов
	class StateSnapshotBase
	{
	public:
		typedef double tOnboardTime;
		static const tOnboardTime TIME_EPSILON;
		static const tOnboardTime ONBOARD_TIMESTEP;

		explicit StateSnapshotBase(tOnboardTime _tstamp) : onboardTime(_tstamp) {};
		tOnboardTime getTime() { return onboardTime; };

	protected:
		StateSnapshotBase() {} ;
		tOnboardTime onboardTime; 
	};

	//////////////////////////////////////////////////////////////////////////

	// Хранит слова данных из массивов ОК, собираемых с устройств по МКО
	// Сохраняет СД в мап, в котором ключ - хэш 
	// из (адрес, подадрес, номер СД, номер чтения СД в дискрете)
	// Также восстанавливает по ним содержимое массива М4, используя данные 
	// из списка сигналов ОК
	class MkoOKSnapshot : public StateSnapshotBase
	{
	public:
		static const int MSG_HEADER_CODE = 4;

		typedef std::shared_ptr<MkoOKSnapshot> Ptr;

		typedef unsigned short BuMsgWord;
		typedef std::map<int, BuMsgWord> RawBuMsgWords;

		explicit MkoOKSnapshot(tOnboardTime _tstamp) : StateSnapshotBase(_tstamp) {};
		// Запрос слова, содержащего указанный сигнал ОК
		int getOKRawWord(const int okId) const;
		// Выделение из собранных данных отдельного сигнала ОК. 
		// При отсутствии информации кинет OkSnapshotException
		int getOK(const int okId) const;

		// Аналогично, но по названию сигнала ОК
		int getOKByName(const QString& name) const;

		// Сохраняет слово данных в снимок. 
		// Учитывает номер чтения для ОКов, которые читаются в несколько проходов
		void storeRawData(const unsigned char addr, const unsigned char sAddr,
			const unsigned char wordNum, const BuMsgWord value);

		BuDataArray rebuildM4(int nMessages, bool panicOnMissingValues) const;

	private:
		MkoOKSnapshot() {} ;
		BuMsgWord getOkWordByHash(int okHash) const;

		RawBuMsgWords values;
	};

	// Класс исключения для запросов отсутствующих значений сигналов ОК
	class OkSnapshotException : public std::runtime_error
	{
	public:
		explicit OkSnapshotException(const char* descr) 
			: std::runtime_error(descr) {};
	};

	/////////////////////////////////////////////////////////////////////////
	
	// Хранит снимок массива, передаваемого по МКО.
	class MkoMArraySnapshot : public StateSnapshotBase
	{
	public:
		typedef std::shared_ptr<MkoMArraySnapshot> Ptr;

		explicit MkoMArraySnapshot(tOnboardTime _tstamp) : StateSnapshotBase(_tstamp) {};

		void setData(const DataArrayId arrayId, const BuDataArray& srcdata);

		const BuDataArray& getData() const { return data; };
		DataArrayId getId() const { return id; };

	private:
		MkoMArraySnapshot() {};
		DataArrayId id;
		BuDataArray data;
	};

	// Хранит снимок массива, обработанного ЦБК и передаваемого в УФК
	// с добавленными идентификаторами и паддингом
	class MBK04MArraySnapshot : public StateSnapshotBase
	{
	public:
		// полный размер сообщения УФК
		static const unsigned int MESSAGE_SIZE = 32;
		// индекс идентификатора массива
		static const unsigned int MESSAGE_ID_IDX = 0;

		typedef std::shared_ptr<MBK04MArraySnapshot> Ptr;

		explicit MBK04MArraySnapshot(tOnboardTime _tstamp) : StateSnapshotBase(_tstamp) {};

		// Инициализация описаний сообщений, принадлежащих этому массиву
		void initialize(const MArrayReader* pReader, const DataArrayId arrayId);

		// Сохранение сообщения целиком
		void storeMessage(const int messageNum, const BuDataArray& message);

		// Возвращает содержимое массива с обрезанными идентификаторами и без паддинга
		// т.е. в таком виде, в каком он собирался по МКО
		BuDataArray getStrippedArrayData() const;
		// Возвращает массив в полном виде, со всеми идентификаторами и паддингом
		BuDataArray getFullMessageData() const;

		DataArrayId getId() const { return id; };

	private:
		MBK04MArraySnapshot() {};

		DataArrayId id;
		// Дека с описаниями сообщений из массива
		MArrayReader::MessageInfoPtrDeque arrayMsgsDescr;
		// Буфер под сообщения из массива
		std::vector<std::shared_ptr<BuDataArray> > fullMessages;
	};
#pragma endregion Snapshots

//////////////////////////////////////////////////////////////////////////

#pragma region SnapshotStorage
	// Обёртка над циркулярным буфером, позволяющая хранить заданное число массивов
	// с привязкой каждого к значению бортового времени. 
	// Привязка ведётся к началу дискрета.
	template <typename T, int states = 100>
	class SnapshotStorage
	{
		static const int NUM_STATES = states;

		typedef boost::circular_buffer<typename T::Ptr> SnapshotBuffer;

		SnapshotBuffer buffer;
		QMutex accessMutex;

		typename T::Ptr currentSnapshot;
	public:
		typedef SnapshotStorage<T, states>* Ptr;

		SnapshotStorage()
			: buffer(SnapshotBuffer(NUM_STATES))
		{	}

		typename T::Ptr Get(typename T::tOnboardTime tStamp)
		{
			QMutexLocker lock(&accessMutex);
			TimestampToLowerTick(tStamp);
			typename T::tOnboardTime epsilon = T::TIME_EPSILON;

			auto it = std::find_if(buffer.rbegin(), buffer.rend(), [=](const T::Ptr& ptr) -> bool
			{
				return (fabs(ptr->getTime() - tStamp) < epsilon);
			});

			if (it == buffer.rend())
				return nullptr;

			return *it;
		}

		typename T::Ptr operator[] (const typename T::tOnboardTime tStamp) const
		{
			return Get(tStamp);
		}

		typename T::Ptr Current() const { return currentSnapshot; };

		typename T::Ptr Add(typename T::tOnboardTime tStamp)
		{
			QMutexLocker lock(&accessMutex);
			TimestampToLowerTick(tStamp);

			currentSnapshot = T::Ptr(new T(tStamp));
			buffer.push_back(currentSnapshot);
			return currentSnapshot;
		}

	private:
		// Приводит заданное значение БВ к началу его дискрета
		static void TimestampToLowerTick(typename T::tOnboardTime& tStamp)
		{
			tStamp = std::floor(tStamp / T::ONBOARD_TIMESTEP) * T::ONBOARD_TIMESTEP; 
		}

	};
#pragma endregion SnapshotStorage
	// Хранит набор ОКов с привязкой к БВ
	typedef SnapshotStorage<MkoOKSnapshot> MkoOKsStorage;
	//class MkoOKsStorage : public SnapshotStorage<MkoOKSnapshot>
	//{
	//protected:
	//	int M4MessageNum;
	//public:
	//	explicit MkoOKsStorage(MArrayReader* pReader) {};
	//};

	// Обёртка над мапом для хранения в одном месте набора различных массивов 
	// При обращении к массиву, если он не создавался, заводит и возвращает указатель на него
	template<class Storage>
	class MArrayHolder
	{
	public:
		typename Storage::Ptr operator[] (const DataArrayId id)
		{
			auto it = data.find(id);
			if (it != data.end())
				return it->second;

			Storage::Ptr tmp = Storage::Ptr(new Storage());
			data[id] = tmp;
			return tmp;
		};
	protected:
		typedef std::map<DataArrayId, typename Storage::Ptr> ArrayMap;

		ArrayMap data;
	};

	// TODO: hedger: отнаследоваться от мапа и переопределить []
	//template<class Storage>
	//class MArrayHolder : public std::map<DataArrayId, typename Storage::Ptr>
	//{};
	
	// Хранит массивы, собираемые с устройств по МКО
	typedef MArrayHolder<SnapshotStorage<MkoMArraySnapshot> > MkoArraysHolder;
	// Хранит массивы, обработанные ЦБК и отправляемые в УФК
	typedef MArrayHolder<SnapshotStorage<MBK04MArraySnapshot> > MBK04ArraysHolder;
}


#endif