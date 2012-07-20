#include "MBASEModule.h"
#include <QTextCodec>
#include "MKPRMModule.h"
#include <unmkprm.h>
#include <boost/format.hpp>
#include <qcoreapplication.h>

QString MKPRMModuleDevice::mode = "ПИ8";
std::bitset<4> MKPRMModuleDevice::data_ready_bs = 1;
int MKPRMModuleDevice::cur_ready_state = 0;
MKPRMModuleDevice::read_err MKPRMModuleDevice::need_read_err = MKPRMModuleDevice::NO_FRAME_ERROR;
int MKPRMModuleDevice::receive_frames_count = 0;
MKPRMModuleDevice::control_name MKPRMModuleDevice::receive_frames_test = NO_FRAMES;
MKPRMModuleDevice::special_err MKPRMModuleDevice::need_special_err = NO_SPECIAL_ERROR;
//QString MKPRMModuleDevice::test_shi_name = "01C1";

void setCodecs()
{
	QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
	QTextCodec::setCodecForCStrings(QTextCodec::codecForName("UTF-8"));
	QTextCodec::setCodecForTr(QTextCodec::codecForName("UTF-8"));
}

QMap<QString, QList<int> > MKPRMModuleDevice::params_mode_map = ([]() -> QMap<QString, QList<int> >
{
    setCodecs();

    QMap<QString, QList<int> > ret;
    ret.insert("ПИ15", QList<int>() \
		<< 3136 << 2396 << 2	<< 3134 << 69	<< 2324	<< 2	<< 3135	<< 5  << 64
		<< 1	<< 3135	<< 3	<< 2393	<< 1	<< 3135	<< 2394	<< 1	<< 71 << 128
		<< 1	<< 3135	<< 4	<< 1	<< 0x40	<< 0x10);
    ret.insert("ВТФ", QList<int>() \
		<< 16	<< 592	<< 2	<< 4	<< 68	<< 565	<< 2	<< 14	<< 4  << 584 
		<< 1	<< 15	<< 3	<< 589  << 1	<< 15	<< 590	<< 1	<< 71 << 128
		<< 1	<< 1	<< 263	<< 32	<< 0x97 << 0xEA);
    ret.insert("ПИ8", QList<int>() \
		<< 6	<< 636  << 2	<< 4	<< 68	<< 565  << 2	<< 4	<< 4  << 64 
		<< 1	<< 5	<< 3	<< 633	<< 1	<< 5	<< 634	<< 1	<< 71 << 128 
		<< 1	<< 1	<< 263	<< 32	<< 0x1A << 0xAD);
    ret.insert("ПИ8_БРТК", ret["ПИ8"]);
    return ret;
})();

MKPRMModuleDevice::MAP_KPRM_PARAMS MKPRMModuleDevice::register_data = ([]() -> MKPRMModuleDevice::MAP_KPRM_PARAMS
{
	setCodecs();

    MKPRMModuleDevice::MAP_KPRM_PARAMS ret;
    //Заполнение magic таблицы значений параметров мезонина КПРМ для заданных режимов
    ret["ПИ15"] =     MKPRMModuleDevice::KPRM_PARAMS(UNMKPRM_INP_75, 0x40, 0x6000, 0x34d3, 0x01f8);
    ret["ПИ8"] =      MKPRMModuleDevice::KPRM_PARAMS(UNMKPRM_INP_75, 0x70, 0x1b00, 0x050b, 0x196e);
    ret["ПИ8_БРТК"] = MKPRMModuleDevice::KPRM_PARAMS(UNMKPRM_INP_50, 0x70, 0x1b00, 0x050b, 0x196e);
    ret["ВТФ"] =      MKPRMModuleDevice::KPRM_PARAMS(UNMKPRM_INP_75, 0x70, 0x1b00, 0x0021, 0x10dd);
    return ret;
})();


MKPRMModule::MKPRMModule()
{
	QTextCodec::setCodecForCStrings(QTextCodec::codecForName("UTF-8"));
	QTextCodec::setCodecForTr(QTextCodec::codecForName("UTF-8"));
	QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));

	AddDevice<MKPRMModuleDevice>("МКПРМ","0");
}

int MKPRMModule::getModelCode()
{
	return UNMKPRM_MODEL_CODE;
}

QList<BYTE> MKPRMModuleDevice::readShiEtalons(QString name)
{
	QString fileName = QString("%1/shi_etalons/%2.HEX").arg(QCoreApplication::applicationDirPath()).arg(name);
	QFile file(fileName);
	QList<BYTE> ret_list;
	if(file.open(QIODevice::ReadOnly | QIODevice::Text))
	{
		QTextStream in(&file);
		QStringList et_list = in.readAll().split(" ");
		bool ok = false;
		foreach(QString val, et_list)
		{
			BYTE tmp_val = val.toUInt(&ok, 16);
			if(ok)
				ret_list.push_back(tmp_val);
		}
	}
	return ret_list;
}

