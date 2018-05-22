#include "MBK04ModuleDevice.h"
#include "unols.h"
#include <bitset>
#include <QTime>

MBK04ModuleDevice::MBK04ModuleDevice(ViRsrc _addr) : HWDevice()
{
	olses.insert(0, boost::shared_ptr<OLSModuleDevice>());
	olses.insert(1, boost::shared_ptr<OLSModuleDevice>());
	olses.insert(2, boost::shared_ptr<OLSModuleDevice>());
	olses.insert(3, boost::shared_ptr<OLSModuleDevice>());
}

void MBK04ModuleDevice::init()
{

}

void MBK04ModuleDevice::deinit()
{
}

void MBK04ModuleDevice::format_message(const char* msg, int err_code) const
{
	char tmp[max_buf_size] = {0};
//	unols_error_message (handler, err_code, tmp);   // FIXME: Oleg
	throw MBK4_Err((boost::format(msg) % err_code % "").str().c_str(), err_code);
}
bool MBK04ModuleDevice::set_output_freq(float _freq)
{
	//const double min_razr = 1e-6;
	//float freq = ols()->set_ols_freq(_freq);
	//cur_ols_freq = freq;
	//return (((_freq*min_razr) - min_razr) <= freq) && ((_freq*min_razr) + min_razr) >= freq;
	if (olses[0] != boost::shared_ptr<OLSModuleDevice>())
		olses[0]->set_ols_freq_ext(_freq);

	return true;
}

void MBK04ModuleDevice::set_ols_data(int num, int _periods, const QByteArray& _mask, const QByteArray& _values)
{
	if (olses[num] != boost::shared_ptr<OLSModuleDevice>())
		olses[num]->set_data(_periods, _mask, _values);
	else
		throw std::exception("Обращение к неназначенному ОЛС");
}

void MBK04ModuleDevice::start_gen()
{
	if (olses[0] != boost::shared_ptr<OLSModuleDevice>())
		olses[0]->start_gen();
}

void MBK04ModuleDevice::wait_received(int _periods, int _devices)
{
	for (int i = 0; i < _devices; i++)
		olses[i]->wait_received(_periods);

	//int n = 0;
	//while (true)
	//{
	//	if (OLSModuleDevice::received >= _devices)
	//		break;
	//	n++;
	//	if (n > ((float)_periods*1.1))
	//		throw std::exception("Данные не были получены");
	//	Sleep(100);
	//}
}

QList<QByteArray> MBK04ModuleDevice::read_data(int _periods, int _devices)
{
	QList<QByteArray> tmp_list;
	for (int i = 0; i < _devices; ++i)
	{
		tmp_list.push_back(olses[i]->read_data_arr(_periods));
	}
	return std::move(tmp_list);
}


void MBK04ModuleDevice::get_state()
{
	for (int i = 0; i < 4; i++)
	{
		if (olses[i] != boost::shared_ptr<OLSModuleDevice>())
		{
			int _state = olses[i]->get_state();
			QString tmp_str = QString("ols %1 ").arg(i);
			switch (_state)
			{
				case UNOLS_STOP: 
					tmp_str += "UNOLS_STOP";
					break;
				case UNOLS_WAIT:
					tmp_str += "UNOLS_WAIT";
					break;
				case UNOLS_WORK:
					tmp_str += "UNOLS_WORK";
					break;
			};
			SSignalClass::Instance().toProtocol(tmp_str);
		}
	}
}