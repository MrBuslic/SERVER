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
	if (argc == 1)
	{
		change_to_fast("common.h", "{e05be27a-d9b9-4898-9589-5008b0cbed55}", "#define FAST_CONNECT_MONITOR");
		change_to_fast("comapp1.h", "{b50a71db-c4a7-4551-8d14-49983566afee}", "#define FAST_CONNECT_SERVER");
		change_to_fast("comapp2.h", "{3158df8d-954e-407f-a6ab-ae135f387102}", "#define FAST_CONNECT_SERVER");
		change_to_fast("comapp3.h", "{91451cb3-370d-4f9e-a559-f76d67a6b990}", "#define FAST_CONNECT_SERVER");
		change_to_fast("bto_srv.h", "{f9a1dba0-c063-40ea-ad42-b106cb450d57}", "#define FAST_CONNECT_SERVER");
		change_to_fast("MBK07.h", "{b50292b7-c942-4fdc-ab73-817a971a2ea0}", "#define FAST_CONNECT_MBK07");
		change_to_fast("kpa_mch2.h", "{064c00c3-4c62-434d-887d-654dbc3e5e93}", "#define FAST_CONNECT_SERVER");
		
	}
	else
	{
		if (!strcmp("common", argv[1]))
			change_to_fast("common.h", "{e05be27a-d9b9-4898-9589-5008b0cbed55}", "#define FAST_CONNECT_MONITOR");
		if (!strcmp("comapp1", argv[1]))
			change_to_fast("comapp1.h", "{b50a71db-c4a7-4551-8d14-49983566afee}", "#define FAST_CONNECT_SERVER");
		if (!strcmp("comapp2", argv[1]))
			change_to_fast("comapp2.h", "{3158df8d-954e-407f-a6ab-ae135f387102}", "#define FAST_CONNECT_SERVER");
		if (!strcmp("comapp3", argv[1]))
			change_to_fast("comapp3.h", "{91451cb3-370d-4f9e-a559-f76d67a6b990}", "#define FAST_CONNECT_SERVER");
		if (!strcmp("bto_srv", argv[1]))
			change_to_fast("bto_srv.h", "{f9a1dba0-c063-40ea-ad42-b106cb450d57}", "#define FAST_CONNECT_SERVER");
		if (!strcmp("MBK07", argv[1]))
			change_to_fast("MBK07.h", "{b50292b7-c942-4fdc-ab73-817a971a2ea0}", "#define FAST_CONNECT_MBK07");
		if (!strcmp("kpa_mch2", argv[1]))
			change_to_fast("kpa_mch2.h", "{064c00c3-4c62-434d-887d-654dbc3e5e93}", "#define FAST_CONNECT_SERVER");

	}
	return 0;
}
