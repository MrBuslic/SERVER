#ifndef MAINWIDGET_H
#define MAINWIDGET_H
#include <application.h>
#include <SearchBox.h>
#include <qapplication>
#include <QMainWindow>
#include <QtWidgets>
#include <QString>
#include <QLabel>
#include <QPushButton>
#include <QListWidget>
#include <QTextEdit>
#include <QComboBox>
#include <QTableView>
#include <QCoreApplication>
#include <QLineEdit>
#include <QGroupBox>
#include <QCheckBox>
#include <QList>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStackedWidget>
#include <QDialog>
#include <QFile>
#include <qiodevice.h>
#include <qtextstream.h>

#include <QMessageBox>
#include <QFileDialog>
#include <QXmlStreamWriter>
#include <QXmlStreamReader>
#include <QXmlStreamAttribute>

// Мнемоника
struct Mnemonic
{
	QStringList PSHM;
	QStringList MSHM;
};

class QueryThread : public QThread
{
	Q_OBJECT
public:
	QueryThread(MApplication* _app) : app(_app){}
	void run();
private:
	MApplication* app;
signals:
	void bs_update(double v, double a);
};
class MyModel : public QStandardItemModel
{
	Q_OBJECT
public:
	MyModel(QWidget *parent = 0){}
protected:
	QVariant data(const QModelIndex & index, int role = Qt::DisplayRole) const
	{
			//Роль - выравнивание
			if (role == Qt::TextAlignmentRole)
			{
				return Qt::AlignCenter;
			}
		return QStandardItemModel::data(index, role);
	}
};

class MainWidget :public QMainWindow
{
	Q_OBJECT
public:
	MainWidget(QWidget *parent = 0);
	~MainWidget();
private:
	QWidget* widg;
	QVBoxLayout* v_layout;
	QVBoxLayout *v2_layout;
	QVBoxLayout *v3_layout;

	QGridLayout* bortnetGridLayout;
	QGridLayout *controlGridLayout;
	QGridLayout *listGridLayout;
	QGridLayout *componGridLayout;

	QPushButton *add_button; //Добавить в список выдачи ПШМ
	QPushButton *remove_button; //Убрать из списка выдачи ПШМ
	QPushButton *add2_button; //Добавить в список выдачи МШМ
	QPushButton *remove2_button; //Убрать из списка выдачи МШМ
	QPushButton *show_MK_button; //Выдать МК
	QPushButton *add_MK_button; // Добавить МК
	QPushButton *save_button; //Сохранить
	QPushButton *del_button; //Удалить
	QPushButton *download_button; //Загрузить
	QPushButton *submit_BS_button; //Подать БС
	QPushButton *remove_BS_button; //Снять БС
	QPushButton *subrem_button; // Подать/Снять 

	///Длительность МК
	QLabel *duration_MK_label; 
	QLabel *extradition_MK_label; //Линии выдачи МК
	QLabel *bortnet_label; //Бортсеть
	QLabel *bortnet_lbl; //Бортсеть заголовок
	QLabel *cons_cur_label; //Ток потребления 
	QLabel *limit_cur_label; //Ток ограничения
	QLabel *bortnet_label2;//Бортсеть значение
	QLabel *vol_lab; //B
	QLabel *vol_lab2; //B
	QLabel *am_lab; //А
	QLabel *am_lab2; //А
	QLabel *mc_lab; //мс
	QLabel *PSHM_lab; //Заголовок "Список ПШМ"
	QLabel *MSHM_lab; //Заголовок "Список МШМ"
	QLabel *extradition1_lab; //Заголовок "Список выдачи"
	QLabel *extradition2_lab; //Заголовок "Список выдачи"
	
	QLineEdit *duration_MK_edit; //Длительность МК 
	QLineEdit *bortnet_edit; // Бортсеть
	QLineEdit *cons_cur_edit; //Ток потребления
	
