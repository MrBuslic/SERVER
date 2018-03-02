#include "application.h"
#include "BKOIReceiver.h"


bool readGMatrix(QString& fname, QByteArray& g_ba, QString& err)
{
	err.clear();
	if (fname.isEmpty())
	{
		err = "КОнтроль без учета \"гасящего\" кадра: имя файла не задано";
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



int MApplication::KONTROL_SI_BAO(QString IMYA_DIR, QString ET_SHPK, QString ET_UPK, double MO_POGRESH, double SKO_POGRESH, QString IMYA_FAJLA_GAS)
{

	int res = SUCCESS;

	struct
	{
		int operator() (QString& path, MApplication* app)
		{
			if (!FrameConverter::checkDirPath(path))
				app->toProtocol(QString("Ошибка: директория %1 не существует").arg(path));

			return QDir(path).entryList(QStringList() << QString("*.q10"),
				QDir::NoDotAndDotDot | QDir::Files).count();
		}
	} checkEtDir;

	ProcessFrameInf& pfi = bkoi_receiver.getCBKInfDescriptor();

	BKOIInfDescriptor& bkoi_desc = pfi.getBKOIDesc();

	if (!FrameConverter::checkDirPath(IMYA_DIR))
	{
		toProtocol(QString("Ошибка: директория %1 не существует").arg(IMYA_DIR));
		return LOGIC_ERROR;
	}

	//Формирование G матрицы для рассчета гасящей и для формирования маски
	QByteArray g_ba;
	QString err_str = "";
	if (!readGMatrix(IMYA_FAJLA_GAS, g_ba, err_str))
		toProtocol(err_str);

	QString q10_path = getPathForQ10Files(IMYA_DIR);

	QStringList msg_list;

	bool flag_shpk = !ET_SHPK.trimmed().isEmpty();
	bool flag_upk = !ET_UPK.trimmed().isEmpty();

	if (!flag_shpk && !flag_upk)
	{
		toProtocol("Ошибка: директории с эталонами для ШПК и УПК не заданы");
		return LOGIC_ERROR;
	}

	bool tmp_res = true;
	int spk_count = flag_shpk ? checkEtDir(ET_SHPK, this) : 0;
	int upk_count = flag_upk ? checkEtDir(ET_UPK, this) : 0;

	if (!spk_count && !upk_count)
	{
		toProtocol("Ошибка: отсутствуют эталоны для ШПК и УПК - контроль невозможен");
		return LOGIC_ERROR;
	}

	if (spk_count > 0)
	{
		msg_list.push_back("---------------------------------------------------ШПК---------------------------------------------------");
		bkoi_desc.switchFrameParams("SPK");
		tmp_res = bkoi_desc.calcMath(q10_path, ET_SHPK, "SPK", MO_POGRESH, SKO_POGRESH, g_ba, msg_list);

	}
	g_ba.clear();

	if (upk_count > 0)
	{
		msg_list.push_back("---------------------------------------------------УПК---------------------------------------------------");
		bkoi_desc.switchFrameParams("UPK");
		tmp_res &= bkoi_desc.calcMath(q10_path, ET_UPK, "UPK", MO_POGRESH, SKO_POGRESH, g_ba, msg_list);
	}

	if (!tmp_res)
	{
		msg_list.push_back(QString("\nСостояние канала ШПК/УПК БАО и тракта передачи информации "\
			"для этого канала %1исправно").arg(tmp_res ? "" : "не "));

		res = LOGIC_ERROR;
	}

	foreach(const QString& msg, msg_list)
		toProtocol(msg);

	return res;
}

int MApplication::KONTROL_BAO_DEFEKT(QString IMYA_DIR, QVariantList D_SHPK1, QVariantList D_UPK1, int STOLB, int STR, int AMP, QString IMYA_FAJLA_GAS)
{
	int res = SUCCESS;
	struct
	{
		QVector<BKOI_D_val> operator()(const QVariantList& D)
		{
			QVector<BKOI_D_val> d_vect;
			for (int i = 0; i < D.count(); ++i)
			{
				int x = D[i].toInt();
				int y = (D.count() > i + 1) ? D[++i].toInt() : 0;
				quint16 A = (D.count() > i + 1) ? D[++i].toUInt() : 0;
				d_vect.push_back(BKOI_D_val(x, y, A));
			}
			return d_vect;
		}
	}convertQVariantLisToBKOIVect;

	if (!FrameConverter::checkDirPath(IMYA_DIR))
		throw std::logic_error(QString("Ошибка: директория %1 не существует")
		.arg(IMYA_DIR).toLocal8Bit());

	QByteArray g_ba;
	QString err_str = "";
	if (!readGMatrix(IMYA_FAJLA_GAS, g_ba, err_str))
		toProtocol(err_str);

	ProcessFrameInf& pfi = bkoi_receiver.getCBKInfDescriptor();

	BKOIInfDescriptor& bkoi_desc = pfi.getBKOIDesc();
	bkoi_desc.setDefectParams(STOLB, STR, AMP);

	QString q10_path = getPathForQ10Files(IMYA_DIR);

	QStringList msg_list;
	int NO_SPK = 0, NO_UPK = 0;
	if (D_SHPK1.count() > 0)
	{
		msg_list.push_back("-------------------------------------ШПК-------------------------------------");
		QVector<BKOI_D_val> BKOI_SHPK_vect = convertQVariantLisToBKOIVect(D_SHPK1);
		bkoi_desc.switchFrameParams("SPK");
		NO_SPK = bkoi_desc.calcDefectNew(BKOI_SHPK_vect, q10_path, "SPK", msg_list, g_ba);
	}

	g_ba.clear();
	if (D_UPK1.count() > 0)
	{
		msg_list.push_back("-------------------------------------УПК-------------------------------------");
		QVector<BKOI_D_val> BKOI_SHPK_vect = convertQVariantLisToBKOIVect(D_UPK1);
		bkoi_desc.switchFrameParams("UPK");
		NO_SPK = bkoi_desc.calcDefectNew(BKOI_SHPK_vect, q10_path, "UPK", msg_list, g_ba);
	}

	foreach(const QString& msg, msg_list)
		toProtocol(msg);

	if (NO_SPK || NO_UPK)
		res = LOGIC_ERROR;

	return res;
}
int MApplication::PREOBRAZ_KADR_V_KU10_BKOI(QString IMYA_VX_DIR, QString IMYA_VYX_DIR)
{
	return PREOBRAZ_KADR_V_KU10_With_Max_Limit(IMYA_VX_DIR, IMYA_VYX_DIR, -1);
}
int MApplication::POBIT_SRAVN_KADR_BKOI(QString IMYA_KADRA, QString ETALON_SHPK, QString ETALON_UPK, int N)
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
		toProtocol(QString("Ошибка преобразования файла %1\n %2").arg(IMYA_KADRA).arg(tmp_str));
		return OTHER_FAILURE;
	}

	const int q10_head = bkoi_desc.getQ10HeaderSize();
	foreach(const VideoCadrInfo* vci, tmp_vect)
	{
		bool is_shpk = vci->type.contains("SPK");

		QByteArray header;
		QVector<quint16> et_vect;
		if (!BKOIMath::fileQ10ToWordVect(is_shpk ? ETALON_SHPK : ETALON_UPK, header, et_vect))
		{
			toProtocol(QString("Ошибка чтения файла %1").arg(is_shpk ? ETALON_SHPK : ETALON_UPK));
			res = OTHER_FAILURE;
			continue;
		}

		toProtocol(QString("\nАнализ %1\n").arg(is_shpk ? "ШПК" : "УПК"));

		QString ret_str = "";
		//if (vci->compression)   !!!!!!!
		{
			//подсчет и замена запрещенного числа 1023(при сжатии запрещено, т.к. окончания информации считается)
			int count_1023 = std::count(et_vect.begin(), et_vect.end(), 1023);
			std::replace(et_vect.begin(), et_vect.end(), 1023, 1022);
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
				quint16 et = et_vect[i];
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