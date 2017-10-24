#ifndef COUNTERS_HPP
#define COUNTERS_HPP

#include <windows.h>
#include <boost/assign.hpp>

class Counter
{
public:
	Counter() : stoped(true), ml(1.0)
	{
		QueryPerformanceFrequency(&fr);
		clear();
	}

	void start(const std::string& msr)
	{
		stop();
		setMesure(msr);
		QueryPerformanceCounter(&st);
		stoped = false;
	}

	void stop()
	{
		if(!stoped)
			acc += calc();
		stoped = true;
	}

	void clear()
	{
		st.QuadPart = 0, acc = 0.0;
		stoped = true;
	}

	virtual double elapsed()
	{
		return (acc + (stoped ? 0.0 : calc()))*ml;
	}

private:
	void setMesure(const std::string& msr)
	{
		static std::map<std::string, double> measures = boost::assign::map_list_of("мин", 0.01666666666666666666666666666667)("с", 1.0)("мс", 1000.0)("мкс", 1e6f);
		std::map<std::string, double>::const_iterator itr = measures.find(msr);
		if(itr == measures.end())
			throw std::exception((std::string("Неизвестная размерность счетчика ") + msr).c_str());
		
		ml = itr->second;
	}

	double calc()
	{
		LARGE_INTEGER tmp;
		QueryPerformanceCounter(&tmp);

		return double(tmp.QuadPart - st.QuadPart)/fr.QuadPart;
	}
private:
	LARGE_INTEGER st;
	LARGE_INTEGER fr;
	double acc;
	double ml;
	bool stoped;
};

class BackCounter : public Counter
{
public:
	BackCounter() : Counter(), mt(0){}
	void start(int max_T, const std::string& msr)
	{
		mt = max_T;
		this->Counter::start(msr);
	}
	double elapsed()
	{
		double res = mt - this->Counter::elapsed();
		return res > 0.0 ? res : 0.0;
	}
private:
	int mt;
};

#endif