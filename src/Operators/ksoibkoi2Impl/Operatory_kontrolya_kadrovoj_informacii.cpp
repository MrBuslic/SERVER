#include <application.h>
#include <tuple>
#include "msg_data.h"
//#include "fftw_wrapper.hpp"
//#include "fft_classes.hpp"

#include "cbk_inf_descriptor.h"
//#include "frameseries.h"
#include <cadr_converter.h>
#include <easy_frame_io.h>
#include <boost/range/combine.hpp>
#include <omp.h>
#include <QSet>

int MApplication::RCVS_NACHAT_PRIYOM_CVS(QString PUT, int CHIS_CVS)
{
	kia_fr_thread.read_write_frames(PUT, CHIS_CVS);
	if (!kia_fr_thread.isRunning())
	{
		toProtocol("Начало приёма кадров с РЦВС");
		kia_fr_thread.start();
	}
	else
	{
		toProtocol("Приём кадров с РЦВС уже запущен");
		return LOGIC_ERROR;
	}

	return SUCCESS;
}

int	 MApplication::RCVS_STOP_PRIYOM_CVS()
{
	if (kia_fr_thread.isRunning())
	{
		kia_fr_thread.set_if_thred_was_stoped(true);
		kia_fr_thread.quit();
		kia_fr_thread.wait();
		toProtocol("Приём кадров с РЦВС был остановлен");
	}
	else
		toProtocol("Приём кадров с РЦВС был остановлен ранее");
	return SUCCESS;
}

int	 MApplication::RCVS_OPROS(int& REZ)
{

	if (kia_fr_thread.is_thr_connected())
	{
		if (kia_fr_thread.isRunning())
		{
			REZ = 1;
		}
		else if (!kia_fr_thread.isRunning())
		{
			REZ = 0;
		}
	}
	else
		REZ = 2;
	toProtocol(QString("РЦВС находится в состоянии %1").arg(REZ));
	return SUCCESS;

}
