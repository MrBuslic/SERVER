#include "MainWidget.h"
#include <SearchBox.h>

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
//	pyst = new QLabel(".", widg);
	extradition_MK_label = new QLabel("Линии выдачи МК", widg);
	PSHM_lab = new QLabel("Список ПШМ");
	MSHM_lab = new QLabel("Список МШМ");
	extradition1_lab = new QLabel("Список выдачи");
	extradition2_lab = new QLabel("Список выдачи");
//	add_button = new QPushButton("Добавить",widg);
//	remove_button = new QPushButton("Убрать", widg);
//	add2_button = new QPushButton("Добавить", widg);
//	remove2_button = new QPushButton("Убрать", widg);
	show_MK_button = new QPushButton("Выдать МК", widg);
	add_MK_button = new QPushButton("Добавить МК", widg);
	save_button = new QPushButton("Сохранить", widg);
	del_button = new QPushButton("Удалить", widg);
	download_button = new QPushButton("Загрузить", widg);
	submit_BS_button = new QPushButton("Подать БС", widg);
	remove_BS_button = new QPushButton("Снять БС", widg);
	subrem_button = new QPushButton("Подать", widg); // при нажатии меняется с "подать" на "снять" 
	i = true;

	QStringList mnemonica_list;
	mnemonica_list << "ВклС1"<< "ВклС2"<< "ВыклС" << "В(ОНА)-07" << "В(МНА+У)-07" << "В(МНА-У)-07" << "Х1-07"<< "В2/1-07" << "В2/2-07" << "В2/3-07" << "Х2-07" << "ВНС"
		<< "ВВС" << "ВКГ1" << "ВКГ2" << "В1/1-07" << "В1/2-07" << "В1/3-07" << "Х3-07" << "ВОУ1Л-05" << "ВОУ2Л-05" << "ВИП1Л-05" << "ВИП2Л-05" << "В1Л-09" << "В2Л-09" 
		<< "Х-09" << "В1Л-03" << "В2Л-03" << "Х-03";

	mnemonica_edit = new SearchBox;
	mnemonica_edit->setPlaceholderText("Начните вводить мнемонику");
	mnemonica_edit->setListData(mnemonica_list);

	queryTimer.start(500);
	connect(&queryTimer, &QTimer::timeout, this, &MainWidget::querySlot);
	connect(subrem_button, &QPushButton::clicked,this,&MainWidget::begin); 
	connect(submit_BS_button, &QPushButton::clicked, this, &MainWidget::setBS);
	connect(remove_BS_button, &QPushButton::clicked, this, &MainWidget::clearBS);
	connect(del_button, &QPushButton::clicked, this, &MainWidget::clear);
	//list_setting = QCoreApplication::applicationDirPath() + "/" + "list_setting.ini";
	connect(save_button, &QPushButton::clicked, this, &MainWidget::saveAS);
	connect(download_button, &QPushButton::clicked, this, &MainWidget::loadAS);
	connect(show_MK_button, &QPushButton::clicked,this, &MainWidget::outCmd);
	openTABL();
	line_MK = new QComboBox();
//	mnemonica = new QComboBox();

	QStringList lineMK = QStringList() << "Основная" << "Резервная" << "Основная + резервная";
	line_MK->addItems(lineMK);
	connect(line_MK, SIGNAL(activated(int)), this, SLOT(extradition(int)));

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	List_PSHM = new QListWidget();
	List_extradition1 = new QListWidget();
	List_MSHM = new QListWidget();
	List_extradition2 = new QListWidget();

//	connect();
	static const QStringList LIST_ITEMS1 = QStringList() << "ПШМ 0" << "ПШМ 1" << "ПШМ 2" << "ПШМ 3" << "ПШМ 4" << "ПШМ 5"
		<< "ПШМ 6" << "ПШМ 7" << "ПШМ 8" << "ПШМ 9" << "ПШМ 10" << "ПШМ 11";
	List_PSHM->addItems(LIST_ITEMS1);
	static const QStringList LIST_ITEMS2 = QStringList() << "МШМ 0" << "МШМ 1" << "МШМ 2" << "МШМ 3" << "МШМ 4" << "МШМ 5"
		<< "МШМ 6" << "МШМ 7" << "МШМ 8" << "МШМ 9" << "МШМ 10" << "МШМ 11";
	List_MSHM->addItems(LIST_ITEMS2);

	connect(List_PSHM, SIGNAL(doubleClicked(QModelIndex)), this, SLOT(add(QModelIndex)));
	connect(List_MSHM, SIGNAL(doubleClicked(QModelIndex)), this, SLOT(add2(QModelIndex)));
	connect(List_extradition1, SIGNAL(doubleClicked(QModelIndex)), this, SLOT(del(QModelIndex)));
	connect(List_extradition2, SIGNAL(doubleClicked(QModelIndex)), this, SLOT(del2(QModelIndex)));

	mainTable = new QTableView();
	table_model = new MyModel();
	table = new QTableWidget();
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
	
