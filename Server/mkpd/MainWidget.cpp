#include "MainWidget.h"
#include <SearchBox.h>

const QStringList MainWidget::LIST_ITEMS1 = QStringList() << "ПШМ0" << "ПШМ1" << "ПШМ2" << "ПШМ3" << "ПШМ4" << "ПШМ5"
<< "ПШМ6" << "ПШМ7" << "ПШМ8" << "ПШМ9" << "ПШМ10" << "ПШМ11";
const QStringList MainWidget::LIST_ITEMS2 = QStringList() << "МШМ0" << "МШМ1" << "МШМ2" << "МШМ3" << "МШМ4" << "МШМ5"
<< "МШМ6" << "МШМ7" << "МШМ8" << "МШМ9" << "МШМ10" << "МШМ11";

MainWidget::MainWidget(QWidget *parent)
:QMainWindow(parent), table_model(0)
{
	widg = new QWidget(this);
	duration_MK_label = new QLabel("Длительность МК", widg);
	duration_MK_edit = new QLineEdit(widg);
	duration_MK_edit->setMinimumHeight(25);
	duration_MK_edit->setMaximumWidth(135);

	bortnet_label = new QLabel("Напряжение бортсети", widg);
	bortnet_edit = new QLineEdit(widg);
	bortnet_label2 = new QLabel(".",widg);
	bortnet_edit->setMinimumHeight(25);
	bortnet_edit->setMaximumWidth(135);
	vol_lab = new QLabel("В", widg);
	vol_lab2 = new QLabel("В", widg);
	am_lab = new QLabel("А", widg);                                                                      
	am_lab2 = new QLabel("А", widg);
	mc_lab = new QLabel("мс", widg);

	cons_cur_label = new QLabel("Ток потребления", widg);
	cons_cur_edit = new QLineEdit(widg);
	cons_cur_edit->setMinimumHeight(25);
	cons_cur_edit->setMaximumWidth(135);
	limit_cur_label = new QLabel(".", widg);
	extradition_MK_label = new QLabel("Линии выдачи МК", widg);
	PSHM_lab = new QLabel("Список ПШМ");
	MSHM_lab = new QLabel("Список МШМ");
	extradition1_lab = new QLabel("Список выдачи");
	extradition2_lab = new QLabel("Список выдачи");
	show_MK_button = new QPushButton("Выдать МК", widg);
	add_MK_button = new QPushButton("Добавить МК", widg);
	save_button = new QPushButton("Сохранить", widg);
	del_button = new QPushButton("Удалить", widg);
	download_button = new QPushButton("Загрузить", widg);
	submit_BS_button = new QPushButton("Подать БС", widg);
	remove_BS_button = new QPushButton("Снять БС", widg);
	subrem_button = new QPushButton("Подать", widg); // при нажатии меняется с "подать" на "снять" 
	i = true;
	
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	parseXml();
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	//mnemonica_list << "ВклС1" << "ВклС2" << "ВыклС" << "В(ОНА)-07" << "В(МНА+У)-07" << "В(МНА-У)-07" << "Х1-07"<< "В2/1-07" << "В2/2-07" << "В2/3-07" << "Х2-07" << "ВНС"
	//	<< "ВВС" << "ВКГ1" << "ВКГ2" << "В1/1-07" << "В1/2-07" << "В1/3-07" << "Х3-07" << "ВОУ1Л-05" << "ВОУ2Л-05" << "ВИП1Л-05" << "ВИП2Л-05" << "В1Л-09" << "В2Л-09" 
	//	<< "Х-09" << "В1Л-03" << "В2Л-03" << "Х-03";

	mnemonica_edit = new SearchBox;
	mnemonica_edit->setPlaceholderText("Начните вводить мнемонику");
	mnemonica_edit->setListData(mnemonics.keys());
	
	connect(mnemonica_edit, &SearchBox::finishSearch, this, &MainWidget::mnemonic_activated);

	QueryThread* query_thread = new QueryThread(&app);
	connect(query_thread, &QueryThread::bs_update, this, &MainWidget::bs_update, Qt::BlockingQueuedConnection);
	query_thread->start();
	//queryTimer.start(500);
	connect(&queryTimer, &QTimer::timeout, this, &MainWidget::querySlot);
	connect(subrem_button, &QPushButton::clicked,this,&MainWidget::begin1); 
	connect(submit_BS_button, &QPushButton::clicked, this, &MainWidget::setBS);
	connect(remove_BS_button, &QPushButton::clicked, this, &MainWidget::clearBS);
	connect(del_button, &QPushButton::clicked, this, &MainWidget::clear);

	connect(save_button, &QPushButton::clicked, this, &MainWidget::saveAS);
	connect(download_button, &QPushButton::clicked, this, &MainWidget::loadAS);
	connect(show_MK_button, &QPushButton::clicked,this, &MainWidget::outCmd);

	connect(show_MK_button, &QPushButton::clicked,this, &MainWidget::TABL);

	connect(add_MK_button, &QPushButton::clicked, this, &MainWidget::wrXML); //Запись новой мнемоники

	line_MK = new QComboBox();

	QStringList lineMK = QStringList() <<" "<< "Основная" << "Резервная" << "Основная + резервная";
	line_MK->addItems(lineMK);
	connect(line_MK, SIGNAL(activated(int)), this, SLOT(extradition(int)));

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	List_PSHM = new QListWidget();
	List_extradition1 = new QListWidget();
	List_MSHM = new QListWidget();
	List_extradition2 = new QListWidget();

	List_PSHM->addItems(LIST_ITEMS1);
	List_MSHM->addItems(LIST_ITEMS2);

	connect(List_PSHM, SIGNAL(doubleClicked(QModelIndex)), this, SLOT(add(QModelIndex)));
	connect(List_MSHM, SIGNAL(doubleClicked(QModelIndex)), this, SLOT(add2(QModelIndex)));
	connect(List_extradition1, SIGNAL(doubleClicked(QModelIndex)), this, SLOT(del(QModelIndex)));
	connect(List_extradition2, SIGNAL(doubleClicked(QModelIndex)), this, SLOT(del2(QModelIndex)));

	mainTable = new QTableView();
	table_model = new MyModel();
	table = new QTableWidget(1,6);
	table->setAlternatingRowColors(true); //теперь строки зеброй красит
	table->setStyleSheet("alternate-background-color: rgb(149, 188, 242);background-color: rgb(204, 204, 204);");
	table->horizontalHeader()->setStyleSheet("QHeaderView::section {background-color: rgb(204, 204, 204);};  ");
	
	lst << "Время UTC +3ч" << "Мнемоника" << "ПШМ" << "МШМ" << "Линия выдачи МК" << "Длительность МК";
	table->setHorizontalHeaderLabels(lst);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

	mainTable->setAlternatingRowColors(true); //теперь строки зеброй красит
	mainTable->setStyleSheet("alternate-background-color: rgb(149, 188, 242);background-color: rgb(204, 204, 204);");
	mainTable->horizontalHeader()->setStyleSheet("QHeaderView::section {background-color: rgb(204, 204, 204);};  ");
	mainTable->setModel(table_model);
	table_model->setHorizontalHeaderLabels(QStringList() << "Время UTC +3ч" << "Мнемоника" << "ПШМ" << "МШМ" << "Линия выдачи МК" << "Длительность МК");
	mainTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
//	table_model->setItem(LIST_ITEMS1);

	controlGridLayout = new QGridLayout();
	controlGridLayout->addWidget(show_MK_button, 0, 0);
	controlGridLayout->addWidget(add_MK_button, 1, 0);
	controlGridLayout->addWidget(save_button, 0, 1);
	controlGridLayout->addWidget(del_button, 1, 1);
	controlGridLayout->addWidget(download_button, 0, 2);
	controlGridLayout->addWidget(subrem_button, 1, 2);
	controlGridLayout->addWidget(submit_BS_button, 1, 4);
	controlGridLayout->addWidget(remove_BS_button, 1, 5);
	controlGridLayout->setSpacing(10);

	bortnetGridLayout = new QGridLayout();
	bortnetGridLayout->addWidget(duration_MK_label, 0, 0);
	bortnetGridLayout->addWidget(duration_MK_edit, 0, 1);
	bortnetGridLayout->addWidget(mc_lab, 0, 2);
	bortnetGridLayout->addWidget(extradition_MK_label, 1, 0);
	bortnetGridLayout->addWidget(line_MK, 1, 1);
	bortnetGridLayout->addWidget(bortnet_label, 0, 3, 1, 3, Qt::AlignHCenter);
	bortnetGridLayout->addWidget(bortnet_edit, 1, 3);
	bortnetGridLayout->addWidget(vol_lab, 1, 4);
	bortnetGridLayout->addWidget(bortnet_label2, 1, 5);
	bortnetGridLayout->addWidget(vol_lab2, 1, 6);
	bortnetGridLayout->addWidget(cons_cur_label, 2, 3, 1, 3, Qt::AlignHCenter);
	bortnetGridLayout->addWidget(cons_cur_edit, 3, 3);
	bortnetGridLayout->addWidget(am_lab, 3, 4);
	bortnetGridLayout->addWidget(limit_cur_label, 3, 5);
	bortnetGridLayout->addWidget(am_lab2, 3, 6);
	bortnetGridLayout->addLayout(controlGridLayout, 4, 0, 2, 7);
	bortnetGridLayout->addWidget(table, 6, 0, 1, 7);
	bortnetGridLayout->setSpacing(10);

	listGridLayout = new QGridLayout();
	listGridLayout->addWidget(PSHM_lab, 1, 0);
	listGridLayout->addWidget(List_PSHM, 2, 0);
	listGridLayout->addWidget(extradition1_lab, 1, 1);
	listGridLayout->addWidget(List_extradition1, 2, 1);
	listGridLayout->addWidget(MSHM_lab, 3, 0);
	listGridLayout->addWidget(List_MSHM, 4, 0);
	listGridLayout->addWidget(extradition2_lab, 3, 1);
	listGridLayout->addWidget(List_extradition2, 4, 1);
	listGridLayout->addWidget(mnemonica_edit, 0, 0, 1, 2);

	componGridLayout = new QGridLayout(widg);
	componGridLayout->addLayout(listGridLayout, 0, 0, 2, 1);
	componGridLayout->addLayout(bortnetGridLayout, 0, 2);

	v_layout = new QVBoxLayout(widg);
	v_layout->addLayout(componGridLayout);
	v_layout->addStretch();
	setCentralWidget(widg);
	//saveTABL();
	//openTABL();
}

