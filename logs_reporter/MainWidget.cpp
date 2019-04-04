#include "MainWidget.h"
#include <QListView>
#include <QFileSystemModel>
#include <QFileDialog>
#include <qdir.h>
#include <qdatetime.h>
#include <QTextCodec>
#include <windows.h>

#include "zip.h"

LogRWidget::LogRWidget()
{
	setWindowTitle("Архиватор логов");
	QVBoxLayout* v_main = new QVBoxLayout(this);
	QGridLayout* btn_layout = new QGridLayout(this); 

	btn_layout->addWidget(open_button, 0, 0);
	btn_layout->addWidget(save_button, 0 , 1);

	zp_name = new QTextEdit(this);
	zp_name->setFixedHeight(25);
	list_view = new QListWidget(this);
	v_main->addLayout(btn_layout);
	v_main->addWidget(name_z);
	v_main->addWidget(zp_name);
	v_main->addWidget(fllist);
	v_main->addWidget(list_view);

	
	logs = new QTextEdit(this);
	logs->setFixedHeight(150);
	v_main->addWidget(log_l);
	v_main->addWidget(logs);

	currentDir = QDir("D:\\Архив\\Журнал и протокол\\");

	load_prots();
	
	connect(open_button, &QPushButton::clicked, this, &LogRWidget::opendir);
	connect(save_button, &QPushButton::clicked, this, &LogRWidget::savelogs);
}

LogRWidget::~LogRWidget()
{

}

void LogRWidget::opendir()
{
	QString directory = QFileDialog::getExistingDirectory(this,
		tr("Find Files"), "D:\\Архив\\Журнал и протокол\\");

	
	currentDir = QDir(directory);

	
	load_prots();
}

void LogRWidget::load_prots()
{
	QStringList files;
	QString fileName = "Протокол*.txt";
	files = currentDir.entryList(QStringList(fileName),
		QDir::Files | QDir::NoSymLinks, QDir::Time);
	if (files.isEmpty())
	{
		logs->append("В данной папке нет протоколов");
		empty_dir = true;
		return;
	}
	empty_dir = false;
	for (int i = 0; i < files.size(); ++i)
	{
		QFile file(currentDir.absoluteFilePath(files[i]));
		//QDateTime	ftime = QFileInfo(file).lastModified();
	}
	QListWidgetItem* litem = 0;
	list_view->clear();
	logs->clear();
	foreach(QString fstr, files)
	{

		litem = new QListWidgetItem(fstr, list_view);

	}
}

