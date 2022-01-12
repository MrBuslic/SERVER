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

int MApplication::KONTROL_SP_TEST_BKOI(QString IMYA_DIR, QString REZHIM,
	int STR_NACH, int STR_KON, int CHBN, QVariantList ETALON1, int TAKT)
{

	if (REZHIM.isEmpty() || (REZHIM == "ВТФ"))
		throw std::logic_error("Режим приема МКПА не ПИ15 и не ПИ8. "
		"Контроль невозможен.");

	int res = SUCCESS;
	int must_miss = 1;
	QString cur_mode = "";
	int frame_count = 0;
	QList<int> par_rez = FrameParams().getParams().value(REZHIM, QList<int>());

	

	if ((STR_NACH > STR_KON) || (STR_NACH < par_rez[2]) || (STR_KON > par_rez[2] + par_rez[3] - 1))
		throw std::logic_error((QString("Ошибка: номера строк не соотвествуют режиму приема. ") +
		"Заданные - нач. %1 кон. %2 , требуемые - нач. %3 кон. %4")
		.arg(STR_NACH)
		.arg(STR_KON)
		.arg(par_rez[2])
		.arg(par_rez[2] + par_rez[3] - 1)
		.toStdString());
	if ((TAKT >= (par_rez[5] + par_rez[4] - 1)) || (TAKT < 0))
		throw std::logic_error((QString("Параметр смещения %1 не соотвествует допустимому ") +
		"диапазону от 0 до %2 ").arg(TAKT).arg(par_rez[5] + par_rez[4] - 1).toStdString());

	if (ETALON1.isEmpty())
		throw std::logic_error("Ошибка: массив эталонов пуст");

	int cur_CHBN = 0, five_errors_byte = 0, bytes_in_str = par_rez[1];
	int cur_CHByteN = 0;
	if (!FrameConverter::checkDirPath(IMYA_DIR))
		throw std::logic_error(QString("Ошибка: директория %1 не существует").arg(IMYA_DIR).toLocal8Bit());

	QFileInfo dir_info(IMYA_DIR);
	QStringList frames;
	bool is_dir = false;
	if (dir_info.isFile())
		frames << IMYA_DIR;
	else
	{
		frames = dir_info.dir().entryList(QStringList() << QString("*frame*.bin"),
			QDir::NoDotAndDotDot | QDir::Files);
		is_dir = true;
	}
	int frame_num = 0;
	foreach(QString f_name, frames)
	{
		frame_num++;
		QFile file(is_dir ? QString("%1/%2").arg(dir_info.dir().absolutePath()).arg(f_name) : f_name);
		if (!file.open(QIODevice::ReadOnly))
		{
			toProtocol(QString("Ошибка чтения файла %1").arg(file.fileName()));
			continue;
		}

		QByteArray ba = file.readAll();
		file.close();

		if (ba.isEmpty())
			throw std::logic_error(QString("Ошибка: открытия файла %1").arg(f_name).toLocal8Bit());

		QByteArray vals;


		for (int j = STR_NACH; j <= STR_KON; ++j)
			vals += ba.mid((j-1) * par_rez[1] + par_rez[4] - 1 + ((j == STR_NACH) ? TAKT : 0), par_rez[5]);

		int ind = TAKT, et_ind = 0;
		for (auto itr(vals.begin()), end(vals.end()); itr != end; ++itr, ++ind, ++et_ind)
		{
			if (ind == par_rez[5])
				ind = 0;

			if (et_ind == ETALON1.count())
				et_ind = 0;

			std::bitset<8> val = *itr;
			std::bitset<8> et = BYTE(ETALON1[et_ind].toUInt());
			int tmp = (et ^ val).count();
			if (tmp)
			{
				cur_CHBN += tmp;
				cur_CHByteN++;
				if (five_errors_byte++ < 10)
					toProtocol(QString("Кадр %1, Строка %2, Байт %3 принято 0x%4 "\
					"эталон(№%5) 0x%6 несовпадение бит данных")
					.arg(frame_num)
					.arg(int(std::distance(vals.begin(), itr) / par_rez[5]) + STR_NACH)
					.arg(ind + par_rez[4]+par_rez[26]).arg(val.to_ulong(), 2, 16, QChar('0'))
					.arg(et_ind+1)
					.arg(et.to_ulong(), 2, 16, QChar('0'))
					);
			}
		}
	}
	
	if (cur_CHBN > CHBN)
		throw std::logic_error(QString("Превышено допустимое ЧБН (%1 (%2 байт) вместо %3)")
		.arg(cur_CHBN)
		.arg(cur_CHByteN)
		.arg(CHBN).toStdString().c_str());

	return res;
}