// Создание списка ПМШ и МШМ
//	model = new QStringListModel();
//	model->setStringList(QStringList() << "ПШМ 0/1" << "ПШМ 1/1");
//	List_PSHM->setModel(model);
//	if (QListWidget* listWgt = dynamic_cast< QListWidget* >(sender())) {
//		if (QListWidgetItem* item = List_PSHM->takeItem(index.row())) {
//			delete item;
//		}
//	}
//	QItemSelectionModel selection(model);
//	List_PSHM->setSelectionModel(&selection);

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

	bortnetGridLayout = new QGridLayout(); //Бортсеть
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
//	bortnetGridLayout->addWidget(mainTable, 6, 0, 1, 7);
	bortnetGridLayout->addWidget(table, 6, 0, 1, 7);
	bortnetGridLayout->setSpacing(10);

//	v2_layout = new QVBoxLayout();
//	v2_layout->addWidget(add_button);
//	v2_layout->addWidget(remove_button);
//	v3_layout = new QVBoxLayout();
//	v3_layout->addWidget(add2_button);
//	v3_layout->addWidget(remove2_button);

	listGridLayout = new QGridLayout();
	listGridLayout->addWidget(PSHM_lab, 1, 0);
	listGridLayout->addWidget(List_PSHM, 2, 0);
	listGridLayout->addWidget(extradition1_lab, 1, 1);
	listGridLayout->addWidget(List_extradition1, 2, 1);
	listGridLayout->addWidget(MSHM_lab, 3, 0);
	listGridLayout->addWidget(List_MSHM, 4, 0);
	listGridLayout->addWidget(extradition2_lab, 3, 1);
	listGridLayout->addWidget(List_extradition2, 4, 1);
//	listGridLayout->addLayout(v2_layout, 0, 1);
//	listGridLayout->addLayout(v3_layout, 1, 1);
	listGridLayout->addWidget(mnemonica_edit, 5, 0, 1, 2);

	componGridLayout = new QGridLayout(widg);
	componGridLayout->addLayout(listGridLayout, 0, 0, 2, 1);
	componGridLayout->addLayout(bortnetGridLayout, 0, 2);

	v_layout = new QVBoxLayout(widg);
	v_layout->addLayout(componGridLayout);
	v_layout->addStretch();
	setCentralWidget(widg);
//	saveTABL();
	//openTABL();
}