void MainWidget::begin1()
{
	if (i)
	{
		subrem_button->setText("Снять");
		i = false;
	}
	else
	{
		subrem_button->setText("Подать");
		i = true;
	}
}	
// Перемещение списков
void MainWidget::add(const QModelIndex& index)
{
	if (!index.isValid()) {
		return;
	}
	if (List_PSHM == dynamic_cast<QListWidget*>(sender())) {
		if (QListWidgetItem* item = List_PSHM->takeItem(index.row())) {
			List_extradition1->addItem(item);
			List_extradition1->sortItems();
		}
	}
}

void MainWidget::add2(const QModelIndex& index)
{
	if (!index.isValid()) {
		return;
	}
			if (List_MSHM == dynamic_cast<QListWidget*>(sender())) {
				if (QListWidgetItem* item = List_MSHM->takeItem(index.row())) {
				List_extradition2->addItem(item);
				List_extradition2->sortItems();	
			}
		}
	}

void MainWidget::del(const QModelIndex& index)
{
	if (!index.isValid()) {
		return;
	}
	if (List_extradition1 == dynamic_cast<QListWidget*>(sender())) {
		if (QListWidgetItem* item2 = List_extradition1->takeItem(index.row())) {
			List_PSHM->addItem(item2);
			List_PSHM->sortItems();
		}
	}
}