int MApplication::KONTROL_SP_TEST_BKOI_FAJL(QString IMYA_DIR, QString REZHIM,
	int STR_NACH, int STR_KON, int CHBN, QString IMYA_FAJLA, int TAKT)
{
	int res = SUCCESS;

	if (IMYA_FAJLA.isEmpty())
		throw std::logic_error("Ошибка: пустое имя файла");
	QString path = IMYA_FAJLA;
	if (!path.contains(QRegExp("^\\w\\:.*")))
		path = QString("%1/%2").arg(QCoreApplication::applicationDirPath())\
		.arg(path);
	QFile file(path);
	if (!file.exists())
		throw std::logic_error("Ошибка: файл не существует");

	if (!file.open(QIODevice::ReadOnly))
		throw std::logic_error("Ошибка открытия файла");

	if (file.size() > 0xA00000)
		throw std::logic_error("Ошибка: размер файла эталона не может превышать"
		" 10 мегабайт");
	QByteArray ba = file.readAll();
	file.close();

	QVariantList vals;
	std::copy(ba.begin(), ba.end(), std::back_inserter(vals));

	return KONTROL_SP_TEST_BKOI(IMYA_DIR, REZHIM, STR_NACH,
		STR_KON, CHBN, vals, TAKT);
}

int MApplication::KONTROL_SI_SPO_BO(QString IMYA_DIR, QVariantList ETALON1)
{
	int res = SUCCESS;

	QString cur_mode = bkoi_receiver.getMode();

	if (cur_mode.isEmpty() || (cur_mode == "ВТФ"))
		throw std::logic_error("Режим приема МКПА не ПИ15 и не ПИ8. Контроль невозможен.");

	if (!FrameConverter::checkDirPath(IMYA_DIR))
		throw std::logic_error(QString("Ошибка: директория %1 не существует").arg(IMYA_DIR).toLocal8Bit());

	QDir dir(IMYA_DIR);
	foreach(QString f_name, dir.entryList(QStringList() << QString("*frame*.bin"),
		QDir::NoDotAndDotDot | QDir::Files)
		)
	{
		QFile file(QString("%1/%2").arg(dir.absolutePath()).arg(f_name));
		if (!file.open(QIODevice::ReadOnly))
		{
			toProtocol(QString("Ошибка чтения файла %1").arg(file.fileName()));
			continue;
		}

		QByteArray ba = file.readAll();
		file.close();

		if (ba.isEmpty())
			throw std::logic_error(QString("Ошибка: открытия файла %1").arg(f_name).toLocal8Bit());

		ProcessFrameInf& pfi = bkoi_receiver.getCBKInfDescriptor();

		BKOIInfDescriptor& bkoi_desc = pfi.getBKOIDesc();

		QString bkoi_str;
		if (!bkoi_desc.checkTextInf(ba, bkoi_str, TextInfo::R1_INF))
		{
			res = LOGIC_ERROR;
		}
		toProtocol(file.fileName() + "\n" + bkoi_str);
	}

	return res;
}