void MainWidget::begin()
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
//	if (List_PSHM->text() == "ШМ")
//	if (List_PSHM->currentIndex()==clic)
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
		if (QListWidgetItem* item = List_extradition1->takeItem(index.row())) {
			List_PSHM->addItem(item);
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
//Комбобох линии выдачи МК
void MainWidget::extradition(int index)
{
	switch (index) {
	case 0: //osnov
	{
			  //List_PSHM->clear();
			  //List_MSHM->clear();
			  //List_extradition1->clear();
			  //List_extradition2->clear();
			  static const QStringList LIST_ITEMS1 = QStringList() << "ПШМ 0/1" << "ПШМ 1/1" << "ПШМ 2/1" << "ПШМ 3/1" << "ПШМ 4/1" << "ПШМ 5/1"
				  << "ПШМ 6/1" << "ПШМ 7/1" << "ПШМ 8/1" << "ПШМ 9/1" << "ПШМ 10/1" << "ПШМ 11/1";
			//  List_PSHM->addItems(LIST_ITEMS1);
			  static const QStringList LIST_ITEMS2 = QStringList() << "МШМ 0/1" << "МШМ 1/1" << "МШМ 2/1" << "МШМ 3/1" << "МШМ 4/1" << "МШМ 5/1"
				  << "МШМ 6/1" << "МШМ 7/1" << "МШМ 8/1" << "МШМ 9/1" << "МШМ 10/1" << "МШМ 11/1";
			//  List_MSHM->addItems(LIST_ITEMS2);
	}
		break;
	case 1: //rezerv
	{
			  //List_PSHM->clear();
			  //List_MSHM->clear();
			  //List_extradition1->clear();
			  //List_extradition2->clear();
			  static const QStringList LIST_ITEMS1 = QStringList() << "ПШМ 0/2" << "ПШМ 1/2" << "ПШМ 2/2" << "ПШМ 3/2" << "ПШМ 4/2" << "ПШМ 5/2"
				  << "ПШМ 6/2" << "ПШМ 7/2" << "ПШМ 8/2" << "ПШМ 9/2" << "ПШМ 10/2" << "ПШМ 11/2";
			//  List_PSHM->addItems(LIST_ITEMS1);
			  static const QStringList LIST_ITEMS2 = QStringList() << "МШМ 0/2" << "МШМ 1/2" << "МШМ 2/2" << "МШМ 3/2" << "МШМ 4/2" << "МШМ 5/2"
				  << "МШМ 6/2" << "МШМ 7/2" << "МШМ 8/2" << "МШМ 9/2" << "МШМ 10/2" << "МШМ 11/2";
			//  List_MSHM->addItems(LIST_ITEMS2);
	}
		break;
	case 2: //osnov+rezerv
	{
			  //List_PSHM->clear();
			  //List_MSHM->clear();
			  //List_extradition1->clear();
			  //List_extradition2->clear();
			  static const QStringList LIST_ITEMS1 = QStringList() << "ПШМ 0/1" << "ПШМ 1/1" << "ПШМ 2/1" << "ПШМ 3/1" << "ПШМ 4/1" << "ПШМ 5/1"
				  << "ПШМ 6/1" << "ПШМ 7/1" << "ПШМ 8/1" << "ПШМ 9/1" << "ПШМ 10/1" << "ПШМ 11/1"
				  << "ПШМ 0/2" << "ПШМ 1/2" << "ПШМ 2/2" << "ПШМ 3/2" << "ПШМ 4/2" << "ПШМ 5/2"
				  << "ПШМ 6/2" << "ПШМ 7/2" << "ПШМ 8/2" << "ПШМ 9/2" << "ПШМ 10/2" << "ПШМ 11/2";
			//  List_PSHM->addItems(LIST_ITEMS1);
			  static const QStringList LIST_ITEMS2 = QStringList() << "МШМ 0/1" << "МШМ 1/1" << "МШМ 2/1" << "МШМ 3/1" << "МШМ 4/1" << "МШМ 5/1"
				  << "МШМ 6/1" << "МШМ 7/1" << "МШМ 8/1" << "МШМ 9/1" << "МШМ 10/1" << "МШМ 11/1" 
				  << "МШМ 0/2" << "МШМ 1/2" << "МШМ 2/2" << "МШМ 3/2" << "МШМ 4/2" << "МШМ 5/2"
				  << "МШМ 6/2" << "МШМ 7/2" << "МШМ 8/2" << "МШМ 9/2" << "МШМ 10/2" << "МШМ 11/2";
			//  List_MSHM->addItems(LIST_ITEMS2);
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
}


void MainWidget::openTABL()
{
	//QFile fileOut("fileOut.txt");
	//if (fileOut.open(QIODevice::WriteOnly | QIODevice::Text))
	//{
	//QTextDocumentWriter write("fileOut.txt", "plaintext");
	//	write.write(bortnet_edit->document());
		//QTextStream writeStream(&fileOut); // Создаем объект класса QTextStream
		//writeStream << bortnet_edit;
		//writeStream << "bortnet_edit";
		//writeStream <<  ("duration_MK", duration_MK_edit->text());
	//	fileOut.write()
	//	fileOut.close(); // Закрываем файл
	//}
}

/*void MainWidget::saveTABL()
{
	QString filename = "fileOut.txt";
	QString bufer;
	int rowCount = table->rowCount();// количество строк
	for (int i = 0; i < rowCount; ++i)
	{
		//цикл по 6 столбцам
		for (int j = 0; j < 6; j++)
		{
			QTableWidgetItem* cell = table->item(i, j); //выбираю ячейку
			bufer += cell->text() + ' '; //записываю в буфер значение ячейки и разделитель ';'
		}
	}
	QFile file(filename);
	if (file.open(QIODevice::Append | QIODevice::Text))
	{
	QTextStream stream(&file);
	stream << bufer << endl;
	file.close();
	}
}*/
	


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
	app.SetVoltage(bortnet_edit->text().toDouble());
	app.SetCurrent(cons_cur_edit->text().toDouble());
	app.StartOutput();
}

void MainWidget::clearBS()
{
	app.FinishOutput();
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
	
	app.KOM_MFSK24E(out_list, line_MK->currentIndex() + 1, duration_MK_edit->text().toInt());
}
