#include "SignalBreak13.h"

SignalBreak13Thread::SignalBreak13Thread(OSC5ModuleDevice* _osc_handler, OSC5ModuleDevice::sources _chanel) : osc_handler(_osc_handler), current_chanel(_chanel), working(true)
{
	if (current_chanel == OSC5ModuleDevice::sources::CHAN_1)
	{
		current_line_name = "основная";
		another_line_name = "резервная";
		another_chanel = 1;
	}
	else
	{
		current_line_name = "резервная";
		another_line_name = "основная";
		another_chanel = 0;
	}
}

void SignalBreak13Thread::run()
{
	range = 10;
	dt = 5e-9;
	time = dt * 2 * 1024;
	pretime = 16 * dt;
	evaluate_level = 3;
	pulse = ViInt32(time / dt);
	try
	{
		osc_handler->reset();
		osc_handler->setConfig(OSC5ModuleDevice::CH_BOTH, OSC5ModuleDevice::ON,
			range, dt, time, pretime);
		osc_handler->setConfigTrigger(false, current_chanel,
			OSC5ModuleDevice::PULSE_FRONT, evaluate_level);
		while (working)
		{
			osc_handler->startMeasure();
			bool has_signal = true;
			int i = 0;
			const int interval = 100;
			while (working && !osc_handler->statusReady(OSC5ModuleDevice::CH_BOTH))
			{
				QApplication::processEvents();
				Sleep(interval);

			}
			osc_handler->stopMeasure();
			if (working)
			{
				emit toLog(("Обнаружен сигнал прерывания 13. Линия выдачи: " + current_line_name));
				ViReal64 t0 = 0; //Время начала измерений относительно момента синхронизации в секундах
				boost::shared_array<ViReal64> buff(new ViReal64[pulse]);//Массив результатов измерений
				std::fill(buff.get(), buff.get() + pulse, 0);
				osc_handler->readWaveform(another_chanel, &t0, &dt, pulse, buff.get());//Чтение данных по второму канала
				int tmp_index = osc_handler->getIndexForLvl(0, pulse, evaluate_level, buff.get(), false);
				if (tmp_index < pulse - 1)
					emit toLog(("Обнаружен сигнал прерывания 13. Линия выдачи: " + another_line_name));
			}
		}
	}
	catch (const std::exception& err)
	{
		emit toProtocol("Исключение в потоке контроля сигнала прерывания 13: " + QString(err.what()));
	}
	catch (...)
	{
		emit toProtocol("Неизвестное исключение в потоке контроля сигнала прерывания 13");
	}
}

void SignalBreak13Thread::stop()
{
	working = false;
}