#include "application.h"
#include "BKOIReceiver.h"

bool readGMatrix(QString& fname, QByteArray& g_ba, QString& err)
{
	err.clear();
	if (fname.isEmpty())
	{
		err = "Контроль без учета \"гасящего\" кадра: имя файла не задано";
		return false;
	}
	if (!FrameConverter::checkDirPath(fname))
	{
		err = QString("Ошибка при чтении файла с кадром \"Гасящего\": директория  %1"
			"не существует\nРасчет будет без кадра \"гасящего\".").arg(fname);
		return false;
	}
	QFile g_file(fname);
	if (g_file.open(QIODevice::ReadOnly))
	{
		const int q10_header_size = 48;
		QByteArray tmp_g_ba = g_file.readAll();
		tmp_g_ba.remove(0, q10_header_size);//удаляем заголовок
		for (auto itr(tmp_g_ba.begin()), end(tmp_g_ba.end()); itr != end; ++itr)
		{
			g_ba.push_back(*itr);
			if (++itr == end)
				break;
		}
	}
	g_file.close();

	return true;
}

int MApplication::POBIT_SRAVN_FAJLY_USU(QString IMYA_FAJLA1, QString IMYA_FAJLA2, int NOMER, int CHBN)
{
	const int COMPARE_SUCCSES = 0, COMPARE_FAILURE = 1, OTHER_FAILURE = 2;//results
	int res = COMPARE_SUCCSES;
	if (!IMYA_FAJLA1.contains(QRegExp("^\\w\\:.*")))
		IMYA_FAJLA1 = QCoreApplication::applicationDirPath() + "/" + IMYA_FAJLA1;

	QFile file1(IMYA_FAJLA1);
	if (!file1.open(QIODevice::ReadOnly))
	{
		toProtocol(QString("Ошибка чтения файла 1 %1").arg(IMYA_FAJLA1));
		return OTHER_FAILURE;
	}
	QByteArray ba1 = file1.readAll();
	file1.close();

	if (!IMYA_FAJLA2.contains(QRegExp("^\\w\\:.*")))
		IMYA_FAJLA2 = QCoreApplication::applicationDirPath() + "/" + IMYA_FAJLA2;

	QFile file2(IMYA_FAJLA2);
	if (!file2.open(QIODevice::ReadOnly))
	{
		toProtocol(QString("Ошибка чтения файла 2 %2").arg(IMYA_FAJLA2));
		return OTHER_FAILURE;
	}
	QByteArray ba2 = file2.readAll();
	file2.close();

	ba1 = ba1.right(ba1.size() - NOMER);
	ba2 = ba2.right(ba2.size() - NOMER);

	if (ba1.size() != ba2.size())
	{
		toProtocol(QString("Не совпадает размер файлов"));
		return OTHER_FAILURE;
	}


	int cur_CHBN = 0;
	int size_arr = ba1.size();

	for (qint64 itr = 0; itr < size_arr; ++itr)
	{
		if (ba1.at(itr) != ba2.at(itr))
			++cur_CHBN;
	}

	toProtocol(QString("ЧБН %1 (при заданном %2)").arg(cur_CHBN).arg(CHBN));

	res = (cur_CHBN <= CHBN) ? COMPARE_SUCCSES : COMPARE_FAILURE;

	return res;
}