void MainWidget::del2(const QModelIndex& index)
{
	if (!index.isValid()) {
		return;
	}
	if (List_extradition2 == dynamic_cast<QListWidget*>(sender())) {
		if (item = List_extradition2->takeItem(index.row())) {
			List_MSHM->addItem(item);
			List_MSHM->sortItems();
		}
	}
}

void MainWidget::reset_lists()
{
	List_MSHM->clear();
	List_PSHM->clear();
	List_extradition1->clear();
	List_extradition2->clear();
	List_PSHM->addItems(LIST_ITEMS1);
	List_MSHM->addItems(LIST_ITEMS2);
}

void MainWidget::move_pshm(QString _name)
{
	for (int i = 0; i < List_PSHM->count(); i++)
	{
		if (List_PSHM->item(i)->text() == _name)
		{
			if (QListWidgetItem* item = List_PSHM->takeItem(i))
			{
				List_extradition1->addItem(item);
				List_extradition1->sortItems();
				
			}
		}
	}
}
void MainWidget::move_mshm(QString _name)
{
	for (int i = 0; i < List_MSHM->count(); i++)
	{
		if (List_MSHM->item(i)->text() == _name)
		{
			if (QListWidgetItem* item = List_MSHM->takeItem(i))
			{
				List_extradition2->addItem(item);
				List_extradition2->sortItems();
			}
		}
	}
}

void MainWidget::mnemonic_activated(QString _name)
{
	reset_lists();
	QStringList& pshm_list = mnemonics[_name].PSHM;
	for (QStringList::iterator itr = pshm_list.begin(); itr != pshm_list.end(); itr++)
		move_pshm(*itr);
	QStringList& mshm_list = mnemonics[_name].MSHM;
	for (QStringList::iterator itr = mshm_list.begin(); itr != mshm_list.end(); itr++)
		move_mshm(*itr);
}