int MApplication::SRAVN_SI_BKOI(QString FAJL_ETALON, QString PUT_K_KADRAM)
{
	int res = SUCCESS;

	std::vector<std::map<int, MsgParam> > et1;
	std::vector<std::map<int, MsgParam> > et2;
	MsgDataCompareClass mdcc;

	if (FAJL_ETALON != "~")
	{
		if (FAJL_ETALON.trimmed().isEmpty())
			throw std::logic_error("Пустое имя файла эталона");

		if (!FAJL_ETALON.contains(QRegExp("^\\w\\:.*")))
			FAJL_ETALON = QCoreApplication::applicationDirPath() +
			((FAJL_ETALON.at(0) != '/') ? "/" : "") + FAJL_ETALON;

		QFile file(FAJL_ETALON);

		if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
			throw std::logic_error(QString("Невозможно открыть файл %1").arg(FAJL_ETALON).toLocal8Bit());

		mdcc.etalonFromXml(file.readAll(), et1, et2);
		file.close();

		if (et1.empty() && et2.empty())
			throw std::logic_error("Массив целей эталона пуст");


	}

	if (!PUT_K_KADRAM.contains(QRegExp("^\\w\\:.*")))
		PUT_K_KADRAM = QCoreApplication::applicationDirPath() +
		((PUT_K_KADRAM.at(0) != '/') ? "/" : "") + PUT_K_KADRAM;

	QDir dir(PUT_K_KADRAM);
	if (!dir.exists())
		throw std::logic_error(QString("Отсутствует директория %1")
			.arg(PUT_K_KADRAM).toLocal8Bit());


	typedef MessagesData MD;
	QList<int> compare_params = QList<int>() << MD::SHST << MD::DLST
		<< MD::AZST << MD::DAZST
		<< MD::T_OBN << MD::PD;

	typedef MessagesData_2 MD2;
	QList<int> compare_params_2 = QList<int>() << MD2::SHST << MD2::DLST << MD2::T_OBN_S;

	QVector<std::map<int, MsgParam> > tmp_et1;
	tmp_et1 = tmp_et1.fromStdVector(et1);

	QVector<std::map<int, MsgParam> > tmp_et2;
	tmp_et2 = tmp_et2.fromStdVector(et2);


	QStringList files = dir.entryList(QStringList() << "*.bin", QDir::NoDotAndDotDot | QDir::Files);
	int unknown_aims_count = 0, find_aims_count = 0;
	int unknown_aims_count_2 = 0, find_aims_count_2 = 0;

	QTextCodec* codec = QTextCodec::codecForName("CP1251");
	foreach(const QString& fname, files)
	{
		MessagesData msgs_data1;
		MessagesData_2 msgs_data2;
		MessagesData msgs_data_2;
		toProtocol(QString("Обработка файла %1").arg(fname));
		QCoreApplication::processEvents(QEventLoop::EventLoopExec);
		Sleep(1);
		std::string str_std = codec->fromUnicode(dir.absolutePath() + "/" + fname);
		if (catchMessagesFromOneFrame(str_std, &msgs_data1, &msgs_data2))
		{
			toProtocol(QString("Ошибка обработки файла %1").arg(fname));
			res = OTHER_ERROR;
		}



		for (auto itr(msgs_data1.data.begin()), end(msgs_data1.data.end()); itr != end; ++itr)
		{
			toProtocol(QString("Цели 1-го типа:"));

			bool find = false;
			int ind_for_remove = -1;
			for (auto et_itr(tmp_et1.begin()), et_end(tmp_et1.end()); et_itr != et_end; ++et_itr)
			{
				QString cmp_str = mdcc.compareData(compare_params, *et_itr, *itr);
				if (find = cmp_str.isEmpty())
				{
					ind_for_remove = std::distance(tmp_et1.begin(), et_itr);
					break;
				}
			}
			if (!find)
			{
				++unknown_aims_count;
				toProtocol(QString("Обнаружена цель №%1 отсутствующая в эталоне.\nДанные цели: %2").arg(itr->at(MD::N_CEL).i_val)
					.arg(mdcc.msgToString(*itr, compare_params)));
				res = OTHER_ERROR;
			}
			else
			{
				++find_aims_count;
				toProtocol(QString("Обнаружена цель №%1 \nДанные цели: %2").arg(itr->at(MD::N_CEL).i_val)
					.arg(mdcc.msgToString(*itr, compare_params)));
				tmp_et1.remove(ind_for_remove);
			}
		}


		for (auto itr(msgs_data2.data.begin()), end(msgs_data2.data.end()); itr != end; ++itr)
		{
			toProtocol(QString("Цели 2-го типа:"));


			bool find = false;
			int ind_for_remove = -1;
			for (auto et_itr(tmp_et2.begin()), et_end(tmp_et2.end()); et_itr != et_end; ++et_itr)
			{
				QString cmp_str = mdcc.compareData(compare_params_2, *et_itr, *itr);
				if (find = cmp_str.isEmpty())
				{
					ind_for_remove = std::distance(tmp_et2.begin(), et_itr);
					break;
				}
			}
			if (!find)
			{
				++unknown_aims_count_2;
				toProtocol(QString("Обнаружена цель №%1 отсутствующая в эталоне.\nДанные цели: %2").arg(itr->at(MD2::N_CEL).i_val)
					.arg(mdcc.msgToString(*itr, compare_params_2, true)));
				res = OTHER_ERROR;
			}
			else
			{
				++find_aims_count_2;
				toProtocol(QString("Обнаружена цель №%1 \nДанные цели: %2").arg(itr->at(MD2::N_CEL).i_val)
					.arg(mdcc.msgToString(*itr, compare_params_2, true)));
				tmp_et2.remove(ind_for_remove);
			}
		}

	}
	toProtocol("------------------------------------------------------------------------------------");
	toProtocol(QString("Цели 1-го типа:"));
	if (!tmp_et1.isEmpty())
	{
		res = OTHER_ERROR;
		toProtocol("Список целей, которые не были обнаружены:");
		for (auto itr(tmp_et1.begin()), end(tmp_et1.end()); itr != end; ++itr)
		{
			toProtocol(QString("Цель №%1. \nДанные цели: %2").arg((*itr)[MD::N_CEL].i_val)
				.arg(mdcc.msgToString(*itr, compare_params)));
		}
	}

	toProtocol(QString("Отчет по целям: всего - %1; обнаружено - %2; не обнаружено - %3;"\
		" неожидаемых - %4").arg(find_aims_count + unknown_aims_count)
		.arg(find_aims_count)
		.arg(tmp_et1.count())
		.arg(unknown_aims_count));

	toProtocol("------------------------------------------------------------------------------------");
	toProtocol(QString("Цели 2-го типа:"));


	if (!tmp_et2.isEmpty())
	{
		res = OTHER_ERROR;
		toProtocol("Список целей, которые не были обнаружены:");
		for (auto itr(tmp_et2.begin()), end(tmp_et2.end()); itr != end; ++itr)
		{
			toProtocol(QString("Цель №%1. \nДанные цели: %2").arg((*itr)[MD2::N_CEL].i_val)
				.arg(mdcc.msgToString(*itr, compare_params_2, true)));
		}
	}

	toProtocol(QString("Отчет по целям: всего - %1; обнаружено - %2; не обнаружено - %3;"\
		" неожидаемых - %4").arg(find_aims_count_2 + unknown_aims_count_2)
		.arg(find_aims_count_2)
		.arg(tmp_et2.count())
		.arg(unknown_aims_count_2));
	return res;
}

