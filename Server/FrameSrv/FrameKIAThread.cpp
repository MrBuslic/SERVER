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
			priznk_err : 1,
			type_chan : 1;
	};
	quint16 kia_word;
};

void FrameKIAThread::read_write_frames(QString _dir, int _frame_count)
{

	dir = _dir;
	QDir shpk_d(dir);
	if (!shpk_d.exists())
		shpk_d.mkdir(dir);
	frame_count = _frame_count;
}


void FrameKIAThread::run()
{
	
	kia_socket = new QTcpSocket();
	is_created_socket = true;
	QSettings config("Cometa", "СПО МКПА МЦА");
	src_ip = config.value("RCVS_addr", "192.168.1.5").toString(); //"192.168.1.5"; //СѓР±СЂР°С‚СЊ РІ СЂРµРµСЃС‚СЂ!
	src_port = config.value("RCVS_port", 50000).toInt(); 
	kia_socket->connectToHost(src_ip, src_port);
	bool t = kia_socket->waitForConnected(3000);
	qDebug() << t;

	int k = 0;
	bool shpk_frame_is_on = false;
	bool upk_frame_is_on = false;
	kia_socket->setReadBufferSize(327680);
	qDebug() << kia_socket->readBufferSize();
	int shpk_cnt = 0, upk_cnt = 0;
	int shpk_schet = 0, upk_schet = 0;
	QDataStream *shpk_stream, *upk_stream;

	if (dir == "")
	{
		return;
	}
	QString dir_shpk, dir_upk;
	dir_shpk = dir + "/SHPK/";
	dir_upk = dir + "/UPK/";
	QDir shpk_d(dir_shpk);
	if (!shpk_d.exists())
		shpk_d.mkdir(dir_shpk);
	QDir upk_d(dir_upk);
	if (!upk_d.exists())
		upk_d.mkdir(dir_upk);
	
	if (frame_count == 0)
	{
		infinity = true;
		frame_count++;
	}

	while ((shpk_cnt < frame_count) && (upk_cnt < frame_count))
	{
		if (infinity)
			frame_count++;

		if (if_thred_was_stoped)
		{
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
				return;

			QDataStream stream(arr);
			QString name_SPK;
			int err = 0;
			stream.setByteOrder(QDataStream::BigEndian);


			while (!stream.atEnd())
			{
				quint16 tmp_word;
				stream >> tmp_word;

				//qDebug() << QString("%1").arg(tmp_word, 4, 16, QChar('0'));
				KIAWord tmp_kia_word = KIAWord(tmp_word);
				if (tmp_kia_word.priznk_err == 0)
				{

					if (tmp_kia_word.type_chan == 0)
					{


						if ((tmp_kia_word.prznk_nach_kadr == 1))
						{
							qDebug() << QString("SHPK begin %1").arg(tmp_word, 4, 16, QChar('0'));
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


							if (shpk_frame_is_on == true)
							{
								*shpk_stream << (quint16)(tmp_word & 0x03FF);

								qDebug() << QString("SHPK end %1 %2 %3").arg(shpk_cnt).arg(shpk_schet).arg(SHPK_list.size());

								BKOIInfDescriptor& bkoi_desc = pfi.getBKOIDesc();
								const PictStruct* pict_data{ bkoi_desc.getPictParams("SPK") };
								if (pict_data == nullptr)
									return;
								Q10File shpk_maskfile{ QString("%1/%2_%3.q10").arg(dir_shpk).arg(pict_data->name).arg(shpk_cnt), pict_data };
								if (!shpk_maskfile.open(true))
									return;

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

					if (tmp_kia_word.type_chan == 1)
					{



						if ((tmp_kia_word.prznk_nach_kadr == 1))
						{
							qDebug() << QString("UPK begin %1").arg(tmp_word, 4, 16, QChar('0'));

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


							if (upk_frame_is_on == true)
							{

								*upk_stream << (quint16)(tmp_word & 0x03FF);
								qDebug() << QString("UPK end %1 %2 %3").arg(upk_cnt).arg(upk_schet).arg(UPK_list.size());

								BKOIInfDescriptor& bkoi_desc = pfi.getBKOIDesc();
								const PictStruct* pict_data{ bkoi_desc.getPictParams("UPK") };
								if (pict_data == nullptr)
									return;


								Q10File upk_maskfile{ QString("%1/%2_%3.q10").arg(dir_upk).arg(pict_data->name).arg(upk_cnt), pict_data };
								if (!upk_maskfile.open(true))
									return;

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

				}
				else
				{
					Err_list.push_back(tmp_word);
					err++;
					qDebug() << err;

				}






			}
			QCoreApplication::processEvents();
		}

	}

	SSignalClass::Instance().toProtocol("Приём кадров с РЦВС завершён END");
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