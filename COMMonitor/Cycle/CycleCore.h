#ifndef CYCLECORE_H
#define CYCLECORE_H

#include <list>
#include <tuple>
#include <string>
#include <memory>

namespace BUCycle
{
	class MkoXchg
	{
	public:
		int line;
		int addr;
		int saddr;
		int wordStart;
		int wordNum;
	};

	class ValueFilter
	{
	public:
		int valueLo;
		int valueHi;
		int mask;

		//ValueFilter(int _valueLo, int _valueHi, int _mask);
		bool Check(int value);
	};

	class IOperation
	{
	public:
		virtual ~IOperation() {} ;
		virtual bool SetupWait() { return false; } ;// = 0;
	};

	class BaseOperation : public IOperation
	{
	public:
		typedef std::shared_ptr<BaseOperation> Ptr;

	};

	class WaitOperation : public BaseOperation
	{
	public:
		bool SetupWait() override;

		int delay;
	};

	class OkOperation : public BaseOperation
	{
	public:
		bool SetupWait() override;

		typedef std::pair<std::list<int>, ValueFilter> OkValues;
		std::list<OkValues> values;
	};

	class MkoOperation : public BaseOperation
	{
	public:
		bool SetupWait() override;

		MkoXchg parms;
		std::list<ValueFilter> values;
	};

	class Stage
	{
	public:
		typedef std::shared_ptr<Stage> Ptr;

		int id;
		double startTime;
		std::wstring descr;
		std::wstring kuName;

		MkoOperation initialOp;
		std::list<BaseOperation::Ptr> operations;
	};

	class Cycle
	{
	public:
		typedef std::shared_ptr<Cycle> Ptr;

		std::list<Stage::Ptr> operations;
	};
}

#endif // CYCLECORE_H