void MKPRMModuleDevice::init()
{

}

void MKPRMModuleDevice::deinit()
{
	
}

void MKPRMModuleDevice::set_mode(QString _mode)
{
	if(register_data.contains(_mode))
		mode = _mode;
    else
        throw MKPRM_Err("Неверный режим", 0);
}

bool MKPRMModule::selfTest(const QString& device)
{
	return true;
}

MKPRMModuleDevice::KPRM_PARAMS MKPRMModuleDevice::getKPRMParams(QString _mode)
{
	if(!register_data.contains(_mode))
		throw std::exception();

	return register_data[_mode];
}

void MKPRMModuleDevice::inputeType(int type)
{

		
}

int MKPRMModuleDevice::configPSP(int mask_len, int feedback, int inv_state, int sync_state)
{
	return  0;
}

void MKPRMModuleDevice::start()
{
	
}

void MKPRMModuleDevice::stop()
{
	
}

void MKPRMModuleDevice::setWorkMode(int mode, int size)
{
	
}

void MKPRMModuleDevice::reset()
{
	
}

bool MKPRMModuleDevice::readyData(int need_data/*, ViInt32& str_count*/)
{
	return data_ready_bs[cur_ready_state++ % data_ready_bs.size()];
}

void MKPRMModuleDevice::readStrBlock(const int& size, int start_str, int str_count, BYTE* data, BYTE* mask)
{
	QList<int> par_rez = Get_PAR_REZH();
	std::fill(data, data + size, 0);
	switch(need_read_err)
	{
		case NO_FRAME_ERROR :
		{
			for(int i = 0; i < size; i += par_rez[0] * (par_rez[1] + 2))
			{
				data[i] = 0xFF;
				data[i+1] = 0xFF;
			}
		}
		case NO_NEXT_FRAME :
		{
				data[0] = 0xFF;
				data[1] = 0xFF;
				data[par_rez[0] * (par_rez[1] + 2)] = 0xFF;
				data[par_rez[0] * (par_rez[1] + 2) + 1] = 0xFF;
		}
		break;
		case UNXPECTED_ARRAY_END :
		{
			data[size - 10] = 0xFF;
			data[size - 9] = 0xFF;
		}
		break;
		case UNXPECTED_FRAME_START :
		{
			for(int i = 0; i < size; i += par_rez[1] + 2)
			{
				data[i] = 0xFF;
				data[i+1] = 0xFF;
			}
		}
		break;
		case NO_START_FRAME :
		default :;
	}
}

void MKPRMModuleDevice::readPacket(ViInt32 size, BYTE* data, BYTE* mask/*, ViPInt32 data_read, ViPInt32 str_count*/)
{
	readStrBlock(size, 0, 0, data,mask);
}

void MKPRMModuleDevice::set_host(ViSession handle, QString _base_name)
{

}

void MKPRMModuleDevice::format_message(const char* msg, int err_code)
{

}