	SearchBox* mnemonica_edit; //Мнемоника
	QComboBox *line_MK; //Линии выдачи МК

	QStringList lst; //Заголовок таблицы

	QListWidget *List_PSHM; //Список ПМШ
	QListWidget *List_extradition1; //Список выдачи
	QListWidget *List_MSHM; //Список МШМ
	QListWidget *List_extradition2;//Список выдачи
	QDateTime *time; //Время 

	QString list_setting; //путь к файлу ini
	QString *data_str;
	QString d_MK;
	QString *l_MK;
	QString regime;
	QStringList mnemonica_list;
	QListWidgetItem* item;
	QListWidgetItem* item2;

	QString PSHM_tab;
	QString MSHM_tab;
	QString PSHM_t;
	QString MSHM_t;
	QTableWidget *table;
	QTableView *mainTable; //Таблица событий 
	MyModel *table_model;
	//QStringListModel *model;
	bool i; //Переключатель 
	MApplication app;
	QMap<QString, Mnemonic> mnemonics;
	/**
	*	\brief Загрузка списка мнемоник
	*/
	void parseXml();
	/**
	*	\brief
	*/
	void writerXml();
	///Список шин ПШМ
	static const QStringList LIST_ITEMS1;
	///Список шин МШМ
	static const QStringList LIST_ITEMS2;
	///Сброс списков шин
	void reset_lists();

	/**
	*	\brief Выбор из списка ПШМ в список выдачи
	*	\param _name - имя выбранной шины
	*/
	void move_pshm(QString _name);
	/**
	*	\brief Выбор из списка МШМ в список выдачи
	*	\param _name - имя выбранной шины
	*/
	void move_mshm(QString _name);
	QTimer queryTimer;
public slots:
	/**
	*	\brief Реализация кнопки Подать/Снять
	*/
	void begin1();
	/**
	*	\brief Выбор из списка ПШМ в список выдачи
	*	\param index - ссылка на индекс в модели средства отображения
	*/
	void add(const QModelIndex& index);
	/**
	*	\brief Удаление из списка выдачи ПШМ
	*	\param index -ссылка на индекс в модели средства отображения
	*/
	void del(const QModelIndex& index);
	/**
	*	\brief Выбор из списка МШМ в список выдачи
	*	\param index - ссылка на индекс в модели средства отображения
	*/
	void add2(const QModelIndex& index);
	/**
	*	\brief Удаление из списка выдачи МШМ
	*	\param index -ссылка на индекс в модели средства отображения
	*/
	void del2(const QModelIndex& index);
	/**
	*	\brief Обработка выбора мнемоники из списка
	*	\param _name - имя выбранной мнемоники
	*/
	void mnemonic_activated(QString _name);
	/**
	*	\brief Режим линии выдачи МК
	*/
	void extradition(int);
	/**
	*	\brief Сохранение установленных параметров (бортсеть, ток потребления, длительность МК)
	*/
	void save();
	/**
	*	\brief Диалоговое окно для выбора сохранения параметров 
	*/
	void saveAS();
	/**
	*	\brief Загрузка параметров (бортсеть, ток потребления, длительность МК) из файла
	*/
	void load();
	/**
	*	\brief Диалоговое окно для выбора и загрузки файла с параметрами
	*/
	void loadAS();
	/**
	*	\brief Очистка полей (В дальн. удаление мнемоник?)
	*/
	void clear();
	/**
	*	\brief Сохрание журнала в файл
	*/
	void saveTABL();
	/**
	*	\brief Отображение журнала настроек (событий)
	*/
	void openTABL();
	void outCmd();
	void setBS();
	void clearBS();
	void querySlot();
	/**
	*	\brief Одновременно запись и сохрание журнала
	*/
	void TABL();
	/**
	*	\brief Запись новых мнемоник
	*/
	void wrXML();
	void bs_update(double v, double a);
};
#endif //MAINWIDGET_H