//Комбобох линии выдачи МК
void MainWidget::extradition(int index)
{
	switch (index) {
	case 1: //osnov
	{
			  regime = "Основная";
			
	}
		break;
	case 2: //rezerv
	{
			  regime = "Резервная";
	}
		break;
	case 3: //osnov+rezerv
	{
			  regime = "Основная+Резервная";
	}
	}
	
}


//Сохранение в файл
// D:\work\mkpa\env\Build\build_Debug\ServerSide\Server\mkpd
void MainWidget::save()
{
	if (list_setting.isEmpty())
		list_setting = QCoreApplication::applicationDirPath() + "/" + "list_setting.ini";
	QSettings *settings = new QSettings(list_setting, QSettings::IniFormat, this);
	settings->remove("");
	settings->beginGroup("");
	settings->setValue("duration_MK", duration_MK_edit->text());
	settings->setValue("bortnet", bortnet_edit->text());
	settings->setValue("cons_cur", cons_cur_edit->text());
	settings->endGroup();
}

void MainWidget::load()
{
	if (list_setting.isEmpty())
		list_setting = QCoreApplication::applicationDirPath() + "/" + "list_setting.ini";
	QSettings *settings = new QSettings(list_setting, QSettings::IniFormat, this);
	settings->beginGroup("");
	duration_MK_edit->setText(settings->value("duration_MK", "").toString());
	bortnet_edit->setText(settings->value("bortnet", "").toString());
	cons_cur_edit->setText(settings->value("cons_cur", "").toString());
	settings->endGroup();
}

void MainWidget::saveAS()
{
	list_setting = QFileDialog::getSaveFileName(this, list_setting, "list_setting.ini");
	save();
}
void MainWidget::loadAS()
{
	list_setting = QFileDialog::getOpenFileName(this, list_setting, "list_setting.ini");
	load();
}


void MainWidget::TABL()
{
	saveTABL();
	openTABL();
}


///Сохранение в файл
void MainWidget::saveTABL()
{
	QString bufer;
	QFile fileOut("fileOut.ini");

	QTime time = QTime::currentTime(); //Время
	QString d_MK = duration_MK_edit->text(); //Длительность МК
	//Мнемоника
	QString mnem = mnemonica_edit->currentText();
	//ПШМ
	PSHM_t = "";
	for (int i = 0; i < List_extradition1->count(); i++)
	{
		PSHM_tab = List_extradition1->item(i)->text();
		PSHM_t += PSHM_tab + ",";
	}
	if (List_extradition1->count())
		PSHM_t.chop(1);
	//МШМ
	MSHM_t = "";
	for (int i = 0; i < List_extradition2->count(); i++)
	{
		MSHM_tab = List_extradition2->item(i)->text();
		MSHM_t += MSHM_tab + ",";
	}
	if (List_extradition2->count())
		MSHM_t.chop(1);
	if (fileOut.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Append))
	{
		QTextStream writeStream(&fileOut);
		writeStream << time.toString() << " " << mnem << " " << PSHM_t << " " << MSHM_t << " " << regime << " " << d_MK << "\r\n";
		
		fileOut.close(); 
	}
}
//Загрузка из файла в таблицу
void MainWidget::openTABL()
{
	QFile fileOut("fileOut.ini");

	if (fileOut.open(QIODevice::ReadOnly)) 
	{
		QTextStream stream(&fileOut);
		QString bufer;
		QStringList word;
		QTableWidgetItem* cell; // Ячейка
		int rows = 0; // Счетчик строк

		while (table->rowCount() > 0) 
		{
			table->removeRow(0);
		}

		while (!stream.atEnd())
		{
			bufer = stream.readLine(); 
			word = bufer.split(" "); 

			table->insertRow(rows); 

			for (int columns = 0; columns < 6; ++columns)
			{
				cell = new QTableWidgetItem; 
				cell->setText(word.at(columns)); 
				table->setItem(rows, columns, cell); 
			}
			rows++;
		}
	}
}


void MainWidget::clear()
{
	duration_MK_edit->clear();
	bortnet_edit->clear();
	cons_cur_edit->clear();
}

MainWidget::~MainWidget()
{
}


void MainWidget::setBS()
{
	try
	{
		app.SetVoltage(bortnet_edit->text().toDouble());
		app.SetCurrent(cons_cur_edit->text().toDouble());
		app.StartOutput();
	}
	catch (std::exception e)
	{
		QMessageBox::critical(0, "Ошибка связи", "Не удалось установить БС. Повторите операцию.");
	}
}