int MApplication::POBIT_SRAVN_KADR_USU(QString IMYA_KADRA, QString ETALON_SHPK, QString ETALON_UPK, int N)
{
	const int COMPARE_SUCCSES = 0, COMPARE_FAILURE = 1, OTHER_FAILURE = 2;//results
	int res = COMPARE_SUCCSES;

	ProcessFrameInf& pfi = bkoi_receiver.getCBKInfDescriptor();

	BKOIInfDescriptor& bkoi_desc = pfi.getBKOIDesc();

	if (!IMYA_KADRA.contains(QRegExp("^\\w\\:.*")))
		IMYA_KADRA = QCoreApplication::applicationDirPath() + "/" + IMYA_KADRA;

	QFile file(IMYA_KADRA);
	if (!file.open(QIODevice::ReadOnly))
	{
		toProtocol(QString("Ошибка чтения файла %1").arg(IMYA_KADRA));
		return OTHER_FAILURE;
	}
	QByteArray ba = file.readAll();
	file.close();

	QLinkedList<VideoCadrInfo*> tmp_vect;
	QString tmp_str = "";
	if (!bkoi_desc.checkVideoInfAndConvert(ba, tmp_str, tmp_vect))
	{
		toProtocol(QString("Ошибка преобразования файла %1").arg(IMYA_KADRA));
		return OTHER_FAILURE;
	}

	const int q10_head = bkoi_desc.getQ10HeaderSize();
	foreach(const VideoCadrInfo* vci, tmp_vect)
	{
		bool is_shpk = vci->type.contains("SPK");

		QByteArray header;
		VideoCadrInfo et_inf;
		if (!BKOIMath::fileQ10ToVideoInf(is_shpk ? ETALON_SHPK : ETALON_UPK, header, et_inf))
		{
			toProtocol(QString("Ошибка чтения файла %1").arg(is_shpk ? ETALON_SHPK : ETALON_UPK));
			res = OTHER_FAILURE;
			continue;
		}

		if (vci->array_video.size() != et_inf.array_video.size())
		{
			toProtocol("Размер информации в кадре и в эталоне не совпадает.");
			res = OTHER_FAILURE;
			continue;
		}

		toProtocol(QString("\nАнализ %1\n").arg(is_shpk ? "ШПК" : "УПК"));

		QString ret_str = "";
		//if (vci->compression)   !!!!!!!
		{
			//подсчет и замена запрещенного числа 1023(при сжатии запрещено, т.к. окончания информации считается)
			int count_1023 = std::count(et_inf.array_video.begin(), et_inf.array_video.end(), 1023);
			std::replace(et_inf.array_video.begin(), et_inf.array_video.end(), 1023, 1022);
			if (count_1023)
				ret_str += QString("количество отсчетов со значением 1023 для эталонного кадра(с сжатием) %1\n").arg(count_1023);
		}

		int count_mark = std::count(vci->mask.begin(), vci->mask.end(), 0);
		ret_str += QString("общее количество отсчетов контролируемого кадра %1\n").arg(count_mark);
		ret_str += QString("Режим работы БКОИ %1; Признак сжатия: %2\n")
			.arg(vci->conversion_mode)
			.arg(vci->compression ? "с сжатием" : "без сжатия");

		QString left_border_arr = "Массив левых границ УПК: ";
		for (int i = 0; i < vci->array_left_border.size(); ++i)
			left_border_arr += QString("%1 ").arg(vci->array_left_border[i]);
		left_border_arr += "\n";

		int correct_count = 0, err_count = 0;
		for (int i = 0, end = vci->mask.size(); i < end; ++i)
		{
			if (!vci->mask[i])
			{
				quint16 et = et_inf.array_video[i];
				quint16 val = vci->array_video[i];
				err_count += (et != val);
			}
		}
		correct_count = count_mark - err_count;

		ret_str += QString("количество совпавших отсчетов %1\n").arg(correct_count);
		ret_str += QString("количество несовпавших отсчетов %1").arg(err_count);
		if (err_count > N)
			res = COMPARE_FAILURE;

		toProtocol(ret_str);
	}
	bkoi_desc.clearVideoInf();

	return res;
}

int MApplication::PREOBRAZ_KADR_V_KU10_USU(QString IMYA_VX_DIR, QString IMYA_VYX_DIR)
{
	return PREOBRAZ_KADR_V_KU10_With_Max_Limit(IMYA_VX_DIR, IMYA_VYX_DIR, -1);
}
