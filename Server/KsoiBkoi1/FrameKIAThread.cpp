#include "FrameKIAThread.h"
#include "instruments.h"
#include "bkoi_inf_descriptor.h"
#include "HWModule.h"
union KIAWord
{
	KIAWord(quint16 in_word1)
	{
		kia_word = in_word1;


	}



	struct
	{
		quint16
			data_upk_shpk : 8,
			data_upk_shpk_2 : 2,
			reserve_type : 1,
			prznk_fkpch : 1,
			prznk_nach_kadr : 1,
			prznk_konc_kadr : 1,
			type_chan : 1,
			priznk_err : 1;
	};
	quint16 kia_word;
};

void FrameKIAThread::read_write_frames(QString _dir, int _frame_count)
{

	dir = _dir;
	QDir rcvs_d(dir);
	if (!rcvs_d.exists())
		rcvs_d.mkpath(dir);
	frame_count = _frame_count;
}

void FrameKIAThread::run()
{
	if_thred_was_stoped = false;
	infinity = false;

	kia_socket = new QTcpSocket();
	is_created_socket = true;
	QSettings config("Cometa", "СПО МКПА МЦА");
	src_ip = config.value("RCVS_addr", "192.168.1.5").toString(); //"192.168.1.5"; //СѓР±СЂР°С‚СЊ РІ СЂРµРµСЃС‚СЂ!
	src_port = config.value("RCVS_port", 50000).toInt();
	kia_socket->connectToHost(src_ip, src_port);
	bool t = kia_socket->waitForConnected(30000);
	if (!t)
	{
		SSignalClass::Instance().toProtocol("Не удалось подключиться к РЦВС за 30 секунд.");
		kia_socket->disconnectFromHost();
		return;
	}

	int k = 0;
	bool shpk_frame_is_on = false;
	bool upk_frame_is_on = false;
	bool fkpch_frame_is_on = false;

	int shpk_sync = 0;
	int upk_sync = 0;
	int fkpch_sync = 0;

	kia_socket->setReadBufferSize(327680);
	qDebug() << kia_socket->readBufferSize();
	int shpk_cnt = 0, upk_cnt = 0, fkpch_cnt = 0;
	int shpk_schet = 0, upk_schet = 0, fkpch_schet = 0;
	QDataStream *shpk_stream, *upk_stream, *fkpch_stream;

	if (dir == "")
		return;

	QString dir_shpk, dir_upk, dir_fkpch;
	dir_shpk = dir + "/SHPK/";
	dir_upk = dir + "/UPK/";
	dir_fkpch = dir + "/FKPCH/";
	QDir shpk_d(dir_shpk);
	if (!shpk_d.exists())
		shpk_d.mkdir(dir_shpk);
	QDir upk_d(dir_upk);
	if (!upk_d.exists())
		upk_d.mkdir(dir_upk);
	QDir fkpch_d(dir_fkpch);
	if (!fkpch_d.exists())
		fkpch_d.mkdir(dir_fkpch);

	if (frame_count == 0)
	{
		infinity = true;
		frame_count++;
	}


	/*{
		BKOIInfDescriptor& bkoi_desc = pfi.getBKOIDesc();
		const PictStruct* pict_data{ bkoi_desc.getPictParams("SPK") };
		if (pict_data == nullptr)
		{
			kia_socket->disconnectFromHost();
			SSignalClass::Instance().toProtocol("Ошибка получения параметров ШПК. Приём кадров с РЦВС завершён.");
			return;
		}

		QFile tmp(QString("%1/frame%2_%3.q10").arg(dir_shpk).arg(shpk_cnt, 5, 10, QChar('0')).arg(pict_data->name));
		if (tmp.exists())
			tmp.remove();

		Q10File shpk_maskfile{ QString("%1/frame%2_%3.q10").arg(dir_shpk).arg(shpk_cnt, 5, 10, QChar('0')).arg(pict_data->name), pict_data };
		if (!shpk_maskfile.open(true))
		{
			kia_socket->disconnectFromHost();
			SSignalClass::Instance().toProtocol("Ошибка открытия файла q10. Приём кадров с РЦВС завершён");
			return;
		}
	}*/

	while (((shpk_cnt < frame_count) || (upk_cnt < frame_count)) && ((shpk_cnt < frame_count) || (fkpch_cnt < frame_count)))
	{
		//SSignalClass::Instance().toProtocol(QString("shpk_cnt:%1 upk_cnt:%2 fkpch_cnt:%3 frame_count:%4 ").arg(shpk_cnt).arg(upk_cnt).arg(fkpch_cnt).arg(frame_count));
		if (infinity)
			frame_count++;

		while (!kia_socket->bytesAvailable() && (!if_thred_was_stoped))
		{
			QCoreApplication::processEvents();
			QThread::currentThread()->msleep(10);
		}

		if (if_thred_was_stoped)
		{
			kia_socket->disconnectFromHost();
			SSignalClass::Instance().toProtocol("Приём кадров с РЦВС завершён");
			if_thred_was_stoped = false;
			return;
		}

		while (!kia_socket->bytesAvailable())
		{
			QCoreApplication::processEvents();
			QThread::currentThread()->msleep(10);
		}



		while (kia_socket->bytesAvailable())
		{
			QByteArray arr = kia_socket->read(kia_socket->bytesAvailable());
			if (arr.isEmpty())
			{
				kia_socket->disconnectFromHost();
				SSignalClass::Instance().toProtocol("Ошибка чтения с рцфс. Приём кадров с РЦВС завершён");
				return;
			}
			QDataStream stream(arr);
			int err = 0;
			stream.setByteOrder(QDataStream::BigEndian);//todo

			while (!stream.atEnd())
			{
				quint16 tmp_word;
				stream >> tmp_word;
				tmp_word = ((tmp_word >> 8) | ((tmp_word & 0xFF) << 8));
				KIAWord tmp_kia_word = KIAWord(tmp_word);
				/*if (tmp_kia_word.priznk_err == 0)
				{*/
				//qDebug() << tmp_kia_word.type_chan << tmp_kia_word.prznk_fkpch;
				if (tmp_kia_word.type_chan == 0)
				{
					if ((tmp_kia_word.prznk_nach_kadr == 1) && (shpk_sync == 1))
						shpk_sync++;
					if ((tmp_kia_word.prznk_nach_kadr == 1) && (shpk_cnt < frame_count) && (shpk_sync == 3))
					{
						//qDebug() << QString("SHPK begin %1").arg(tmp_word, 4, 16, QChar('0'));
						shpk_schet = 0;
						if (shpk_frame_is_on == false)
						{
							SHPK_list.clear();
							shpk_schet++;

							shpk_stream = new QDataStream(&SHPK_list, QIODevice::WriteOnly);
							shpk_stream->setByteOrder(QDataStream::LittleEndian);
							*shpk_stream << (quint16)(tmp_word & 0x03FF);

							shpk_frame_is_on = true;
						}
					}
					else if ((tmp_kia_word.prznk_konc_kadr == 1))
					{
						if (shpk_sync == 0 || shpk_sync == 2)
							shpk_sync++;
						if (shpk_frame_is_on == true)
						{
							*shpk_stream << (quint16)(tmp_word & 0x03FF);
							//qDebug() << QString("SHPK end %1 %2 %3").arg(shpk_cnt).arg(shpk_schet).arg(SHPK_list.size());
							BKOIInfDescriptor& bkoi_desc = pfi.getBKOIDesc();
							const PictStruct* pict_data{ bkoi_desc.getPictParams("SPK") };
							if (pict_data == nullptr)
							{
								kia_socket->disconnectFromHost();
								SSignalClass::Instance().toProtocol("Ошибка получения параметров ШПК. Приём кадров с РЦВС завершён.");
								return;
							}

							QFile tmp(QString("%1/frame%2_%3.q10").arg(dir_shpk).arg(shpk_cnt, 5, 10, QChar('0')).arg(pict_data->name));
							if (tmp.exists())
								tmp.remove();

							Q10File shpk_maskfile{ QString("%1/frame%2_%3.q10").arg(dir_shpk).arg(shpk_cnt, 5, 10, QChar('0')).arg(pict_data->name), pict_data };
							if (!shpk_maskfile.open(true))
							{
								kia_socket->disconnectFromHost();
								SSignalClass::Instance().toProtocol("Ошибка открытия файла q10. Приём кадров с РЦВС завершён");
								return;
							}

							std::copy(SHPK_list.cbegin(), SHPK_list.cend(), (quint8*)shpk_maskfile.get_data_ptr());
							shpk_maskfile.close();
							delete shpk_stream;
							shpk_schet = 0;
							shpk_cnt++;
							shpk_frame_is_on = false;
						}
					}
					else if ((tmp_kia_word.prznk_nach_kadr == 0) && (tmp_kia_word.prznk_konc_kadr == 0) && (shpk_frame_is_on == true))
					{
						*shpk_stream << (quint16)(tmp_word & 0x03FF);
						shpk_schet++;
					}
				}

				if (tmp_kia_word.type_chan == 1 && tmp_kia_word.prznk_fkpch == 0)
				{
					if ((tmp_kia_word.prznk_nach_kadr == 1) && (upk_sync == 1))
						upk_sync++;
					if ((tmp_kia_word.prznk_nach_kadr == 1) && (upk_cnt < frame_count) && (upk_sync == 3))
					{
						//qDebug() << QString("UPK begin %1").arg(tmp_word, 4, 16, QChar('0'));
						if (upk_frame_is_on == false)
						{
							UPK_list.clear();
							upk_schet++;
							upk_stream = new QDataStream(&UPK_list, QIODevice::WriteOnly);
							upk_stream->setByteOrder(QDataStream::LittleEndian);
							*upk_stream << (quint16)(tmp_word & 0x03FF);
							upk_frame_is_on = true;
						}
					}
					else if ((tmp_kia_word.prznk_konc_kadr == 1))
					{
						if (upk_sync == 0 || upk_sync == 2)
							upk_sync++;
						if (upk_frame_is_on == true)
						{
							*upk_stream << (quint16)(tmp_word & 0x03FF);
							//qDebug() << QString("UPK end %1 %2 %3").arg(upk_cnt).arg(upk_schet).arg(UPK_list.size());
							BKOIInfDescriptor& bkoi_desc = pfi.getBKOIDesc();
							const PictStruct* pict_data{ bkoi_desc.getPictParams("UPK") };
							if (pict_data == nullptr)
							{
								kia_socket->disconnectFromHost();
								SSignalClass::Instance().toProtocol("Ошибка получения параметров УПК. Приём кадров с РЦВС завершён.");
								return;
							}

							QFile tmp(QString("%1/frame%2_%3.q10").arg(dir_upk).arg(upk_cnt, 5, 10, QChar('0')).arg(pict_data->name));
							if (tmp.exists())
								tmp.remove();

							Q10File upk_maskfile{ QString("%1/frame%2_%3.q10").arg(dir_upk).arg(upk_cnt, 5, 10, QChar('0')).arg(pict_data->name), pict_data };
							if (!upk_maskfile.open(true))
							{
								kia_socket->disconnectFromHost();
								SSignalClass::Instance().toProtocol("Ошибка открытия файла q10. Приём кадров с РЦВС завершён");
								return;
							}

							std::copy(UPK_list.cbegin(), UPK_list.cend(), (quint8*)upk_maskfile.get_data_ptr());
							upk_maskfile.close();
							delete upk_stream;

							upk_schet = 0;
							upk_cnt++;

							upk_frame_is_on = false;
						}
					}
					else if ((tmp_kia_word.prznk_nach_kadr == 0) && (tmp_kia_word.prznk_konc_kadr == 0) && (upk_frame_is_on == true))
					{
						upk_schet++;
						*upk_stream << (quint16)(tmp_word & 0x03FF);
					}
				}
				if (tmp_kia_word.type_chan == 1 && tmp_kia_word.prznk_fkpch == 1)
				{
					if ((tmp_kia_word.prznk_nach_kadr == 1) && (fkpch_sync == 1))
						fkpch_sync++;
					if ((tmp_kia_word.prznk_nach_kadr == 1) && (fkpch_cnt < frame_count) && (fkpch_sync == 3))
					{
						//qDebug() << QString("UPK begin %1").arg(tmp_word, 4, 16, QChar('0'));
						if (fkpch_frame_is_on == false)
						{
							FKPCH_list.clear();
							fkpch_schet++;
							fkpch_stream = new QDataStream(&FKPCH_list, QIODevice::WriteOnly);
							fkpch_stream->setByteOrder(QDataStream::LittleEndian);
							*fkpch_stream << (quint16)(tmp_word & 0x03FF);
							fkpch_frame_is_on = true;
						}
					}
					else if ((tmp_kia_word.prznk_konc_kadr == 1))
					{
						if (fkpch_sync == 0 || fkpch_sync == 2)
							fkpch_sync++;
						if (fkpch_frame_is_on == true)
						{
							*fkpch_stream << (quint16)(tmp_word & 0x03FF);
							//qDebug() << QString("UPK end %1 %2 %3").arg(upk_cnt).arg(upk_schet).arg(UPK_list.size());
							BKOIInfDescriptor& bkoi_desc = pfi.getBKOIDesc();
							const PictStruct* pict_data{ bkoi_desc.getPictParams("FKPCH") };
							if (pict_data == nullptr)
							{
								kia_socket->disconnectFromHost();
								SSignalClass::Instance().toProtocol("Ошибка получения параметров ФКПЧ. Приём кадров с РЦВС завершён.");
								return;
							}

							QFile tmp(QString("%1/frame%2_%3.q10").arg(dir_fkpch).arg(fkpch_cnt, 5, 10, QChar('0')).arg(pict_data->name));
							if (tmp.exists())
								tmp.remove();

							Q10File fkpch_maskfile{ QString("%1/frame%2_%3.q10").arg(dir_fkpch).arg(fkpch_cnt, 5, 10, QChar('0')).arg(pict_data->name), pict_data };
							if (!fkpch_maskfile.open(true))
							{
								kia_socket->disconnectFromHost();
								SSignalClass::Instance().toProtocol("Ошибка открытия файла q10. Приём кадров с РЦВС завершён");
								return;
							}

							std::copy(FKPCH_list.cbegin(), FKPCH_list.cend(), (quint8*)fkpch_maskfile.get_data_ptr());
							fkpch_maskfile.close();
							delete fkpch_stream;

							fkpch_schet = 0;
							fkpch_cnt++;

							fkpch_frame_is_on = false;
						}
					}
					else if ((tmp_kia_word.prznk_nach_kadr == 0) && (tmp_kia_word.prznk_konc_kadr == 0) && (fkpch_frame_is_on == true))
					{
						fkpch_schet++;
						*fkpch_stream << (quint16)(tmp_word & 0x03FF);
					}
				}
				/*}
				else
				{
				Err_list.push_back(tmp_word);
				err++;
				qDebug() << err;
				}*/

				if (if_thred_was_stoped)
				{
					kia_socket->disconnectFromHost();
					SSignalClass::Instance().toProtocol("Приём кадров с РЦВС завершён");
					if_thred_was_stoped = false;
					return;
				}
			}
			QCoreApplication::processEvents();
		}
	}
	kia_socket->disconnectFromHost();
	SSignalClass::Instance().toProtocol("Приём кадров с РЦВС завершён");
}




bool FrameKIAThread::is_thr_connected()
{
	if (is_created_socket)
	{
		if (kia_socket->state() == QAbstractSocket::UnconnectedState)
			return false;
		else if (kia_socket->state() == QAbstractSocket::ConnectedState)
			return true;
	}
	else
		return false;
}

void FrameKIAThread::set_if_thred_was_stoped(bool b)
{
	QMutexLocker lock(&mutex);
	if_thred_was_stoped = b;
}