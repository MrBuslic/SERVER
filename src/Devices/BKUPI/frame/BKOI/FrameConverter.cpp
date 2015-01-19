#include "FrameConverter.h"
#include <ResManager.h>
#include <qtextcodec.h>
#include <QTextStream>

bool FrameConverter::CadrAnalysis(const QByteArray& ba, QString& res_str, 
	int inf_types, int ti_types)
{
	kadr_struct.clear();
	//Создаем переменные для получения результатов преобразования
	QString error_string = "", result_string = "";
	bool res = kadr_struct.GetAnalysisResult(ba, result_string, error_string, inf_types, ti_types);
	//Записываем итоговый результат анализа
	res_str = res ? "Нет ошибок анализа.\n" + result_string 
				  : "Есть ошибки анализа.\n Ошибки:\n" + error_string;
	return res;
}

//Процедура анализа файлов
bool FrameConverter::CadrAnalysis(const QString& fileName, QString& res_str, 
	int inf_types, int ti_types)
{
	kadr_struct.clear();

	QString fname = QDir::toNativeSeparators(fileName);
	if(!fname.contains(QDir::separator()))
		fname = QCoreApplication::applicationDirPath() + "/" + fname;

	QFile file(fname);
	if(!file.exists())
	{
		res_str =  QString("Ошибка: файл %1 не существует").arg(fname);
		return false;
	}
	if(!file.open(QIODevice::ReadOnly))
	{
		res_str = QString("Ошибка при открытие файла %1").arg(fname);
		return false;
	}
	QByteArray ba = file.readAll();
	file.close();
	QString error_string = "", result_string = "";
	//Проводим анализ выбранного кадрового файла
	bool res = kadr_struct.GetAnalysisResult(ba, result_string, error_string, inf_types, ti_types);
	//Записываем итоговый результат анализа
	res_str = res ? "Нет ошибок анализа." + result_string 
				  : "Есть ошибки анализа." + error_string;
	return res;
}

const QVector<VideoCadrInfo*>& FrameConverter::getVideoInfVect() const
{
	return kadr_struct.getVideoInf();
}

void FrameConverter::setPSPRemoveFlag(bool flag)
{
	kadr_struct.setRemovePSP(flag);
}

bool FrameConverter::setMode(QString _mode)
{
	if((_mode != "ПИ8") && (_mode != "ПИ15")) 
		return false;

	if(_mode == mode)
		return true;

	ResourceLoader res_loader;
	///QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
	QTextCodec* codec = QTextCodec::codecForName("UTF-8");
		
	mode = _mode;

	if(mode == "ПИ15")
	{
		QString res_data_str = codec->fromUnicode(static_cast<const char*>(res_loader.GetResourcePtr(L"IDR_BKOI_IK15", L"BKOI_IK15")));
		if (res_data_str.isEmpty())
			return false;

		kadr_struct = KadrStruct(res_data_str);
	}
	else
	{
		QString res_data_str = codec->fromUnicode(static_cast<const char*>(res_loader.GetResourcePtr(L"IDR_BKOI_IK8", L"BKOI_IK8")));
		if (res_data_str.isEmpty())
			return false;

		kadr_struct = KadrStruct(res_data_str);
	}
	return true;
}