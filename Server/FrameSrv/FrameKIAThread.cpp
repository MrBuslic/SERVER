#include "FrameKIAThread.h"
#include "instruments.h"

union KIAWord
{
	KIAWord(quint16 in_word1)
	{
		kia_word = in_word1;


	}



	struct
	{
		quint16
			data_upk_shpk : 10,
			reserve_type : 1,
			prznk_fkpch : 1,
			prznk_nach_kadr : 1,
			prznk_konc_kadr : 1,
			priznk_err : 1,
			type_chan : 1;
	};
	quint16 kia_word;
};

void FrameKIAThread::run()
{
	kia_socket = new QTcpSocket();
	QString src_ip = "192.168.1.5";
	quint16 src_port = 50000;
	kia_socket->connectToHost(src_ip, src_port);
	bool t =  kia_socket->waitForConnected(3000);
	qDebug() << t;
	QFile qfile("D:/test.bin");
	qfile.open(QIODevice::WriteOnly);
	int k = 0;
	bool shpk_frame_is_on = false;
	bool upk_frame_is_on = false;
	kia_socket->setReadBufferSize(327680);
	qDebug() << kia_socket->readBufferSize();

	while (true)
	{
		//	bool t = kia_socket->isValid();
			//int bytes_ready = kia_socket->bytesAvailable();
			//qDebug() << "bytes_ready " << bytes_ready;
		while (!kia_socket->bytesAvailable())
		{
			QCoreApplication::processEvents();
			QThread::currentThread()->msleep(10);
			//qDebug() << "sleep";
		}

		while (kia_socket->bytesAvailable())
		{

		//	qDebug() << "bytes " << kia_socket->bytesAvailable();
			QByteArray arr = kia_socket->read(kia_socket->bytesAvailable());

			if (arr.isEmpty())
				return;
			//if (k < 100000000) 
			//{ 
			//qfile.write(arr);
			////k++;
			//}
			//if (k == 1000000000) {
			//	qfile.close();
			//}
			//qDebug() << "arr: " << arr.size();
			//QCoreApplication::processEvents();
			//continue;
			QDataStream stream(arr);
			stream.setByteOrder(QDataStream::BigEndian);
			while (!stream.atEnd())
			{
				quint16 tmp_word;
				stream >> tmp_word;

				//qDebug() << QString("%1").arg(tmp_word, 4, 16, QChar('0'));
				KIAWord tmp_kia_word = KIAWord(tmp_word);
				if (tmp_kia_word.priznk_err == 0)
				{
					//захерачим для шпк
					if (tmp_kia_word.type_chan == 0)
					{
						if ((tmp_kia_word.prznk_nach_kadr == 1))
						{
							qDebug() << QString("SHPK begin %1").arg(tmp_word, 4, 16, QChar('0'));
							if (shpk_frame_is_on == false)
							{
								SHPK_list.clear();
								SHPK_list.append(tmp_word);
								shpk_frame_is_on = true;
							}
						}
						else if ((tmp_kia_word.prznk_konc_kadr == 1))
						{
							qDebug() << QString("SHPK end %1 %2").arg(SHPK_list.size()).arg(tmp_word, 4, 16, QChar('0'));

							if (shpk_frame_is_on == true)
							{
								SHPK_list.append(tmp_word);
								shpk_frame_is_on = false;
							}
						}
						else if ((tmp_kia_word.prznk_nach_kadr == 0) && (tmp_kia_word.prznk_konc_kadr == 0) && (shpk_frame_is_on == true))
						{
							SHPK_list.append(tmp_word);

						}
						//end шпк
					}
					//захерачим для шпк
					if (tmp_kia_word.type_chan == 1)
					{
						if ((tmp_kia_word.prznk_nach_kadr == 1))
						{
							qDebug() << QString("UPK begin %1").arg(tmp_word, 4, 16, QChar('0'));
							if (upk_frame_is_on == false)
							{
								UPK_list.clear();
								UPK_list.append(tmp_word);
								upk_frame_is_on = true;
							}
						}
						else if ((tmp_kia_word.prznk_konc_kadr == 1))
						{
							qDebug() << QString("UPK end %1 %2").arg(UPK_list.size()).arg(tmp_word, 4, 16, QChar('0'));
							if (upk_frame_is_on == true)
							{
								UPK_list.append(tmp_word);
								upk_frame_is_on = false;
							}
						}
						else if ((tmp_kia_word.prznk_nach_kadr == 0) && (tmp_kia_word.prznk_konc_kadr == 0) && (upk_frame_is_on == true))
						{
							UPK_list.append(tmp_word);

						}

						//захерачим для упк
					}

				}







			}
			QCoreApplication::processEvents();
		}

	}

	//connect(kia_socket, &QTcpSocket::readyRead, this, &FrameKIAThread::KIA_ReadyRead);
	//exec();
}


