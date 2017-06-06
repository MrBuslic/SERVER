#pragma once

#include <QFile>
#include <QDateTime>
#include <QMutex>
#include <windows.h>

// Declare in host scope:
//QFile file_prof;
// Initialize in constructor:
//											file_prof(QString("c:/%1_mko_monitor_profiler.txt")
//.arg(QDateTime::currentDateTime().toString("yyyy.MM.dd_hh.mm.ss"))),
//file_prof.open(QIODevice::WriteOnly | QIODevice::Text);
// In destructor:
//file_prof.close();
// Measuring long call times:
//CallProfiler pf_timer(&file_prof, "timer_timeout", 25000);

class WriteLockedLogFile 
{
private:
	QFile f;
	QMutex l;
public:
	WriteLockedLogFile(const QString& fname) : f(fname)
	{
		f.open(QIODevice::WriteOnly | QIODevice::Text);
	};

	~WriteLockedLogFile()
	{
		f.close();
	}

	void write(const QByteArray& qb)
	{
		QMutexLocker ml(&l);
		f.write(qb);
		f.flush();
	};
};

class CallProfiler
{
	long bound;
	static LARGE_INTEGER QPF_wrapper()
	{
		LARGE_INTEGER pc;
		QueryPerformanceFrequency(&pc);
		return pc;
	}
	static LARGE_INTEGER perf_freq;

	LARGE_INTEGER start;
	WriteLockedLogFile* owner;
	const char* comm;
public:

	CallProfiler(WriteLockedLogFile* parentFile, const char* comment, long longCallThreshold = 5000/*in us*/)
		: bound(longCallThreshold), owner(parentFile), comm(comment)
	{
		QueryPerformanceCounter(&start);
	}

	~CallProfiler()
	{
		LARGE_INTEGER end;
		QueryPerformanceCounter(&end);

		double delay_usec = (end.QuadPart - start.QuadPart) / (perf_freq.QuadPart / 1e6);
		if (static_cast<long>(delay_usec) > bound)
		{
			QString msg = QString("%1 | LONG CALL WARNING: %2, took %3 us (>%4 us)\n")\
				.arg(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss.z"))\
				.arg(comm).arg(delay_usec).arg(bound).toLocal8Bit();
			owner->write(msg.toLocal8Bit());
			qDebug(msg.toLatin1());
		}
			
	}
};
