#include <windows.h>
#include <QFile>
#include <QString>
#include <QStringList>
#include <QTextSTream>

void change_to_fast(QString file_name, QString str_to_find, QString str_to_replace)
{
	QFile file(file_name);
	if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
		return;
	QTextStream in(&file);
	QStringList tmp_list  = in.readAll().split("\n");
	for (QStringList::iterator itr = tmp_list.begin(); itr != tmp_list.end(); itr++)
	{
		if (itr->contains(str_to_find))
		{  
			*itr = str_to_replace;
			break;
		}
	}
	file.close();
	if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
		return;
	file.write(tmp_list.join("\n").toLatin1());
}

int main(int argc, char** argv)
{
	change_to_fast("common.h", "{e05be27a-d9b9-4898-9589-5008b0cbed55}", "#define FAST_CONNECT_MONITOR");
	return 0;
}