void MKPRMModuleDevice::allocMemory(long bytes)
{

}
MKPRMModuleDevice::vectx3 MKPRMModuleDevice::getReceiveFrames()
{
	receive_frames.clear();
	QList<int> par_rez = Get_PAR_REZH();
	switch (receive_frames_test)
	{
		case EMPTY :
		{
			for(int i = 0; i < receive_frames_count; ++i)
			{
				QList<QList<BYTE> > n_frame;
				for(int j = 0; j < par_rez[0]; ++j)
				{
					QList<BYTE> n_str;
					for(int k = 0; k < par_rez[1]; ++k)
						n_str.push_back(0x00);

					n_frame.push_back(n_str);
				}
				receive_frames.push_back(n_frame);
			}
		}
		break;
		case FULL :
		{
			for(int i = 0; i < receive_frames_count; ++i)
			{
				QList<QList<BYTE> > n_frame;
				for(int j = 0; j < par_rez[0]; ++j)
				{
					QList<BYTE> n_str;
					for(int k = 0; k < par_rez[1]; ++k)
						n_str.push_back(0xFF);

					n_frame.push_back(n_str);
				}
				receive_frames.push_back(n_frame);
			}
		}
		break;
		case SHOW :
		{
			for(int i = 0; i < receive_frames_count; ++i)
			{
				QList<QList<BYTE> > n_frame;
				for(int j = 0; j < par_rez[0]; ++j)
				{
					QList<BYTE> n_str;
					for(int k = 0; k < par_rez[1]; ++k)
						n_str.push_back(rand() % 0xFE);

					n_frame.push_back(n_str);
				}
				receive_frames.push_back(n_frame);
			}
		}
		break;
		case SPEC_INF :
		{
			BYTE etalons[32];
			for(int ind = 0; ind < 32; ++ind)
				etalons[ind] = ind;

			for(int i = 0; i < receive_frames_count; ++i)
			{
				QList<QList<BYTE> > n_frame;
				for(int j = 0; j < par_rez[0]; ++j)
				{
					QList<BYTE> n_str;
					for(int k = 0; k < par_rez[1]; ++k)
					{
						if((j >= par_rez[2] - 1) && (j < par_rez[2] + par_rez[3] - 1) 
							&& (k >= par_rez[4] - 1) && (k < par_rez[4] + par_rez[5] - 1))
							n_str.push_back(etalons[k % 32]);
						else
							n_str.push_back(0x00);
					}
					n_frame.push_back(n_str);
				}
				receive_frames.push_back(n_frame);
			}
		}
		break;
		case SCHBI :
		{
			for(int i = 0; i < receive_frames_count; ++i)
			{
				QList<QList<BYTE> > n_frame;
				for(int j = 0; j < par_rez[0]; ++j)
				{
					QList<BYTE> n_str;
					for(int k = 0; k < par_rez[1]; ++k)
					{
						if((j == par_rez[17] -1) && (k >= par_rez[18] - 1) 
							&& (k < par_rez[18]+ par_rez[19]-1))
							n_str.push_back((k % 5)? 0xF0 : 0x0F);
						else
							n_str.push_back(0x00);
					}
					n_frame.push_back(n_str);
				}
				receive_frames.push_back(n_frame);
			}
		}
		break;
		case SCHZK:
		{
			int tmp_val = 0, tmp_val2 = 0;
			for(int i = 0; i < receive_frames_count; ++i)
			{
				QList<QList<BYTE> > n_frame;
				for(int j = 0; j < par_rez[0]; ++j)
				{
					QList<BYTE> n_str;
					for(int k = 0; k < par_rez[1]; ++k)
					{
						if((j >= par_rez[10] - 1) && (j < par_rez[10] + par_rez[11] - 1) && ((k == par_rez[12] -1) || (k == par_rez[13] -1)) && (tmp_val++ %3))
							n_str.push_back((tmp_val2++ % 4) ? 0xF0 : 0x0F);
						else
							n_str.push_back(0x00);
					}
					n_frame.push_back(n_str);
				}
				receive_frames.push_back(n_frame);
			}
		}
		break;
		case CBK_VTF:
		{
			for(int i = 0; i < receive_frames_count; ++i)
				{
					QList<QList<BYTE> > n_frame;
					for(int j = 0; j < par_rez[0]; ++j)
					{
						QList<BYTE> n_str;
						for(int k = 0; k < par_rez[1]; ++k)
						{
							if((j >= par_rez[6] - 1) && (j < par_rez[6] + par_rez[7] - 1))
							{
								if((k >= (par_rez[8] + 2)) && (k < (par_rez[8] + 2) + 74*7 + 63))
									n_str.push_back(0xBC);
								else
									n_str.push_back(0x00);
							}	
							else
								n_str.push_back(0x00);
						}
						n_frame.push_back(n_str);
					}
					receive_frames.push_back(n_frame);
				}
		}
		case CBK:
			{
				int tmp_val = 0, tmp_val2 = 2, tmp_val3 = 1;
				int length = (need_special_err == OVERLENGTH) ? 33 : 32;
				bool flag = true;
				for(int i = 0; i < receive_frames_count; ++i)
				{
					QList<QList<BYTE> > n_frame;
					for(int j = 0; j < par_rez[0]; ++j)
					{
						QList<BYTE> n_str;
						for(int k = 0; k < par_rez[1]; ++k)
						{
							if((j >= par_rez[6] - 1) && (j < par_rez[6] + par_rez[7] - 1))
							{
								
								if(k == par_rez[8] - 1)
								{
									if(tmp_val == length)
									{
										flag = true;
										++tmp_val2;
										tmp_val = 0;
										tmp_val3 = 1;
										if(tmp_val2 > 30)
											tmp_val2 = 2;
									}

									if(!(tmp_val3 % tmp_val2))
										flag = false;
							
									(!flag) ? ++tmp_val : ++tmp_val3;
								}

								if((k == par_rez[8]) || (k == par_rez[8] -1))
									n_str.push_back((flag) ? 0x00 : 0x0f);
								else
								{
									if((k > par_rez[8]) && (k < par_rez[8] + 63))
										n_str.push_back((!flag) ? 0xAA : 0x0B);
									else
										n_str.push_back(0x44);
								}
							}
							else
								n_str.push_back(0x00);
						}
						n_frame.push_back(n_str);
					}
					receive_frames.push_back(n_frame);
				}
			}
		case DTK:
		{
			for(int i = 0; i < receive_frames_count; ++i)
			{
				QList<QList<BYTE> > n_frame;
				for(int j = 0; j < par_rez[0]; ++j)
				{
					QList<BYTE> n_str;
					for(int k = 0; k < par_rez[1]; ++k)
						n_str.push_back((k == 0) ? 0xF0 : ((k == 1) ? 0x0F : 0x00));

					n_frame.push_back(n_str);
				}
				receive_frames.push_back(n_frame);
			}
		}
		break;
		case KFK:
		{
			int tmp_val = 0;
			for(int i = 0; i < receive_frames_count; ++i)
			{
				QList<QList<BYTE> > n_frame;
				for(int j = 0; j < par_rez[0]; ++j)
				{
					QList<BYTE> n_str;
					for(int k = 0; k < par_rez[1]; ++k)
					{
						if((j >= par_rez[14] - 1) && (j < par_rez[14] + par_rez[15] - 1) && (k == par_rez[16] -1))
							n_str.push_back((tmp_val++ % 3) ? 0xFF : 0xAD);
						else
							n_str.push_back(0x00);
					}
					n_frame.push_back(n_str);
				}
				receive_frames.push_back(n_frame);
			}
		}
		break;
		case SCHBK_NO_PI15 :
		{
			bool flag = false;
			for(int i = 0; i < receive_frames_count; ++i)
			{
				QList<QList<BYTE> > n_frame;
				for(int j = 0; j < par_rez[0]; ++j)
				{
					QList<BYTE> n_str;
					for(int k = 0; k < par_rez[1]; ++k)
					{
						if((j == par_rez[20] - 1) && (k >= par_rez[22]-1) && (k < par_rez[22] + par_rez[23] - 1))
						{
							switch(need_special_err)
							{
							case LOST_SYMBOL :
								n_str.push_back((flag) ? 0 : 0xF0);
							break;
							case SYMBOL_ERR:
								n_str.push_back((flag) ? 0xAA : 0xF0);
							break;
							case NO_SPECIAL_ERROR:
							default:
								n_str.push_back((flag) ? 0x0F : 0xF0);
							}
						}
						else
							n_str.push_back(0x00);
						flag = !flag;
					}
					n_frame.push_back(n_str);
				}
				receive_frames.push_back(n_frame);
			}
		}
		break;
		case SCHBK_PI15 :
		{
			bool flag = false;
			int inc = 0;
			int ind_i = 0, ind_j = 0;
			for(int i = 0; i < receive_frames_count; ++i)
			{
				QList<QList<BYTE> > n_frame;
				for(int j = 0; j < par_rez[0]; ++j)
				{
					QList<BYTE> n_str;
					for(int k = 0; k < par_rez[1]; ++k)
					{
						if((j >= par_rez[20] - 1) && (j < par_rez[21]) && (k == par_rez[22] - 1))
						{
							switch(need_special_err)
							{
							case NO_STR_WITH_SCHBK:
								n_str.push_back(0xF0);
							break;
							case SYMBOL_ERR:
								n_str.push_back((inc % 33) ? 0xBA : 0);
							break;
							case NO_START_SYMBOL:
								n_str.push_back(0);
							break;
							case SHORT_LENGTH:
								n_str.push_back((inc % 16) ? 0x0F : 0 );
							break;
							case OVERLENGTH:
								n_str.push_back((inc % 100) ? 0x0F : 0 );
							break;
							case NO_SPECIAL_ERROR:
							default:
								n_str.push_back((inc % 33) ? ((flag) ? 0xF0 : 0x0F) : 0);
							}
							++inc;
							flag = !flag;
						}
						else
							n_str.push_back(0x00);
					}
					n_frame.push_back(n_str);
				}
				receive_frames.push_back(n_frame);
			}
		}
		break;
		case SHI :
		{
			QList<BYTE> etalons = readShiEtalons(test_shi_name);
			for(int i = 0; i < receive_frames_count; ++i)
			{
				QList<QList<BYTE> > n_frame;
				for(int j = 0; j < par_rez[0]; ++j)
				{
					QList<BYTE> n_str;
					for(int k = 0; k < par_rez[1]; ++k)
					{
						if((j == 1) && (k >= par_rez[8]-1) && (k < par_rez[13] - 1))
							n_str.push_back(etalons[k - par_rez[8] + 1]);
						else
							n_str.push_back(0xFF);
					}
					n_frame.push_back(n_str);
				}
				receive_frames.push_back(n_frame);
			}
		}
		break;
		case NO_FRAMES :
		default :
			throw MKPRM_Err("Мезонин КПРМ: Ошибка запроса принятых кадров. \nКадры отсутствуют или произошел сбой при их чтении. \nВыполните оператор ПРИНЯТЬ_ВЧ.", 0);
	}
	return receive_frames;
}

