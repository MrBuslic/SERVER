#include <windows.h>
#include <QFile>
#include <QString>
#include <QStringList>
#include <QTextSTream>
#include <QDataStream>
#include <QTextCodec>
#include <QTime>
#include <QDebug>

int main(int argc, char** argv)
{
//	QTextCodec::setCodecForCStrings(QTextCodec::codecForName("UTF-8"));
	//QTextCodec::setCodecForTr(QTextCodec::codecForName("UTF-8"));
	QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
	QFile in_file("d:/ukp_raw_new.txt");
	QFile* out_file = new QFile("d:/ukp_data.bin");
	if (!in_file.open(QIODevice::ReadOnly | QIODevice::Text))
		return 1;

	if (!out_file->open(QIODevice::WriteOnly))
		return 1;
	
	QTextStream in(&in_file);
	QDataStream out(out_file);
	//QStringList tmp_list  = in.readAll().split("\n");
	int cur_bv = 0;
	int i = 0;
	int strs = 0;
	int time_add = 0;
	bool new_arr = true;
	bool file_started = false;
	QString tmp_str = "";
	QString itr = "";
	QString tmp_itr = "";
	QVariantList tmp_data_list;
	//for (QStringList::iterator itr = tmp_list.begin(); itr != tmp_list.end(); itr++)
	while(true)
	{
		itr = in.readLine();
		if (itr.startsWith("000132:"))//20288923 4:25 || 34822050 11:59
			file_started = true;
		if (!file_started)
			continue;
		if (itr.startsWith("36836852:"))//33141689 7:15 || 36005055 19:15 || 36836852 22:34:44
			break;
		if (itr.contains("Шаг БВ"))
		{
			QString tmp_tmp_str = itr.right(itr.length() - itr.indexOf("№")-1);
			cur_bv = tmp_tmp_str.left(tmp_tmp_str.indexOf(",")).toInt();
			time_add = 0;
			qDebug() << QTime(0, 0, 0, 0).addSecs(cur_bv * 4).toString("hh:mm:ss");
		}
		if (itr.contains("адреса 27/3 "))
		{
			if (new_arr)
			{
				out << (cur_bv * 4 + time_add);
			}
			tmp_itr = in.readLine();
			QStringList tmp_list = tmp_itr.split(" ", QString::SkipEmptyParts);
			for (int ii = 0; ii < tmp_list.count(); ii++, i++)
				if (!new_arr || (ii > 2))
					tmp_data_list << tmp_list[ii].toInt(0, 16);
			tmp_itr = in.readLine();
			tmp_list = tmp_itr.split(" ", QString::SkipEmptyParts);
			for (int ii = 0; ii < tmp_list.count(); ii++, i++)
				tmp_data_list << tmp_list[ii].toInt(0, 16);
			new_arr = false;
			if (itr.contains("/3 28 сл."))
			{
				out << tmp_data_list;
				tmp_data_list.clear();
				new_arr = true;
				time_add++;
				i=0;
			}
		}
	}
	in_file.close();
	out_file->close();
	
	
	return 0;
}