void LogRWidget::savelogs()
{
	logs->clear();

	QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
	if (empty_dir)
	{
		logs->append("Сперва выберите папку");
		return;
	}
	if (!list_view->isItemSelected(list_view->currentItem()))
		{
			logs->append("Выберите протокол");
			return;
		}
	protname = list_view->currentItem()->text();
	if(zp_name->toPlainText().isEmpty())
		{ 
			logs->append("Введите название для архива");
			return;
		}
	logs->append(protname);
	//подготовка для создания архива
	std::wstring zip_name = zp_name->toPlainText().toStdWString();
	std::wstring zip_path = std::wstring(L"D:\\logs_for_44\\") + zip_name + std::wstring(L".zip");
	HZIP hz = CreateZip(zip_path.c_str(), "");
	//Добавить выбранный протокол в архив
	std::wstring w_prot = UTF8ToWide(QString(currentDir.absoluteFilePath(protname)).toStdString());
	ZipAdd(hz, L"Protocol.txt", w_prot.c_str());
	logs->append("Файл " + protname+ " добавлен в архив");
	//добавить соответствующий журнал в архив
	QString tmpfstr;
	tmpfstr = get_logs(currentDir.absolutePath(), QString("Журнал*.txt").toUtf8());
	ZipAdd(hz, L"Zhournal.txt", QString(currentDir.absoluteFilePath(tmpfstr)).toStdWString().c_str());
	logs->append("Файл " + tmpfstr + " добавлен в архив");
	

	
	//Добавить логи клиента в архив
	tmpfstr = get_logs("D:\\logs\\", "client*.log");
	ZipAdd(hz, tmpfstr.toStdWString().c_str(), QString("D:\\logs\\" + tmpfstr).toStdWString().c_str());
	logs->append("Файл " + tmpfstr + " добавлен в архив");

	//Добавить логи сервера 1 в архив
	tmpfstr = get_logs("R:\\logs\\", "com*.log");
	ZipAdd(hz, tmpfstr.toStdWString().c_str(), QString("R:\\logs\\" + tmpfstr).toStdWString().c_str());
	logs->append("Файл " + tmpfstr + " добавлен в архив");

	//Добавить логи сервера 2 в архив
	tmpfstr = get_logs("S:\\logs\\", "com*.log"); //для клиента
	ZipAdd(hz, tmpfstr.toStdWString().c_str(), QString("S:\\logs\\" + tmpfstr).toStdWString().c_str());
	logs->append("Файл " + tmpfstr + " добавлен в архив");

	//Добавить логи монитора в архив
	tmpfstr = get_logs("T:\\logs\\", "com*.log"); //для клиента
	ZipAdd(hz, tmpfstr.toStdWString().c_str(), QString("T:\\logs\\" + tmpfstr).toStdWString().c_str());
	logs->append("Файл " + tmpfstr + " добавлен в архив");

	//Добавить кадровый журнал в архив
	tmpfstr = get_logs("Y:\\Program Files (x86)\\Cometa\\СПО МКПА МЦА\\Кадровый сервер\\frames_inf\\", "кадр_инф*.txt"); //для клиента
	ZipAdd(hz, L"Kadr_inf.txt", QString("Y:\\Program Files (x86)\\Cometa\\СПО МКПА МЦА\\Кадровый сервер\\frames_inf\\" + tmpfstr).toStdWString().c_str());
	logs->append("Файл " + tmpfstr + " добавлен в архив");

	//Добавить логи кадрового сервера в архив
	tmpfstr = get_logs("P:\\logs\\", "com*.log"); //для клиента
	ZipAdd(hz, tmpfstr.toStdWString().c_str(), QString("P:\\logs\\" + tmpfstr).toStdWString().c_str());
	logs->append("Файл " + tmpfstr + " добавлен в архив");

	//Добавить логи сервера кпа-мч в архив
	tmpfstr = get_logs("P:\\logs\\", "kpa*.log"); //для клиента
	ZipAdd(hz, tmpfstr.toStdWString().c_str(), QString("P:\\logs\\" + tmpfstr).toStdWString().c_str());
	logs->append("Файл " + tmpfstr + " добавлен в архив");

	//Добавить логи сервера МБК07 в архив
	tmpfstr = get_logs("P:\\logs\\", "MBK*.log"); //для клиента
	ZipAdd(hz, tmpfstr.toStdWString().c_str(), QString("P:\\logs\\" + tmpfstr).toStdWString().c_str());
	logs->append("Файл " + tmpfstr + " добавлен в архив");









	CloseZip(hz);
	logs->append("Архив создан в папке d:\\logs_for_44");
}

#include <qapplication.h>

QString LogRWidget::get_logs(QString log_path, QString type_app)
{
	//получаем время создания протокола
	QApplication::processEvents();
	QFile file(currentDir.absoluteFilePath(protname));
	QDateTime current_prot_time = QFileInfo(file).birthTime();

	//получаем список логов
	QDir currentlogDir = QDir(log_path);
	QStringList log_files;
	QString fileName = type_app;
	log_files = currentlogDir.entryList(QStringList(fileName),
	QDir::Files | QDir::NoSymLinks, QDir::Time);
	//полчаем время создания первого попавшегося лога (поискать решение по сортировке или фильтрации при выборе файлов)
	QFile first_log_file(currentlogDir.absoluteFilePath(log_files[0]));
	QDateTime min_log_time = QFileInfo(first_log_file).birthTime();
	QString result_log = log_files[0];
	current_prot_time = current_prot_time.addSecs(10);


	foreach (QString fstr, log_files)
	{
		QDateTime tmp_log_time = QFileInfo(currentlogDir.absoluteFilePath(fstr)).birthTime();

		result_log = fstr;

		if (current_prot_time >= tmp_log_time)
		{
			break;
		}

		
	}


	return result_log;

}



std::wstring LogRWidget::UTF8ToWide(const std::string &utf8) {
	if (utf8.length() == 0) {
		return std::wstring();
	}

	// compute the length of the buffer we'll need
	int charcount = MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, NULL, 0);

	if (charcount == 0) {
		return std::wstring();
	}

	// convert
	wchar_t* buf = new wchar_t[charcount];
	MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, buf, charcount);
	std::wstring result(buf);
	delete[] buf;
	return result;
}