int MApplication::POBIT_SRAVN_FAJLY_BKOI(QString IMYA_FAJLA1, QString IMYA_FAJLA2, int NOMER, int CHBN)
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

int MApplication::KONTROL_STR_GAS(QString IMYA_DIR, QString ETALON)
{
	int res = SUCCESS;
	ProcessFrameInf& pfi = bkoi_receiver.getCBKInfDescriptor();

	BKOIInfDescriptor& bkoi_desc = pfi.getBKOIDesc();

	if (!FrameConverter::checkDirPath(IMYA_DIR))
	{
		toProtocol(QString("Ошибка: директория %1 не существует").arg(IMYA_DIR));
		return LOGIC_ERROR;
	}

	if (!FrameConverter::checkDirPath(ETALON))
	{
		toProtocol(QString("Ошибка: директория %1 не существует").arg(ETALON));
		return LOGIC_ERROR;
	}
	QString q10_path = getPathForQ10Files(IMYA_DIR);

	QString r_dir = IMYA_DIR + "/" + "g_data";
	QDir out_dir(r_dir);
	out_dir.mkpath(r_dir);

	QStringList msg_list;
	msg_list.push_back("Определение состояния БАО и тракта передачи информации "\
		"по \"Гасящему\" импульсу в кадре ШПК БАО");

	bkoi_desc.switchFrameParams("SPK");
	if (!bkoi_desc.extinguishCalcNew(q10_path, out_dir.absolutePath(), ETALON, msg_list))
		res = LOGIC_ERROR;

	foreach(const QString& msg, msg_list)
		toProtocol(msg);

	return res;
}