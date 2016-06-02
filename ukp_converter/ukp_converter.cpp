#include <windows.h>
#include <QFile>
#include <QString>
#include <QStringList>
#include <QTextSTream>
#include <QTextCodec>
#include <QTime>

int main(int argc, char** argv)
{
//	QTextCodec::setCodecForCStrings(QTextCodec::codecForName("UTF-8"));
	//QTextCodec::setCodecForTr(QTextCodec::codecForName("UTF-8"));
	QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
	QFile in_file("e:/ukp_raw.txt");
	QFile* out_file = new QFile("e:/ukp_data0.js");
	if (!in_file.open(QIODevice::ReadOnly | QIODevice::Text))
		return 1;

	if (!out_file->open(QIODevice::WriteOnly | QIODevice::Text))
		return 1;
	
	QTextStream in(&in_file);
	QTextStream* out = new QTextStream(out_file);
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
	//for (QStringList::iterator itr = tmp_list.begin(); itr != tmp_list.end(); itr++)
	while(true)
	{
		itr = in.readLine();
		if (itr.startsWith("216426:"))
			file_started = true;
		if (!file_started)
			continue;
		if (itr.startsWith("24898397:"))
			break;
		if (itr.contains("Шаг БВ"))
		{
			QString tmp_tmp_str = itr.right(itr.length() - itr.indexOf("№")-1);
			cur_bv = tmp_tmp_str.left(tmp_tmp_str.indexOf(",")).toInt();
			time_add = 0;
			//out << cur_bv << "\n";
		}
		if (itr.contains("адреса 27/3 "))
		{
			if (new_arr)
			{
				tmp_str = "ЗАДАТЬ_ДАННЫЕ_ИМИТ_УКП(\"ИМ\",\""+QTime(0,0,0,0).addSecs(cur_bv*4+time_add).toString("hh:mm:ss")+"\",[";
			}
			tmp_itr = in.readLine();
			QStringList tmp_list = tmp_itr.split(" ", QString::SkipEmptyParts);
			for (int ii = 0; ii < tmp_list.count(); ii++, i++)
				if (!new_arr || (ii > 2))
					tmp_str += QString("[%1, 0x%2], ").arg(i+1).arg(tmp_list[ii]);
			tmp_itr = in.readLine();
			tmp_list = tmp_itr.split(" ", QString::SkipEmptyParts);
			for (int ii = 0; ii < tmp_list.count(); ii++, i++)
				tmp_str += QString("[%1, 0x%2], ").arg(i+1).arg(tmp_list[ii]);
			new_arr = false;
			if (itr.contains("/3 28 сл."))
			{
				tmp_str.chop(2);
				tmp_str += "]);";
				*out << tmp_str << "\n";
				new_arr = true;
				time_add++;
				strs++;
				if (strs%1000 == 0)
				{
					out_file->close();
					delete out_file;
					out_file = new QFile(QString("e:/ukp_data%1.js").arg(strs/1000));
					if (!out_file->open(QIODevice::WriteOnly | QIODevice::Text))
						return 1;
	
					out = new QTextStream(out_file);
				}
				i=0;
			}
		}
	}
	in_file.close();
	out_file->close();
	
	
	return 0;
}