void MainWidget::clearBS()
{
	try
	{
		app.FinishOutput();
	}
	catch (std::exception e)
	{
		QMessageBox::critical(0, "Ошибка связи", "Не удалось снять БС. Повторите операцию.");
	}

}

void MainWidget::querySlot()
{
	bortnet_label2->setText(QString::number(app.MeasureVoltage()));
	limit_cur_label->setText(QString::number(app.MeasureCurrent()));
}


void MainWidget::outCmd()
{
	QVariantList out_list;
	for (int i = 0; i < List_extradition1->count(); ++i)
		out_list << List_extradition1->item(i)->text().remove(0, 3).toInt();
	for (int i = 0; i < List_extradition2->count(); ++i)
		out_list << List_extradition2->item(i)->text().remove(0, 3).toInt()+12;
	
	app.KOM_MFSK24E(out_list, line_MK->currentIndex(), duration_MK_edit->text().toInt());
}

void MainWidget::parseXml()
{
	mnemonics.clear();
	QFile file(QString("%1/command111.xml").arg(QCoreApplication::applicationDirPath()));
	if (file.open(QFile::ReadOnly | QFile::Text)) 
		//return;
	{
		QXmlStreamReader xmlReader;
		xmlReader.setDevice(&file);
		xmlReader.readNextStartElement();
		Mnemonic tmp_mnemonic;
		while (!xmlReader.atEnd())
		{
			xmlReader.readNextStartElement();
			if (xmlReader.isStartElement()) // Цикл убирает лишние строки
			{
			//QString tmp_text = xmlReader.text().toString(); для проверки
				QXmlStreamAttributes xmlAttributes = xmlReader.attributes();
				QString tmp_name = xmlAttributes.value("name").toString();
				tmp_mnemonic.PSHM = xmlAttributes.value("PSHM").toString().split(",", QString::SkipEmptyParts);
				tmp_mnemonic.MSHM = xmlAttributes.value("MSHM").toString().split(",", QString::SkipEmptyParts);
				mnemonics.insert(tmp_name, tmp_mnemonic);
			}
		}
		file.close();

	}
}

/// Запись новых мнемоник
void MainWidget::wrXML() //writerXml() 
{
		QFile file(QString("%1/command111.xml").arg(QCoreApplication::applicationDirPath()));
		//if (file.open(QFile::ReadOnly));
		//{
		//	QXmlStreamReader xmlReader;
			//if (xmlReader.name() == "document")
			//if (file.open(QFile::ReadWrite | QFile::Append))
			//{
		if (file.open(QFile::WriteOnly | QFile::Append));
				QXmlStreamWriter XmlWr(&file);

				//XmlWr.setAutoFormatting(true); 
				//XmlWr.writeStartDocument();
				//XmlWr.writeStartElement("doc");
				XmlWr.writeStartElement("param");
				XmlWr.writeAttribute("name", (mnemonica_edit->currentText()));


				for (int i = 0; i < List_extradition1->count(); i++)
				{
					PSHM_tab = List_extradition1->item(i)->text();
					PSHM_t += PSHM_tab + ",";
				}
				XmlWr.writeAttribute("PSHM", (PSHM_t));
				for (int i = 0; i < List_extradition2->count(); i++)
				{
					MSHM_tab = List_extradition2->item(0)->text();
					MSHM_t +=  MSHM_tab + ",";
				}
				XmlWr.writeAttribute("MSHM", (MSHM_t));
				
				XmlWr.writeEndElement();
			//	XmlWr.writeEndElement();
			//}
		//}
	file.close();
}


/*void MainWidget::wrXML() //записывает, но только в конец файла 
{
	QFile file(QString("%1/command111.xml").arg(QCoreApplication::applicationDirPath()));
	
	if (file.open(QFile::ReadOnly | QFile::Text));
	QXmlStreamReader xmlR;
	xmlR.setDevice(&file);
	//xmlR.readNextStartElement();
	while (!xmlR.atEnd())
	{
		xmlR.readNextStartElement();
		if (xmlR.name() == "param")
		{
			writerXml();
			break;
		}
	}
	
}*/

void QueryThread::run()
{
	while (1)
	{
		try
		{
			emit bs_update(app->MeasureVoltage(), app->MeasureCurrent());
			Sleep(500);
		}
		catch (std::exception& e)
		{

		}
	}
}
void MainWidget::bs_update(double v, double a)
{
	bortnet_label2->setText(QString::number(v));
	limit_cur_label->setText(QString::number(a));
}