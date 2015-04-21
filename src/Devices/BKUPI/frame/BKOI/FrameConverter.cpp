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

const QLinkedList<VideoCadrInfo*>& FrameConverter::getVideoInfVect() const
{
	return kadr_struct.getVideoInf();
}

void FrameConverter::setPSPRemoveFlag(bool flag)
{
	kadr_struct.setRemovePSP(flag);
}

bool FrameConverter::checkDirPath(QString& path)
{
	path.trimmed();
	if(path.isEmpty())
		path = QCoreApplication::applicationDirPath();
			
	if(!path.contains(QRegExp("^\\w\\:.*")))
		path = QCoreApplication::applicationDirPath() + ((path.at(0) != '/') ? "/"  : "") + path;
			
	return QFileInfo(path).exists();
}

bool FrameConverter::setMode(QString _mode)
{
	struct  
	{
		QString operator() (QString mode, ResourceLoader& res_loader)
		{
			QTextCodec* codec = QTextCodec::codecForName("UTF-8");
			int mode_num = (mode == "ПИ15") ? 15 : 8;
			QString path = QString("ikadr%1.xml").arg(mode_num);
			QString res_data_str = "";
			if(checkDirPath(path))
			{
				QFile file(path);
				file.open(QIODevice::ReadOnly | QIODevice::Text);
				res_data_str = file.readAll();
				file.close();
			}
			else
				res_data_str = codec->fromUnicode(static_cast<const char*>(
				res_loader.GetResourcePtr(QString("IDR_BKOI_IK%1").arg(mode_num).toStdWString().c_str(), 
										  QString("BKOI_IK%1").arg(mode_num).toStdWString().c_str())
				));
			return res_data_str;
		}
	} readParams;

	if(mode == _mode)
		return true;

	if((_mode != "ПИ8") && (_mode != "ПИ15")) 
		return false;

	ResourceLoader res_loader;
	///QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
	
		
	mode = _mode;

	kadr_struct = KadrStruct(readParams(mode, res_loader));

	return true;
}