void MKPRMModuleDevice::convertDataToFrames(const int& size, const int& N, const BYTE* data, QStringList& msg)
{
	receive_frames_count = 0;
	receive_frames.clear();
	readFrames(size, N, 0, data, msg);
}

void MKPRMModuleDevice::readFrames(const int& size, const int& N, int frame_start, const BYTE* data, QStringList& msg)
{
	QList<int> par_rez = Get_PAR_REZH();
	
	for(frame_start; frame_start < size - 1; ++frame_start)
	{
		if((data[frame_start] == 0xFF) && (data[frame_start + 1] == 0xFF))
			break;
	}
	if((frame_start +  par_rez[0] * (par_rez[1] + 3)) > size)
		return msg.push_back(QString("Неожиданный конец массива. Принято %1 достоверных кадров из N%2").arg(receive_frames_count).arg(N));

	if(frame_start >= (size - 1))
		return msg.push_back(QString("Не удалось найти начало кадра. %1")
			.arg(receive_frames_count ? QString("Принято %1 кадров из %2").arg(receive_frames_count).arg(N) : ""));

	bool need_recurse = false;
	for(int frame_n = receive_frames_count; frame_n < N; ++frame_n)
	{
		bool lost_frames = false;
		int str_start = frame_start;

		for(int str_n = 0; str_n < par_rez[0] - 1; ++str_n)
		{
			if((data[str_start + par_rez[1] + 2] == 0xFF) && (data[str_start + par_rez[1] + 3] == 0xFF))
			{
				msg.push_back(QString("Неожиданное начало кадра на %1 строке").arg(str_n + 2));
				frame_start += par_rez[1] + 2;
				lost_frames = true;
				break;
			}	
			str_start += par_rez[1] + 2;
		}

		if(!lost_frames)
		{
			if((data[str_start + par_rez[1] + 2] == 0xFF) && (data[str_start + par_rez[1] + 3] == 0xFF))
			{
				++receive_frames_count;

				/////////Добавление_в_массив3//////
				QList<QList<BYTE> > n_frame;
				for(int j = 0; j < par_rez[0]; ++j)
				{
					QList<BYTE> n_str;
					for(int k = 0; k < par_rez[1]; ++k)
						n_str.push_back(data[frame_start++]);

					frame_start += 2;
					n_frame.push_back(n_str);
				}
				receive_frames.push_back(n_frame);
				////////////////////////////////////
				frame_start = str_start + par_rez[1] + 2;
			}
			else
			{
				msg.push_back("Не найден импульс начала нового кадра!");
				frame_start = str_start + par_rez[1] + 2;
			
				need_recurse = true;
				break;
			}
		}
	}
	if(need_recurse)
		readFrames(size, N, frame_start, data, msg);
}

void MKPRMModuleDevice::checkForZeroBits(int frame, int str, int par_rez_num, int& cur_fill_bits, int& words, QList<unsigned short>& local_array)
{
	if((par_rez_num != 12) && (par_rez_num != 13))
		return;

	unsigned short basic_val = (par_rez_num == 12) ? 2 : 0;
	
	int k = params_mode_map[mode][par_rez_num];
	BYTE val = receive_frames[frame][str][k - 1];

	if(local_array.count() <= words)
		local_array.push_back(0);

	if((val == 0x0F) || (val == 0xF0))
	{
		unsigned short tmp_val = local_array[words];
		local_array[words] = (tmp_val << 2) + ((val == 0x0F) ? basic_val : ++basic_val);
		cur_fill_bits += 2;

		if(cur_fill_bits == 16)
		{
			cur_fill_bits  = 0;
			++words;
		}
	}
	else
		if(val != 0)
			throw QString("Неидентифицируемый код в поле квитанций СЧЗК");
}

const QList<int>& MKPRMModuleDevice::Get_PAR_REZH()
{
	if(params_mode_map.contains(mode))
		return params_mode_map[mode];
    else
        throw MKPRM_Err("Неверный режим", 0);
};