void FrameKIAThread::KIA_ReadyRead()
{
	//bool t = kia_socket->isValid();
	//int bytes_ready = kia_socket->bytesAvailable();
	////qDebug() << "bytes_ready " << bytes_ready;
	//while (kia_socket->bytesAvailable())
	//{
	//	bool shpk_frame_is_on = false;
	//	bool upk_frame_is_on = false;

	//	QByteArray arr = kia_socket->read(kia_socket->bytesAvailable());

	//	if (arr.isEmpty())
	//		return;

	//	qDebug() << "arr: " << arr.size();
	//	continue;
	//	QDataStream stream(arr);
	//	stream.setByteOrder(QDataStream::BigEndian);
	//	while (!stream.atEnd())
	//	{
	//		quint16 tmp_word;
	//		stream >> tmp_word;

	//		//qDebug() << QString("%1").arg(tmp_word, 0, 16);
	//		KIAWord tmp_kia_word = KIAWord(tmp_word);
	//		if (tmp_kia_word.priznk_err == 0)
	//		{
	//			//захерачим для шпк
	//			if (tmp_kia_word.type_chan == 0)
	//			{
	//				if ((tmp_kia_word.prznk_nach_kadr == 1) && (shpk_frame_is_on == false))
	//				{
	//					qDebug() << QString("SHPK begin");
	//					SHPK_list.clear();
	//					SHPK_list.append(tmp_word);
	//					shpk_frame_is_on = true;
	//				}
	//				else if ((tmp_kia_word.prznk_konc_kadr == 1) && (shpk_frame_is_on == true))
	//				{
	//					qDebug() << QString("SHPK end %1").arg(SHPK_list.size());
	//					SHPK_list.append(tmp_word);
	//					shpk_frame_is_on = false;
	//				}
	//				else if ((tmp_kia_word.prznk_nach_kadr == 0) && (tmp_kia_word.prznk_konc_kadr == 0) && (shpk_frame_is_on == true))
	//				{
	//					SHPK_list.append(tmp_word);

	//				}
	//				//end шпк
	//			}
	//			//захерачим для шпк
	//			if (tmp_kia_word.type_chan == 1)
	//			{
	//				if ((tmp_kia_word.prznk_nach_kadr == 1) && (upk_frame_is_on == false))
	//				{
	//					qDebug() << QString("UPK begin");
	//					UPK_list.clear();
	//					UPK_list.append(tmp_word);
	//					upk_frame_is_on = true;
	//				}
	//				else if ((tmp_kia_word.prznk_konc_kadr == 1) && (upk_frame_is_on == true))
	//				{
	//					qDebug() << QString("UPK end %1").arg(UPK_list.size());
	//					UPK_list.append(tmp_word);
	//					upk_frame_is_on = false;
	//				}
	//				else if ((tmp_kia_word.prznk_nach_kadr == 0) && (tmp_kia_word.prznk_konc_kadr == 0) && (upk_frame_is_on == true))
	//				{
	//					UPK_list.append(tmp_word);

	//				}

	//				//захерачим для упк
	//			}

	//		}
	//		//else
	//		//	Err_list.append(tmp_word);






	//	}
	//}

}