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

#include <QTime>
#include <QDir> 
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
class MainWidget :public QMainWindow
{
	Q_OBJECT
public:
	MainWidget(MApplication* _app, QWidget *parent = 0);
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
	///Выдать МК
	QPushButton *show_MK_button; 
	///Добавить МК
	QPushButton *add_MK_button; 
	///Сохранить
	QPushButton *save_button; 
	///Удалить
	QPushButton *del_button; 
	///Загрузить
	QPushButton *download_button; 
	///Подать БС
	QPushButton *submit_BS_button; 
	///Снять БС
	QPushButton *remove_BS_button; 
	///Подать/Снять 
	QPushButton *subrem_button; 

	///Длительность МК
	QLabel *duration_MK_label; 
	///Линии выдачи МК
	QLabel *extradition_MK_label; 
	///Бортсеть
	QLabel *bortnet_label; 
	///Ток потребления 
	QLabel *cons_cur_label; 
	///Ток ограничения
	QLabel *limit_cur_label; 
	///Бортсеть значение
	QLabel *bortnet_label2;
	///Bольт
	QLabel *vol_lab; 
	///Bольт
	QLabel *vol_lab2; 
	///Ампер
	QLabel *am_lab; 
	///Ампер
	QLabel *am_lab2; 
	///мс
	QLabel *mc_lab; 
	///Заголовок "Список ПШМ"
	QLabel *PSHM_lab; 
	///Заголовок "Список МШМ"
	QLabel *MSHM_lab; 
	///Заголовок "Список выдачи"
	QLabel *extradition1_lab; 
	//Заголовок "Список выдачи"
	QLabel *extradition2_lab; 
	
	///Длительность МК
	QLineEdit *duration_MK_edit;  
	///Бортсеть
	QLineEdit *bortnet_edit; 
	///Ток потребления
	QLineEdit *cons_cur_edit; 
	///Мнемоника
	SearchBox* mnemonica_edit; 
	///Линии выдачи МК
	QComboBox *line_MK;
	//Заголовок таблицы
	QStringList lst; 
	///Список ПМШ
	QListWidget *List_PSHM; 
	///Список выдачи
	QListWidget *List_extradition1; 
	///Список МШМ
	QListWidget *List_MSHM; 
	///Список выдачи
	QListWidget *List_extradition2;
	///Буфер для зажатых ПШМ
	QListWidget *List_extradition3;
	///Буфер для зажатых МШМ
	QListWidget *List_extradition4;
	///Буфер перезаписи ПШМ
	QListWidget *List_P;
	///Буфер перезаписи МШМ
	QListWidget *List_M;
	///Путь к файлу ini (настройки параметров)
	QString list_setting; 
	///Выбор режима линии выдачи МК
	QString regime;

	///Имя журнала
	QString fname;
	///ПШМ, МШМ существующих мнемоник 
	Mnemonic tmp_mnemonic;
	///Имя мнемоник
	QString tmp_name;

	///Таблица событий 
	QTableWidget *table; 
	///Переключатель 
	bool swi; 
	///Переключатель у ПШМ
	bool p;
	///Переключатель у МШМ
	bool m;
	///Выдача напряжения
	MApplication* app;
	///Список мнемоник
	QMap<QString, Mnemonic> mnemonics;
	/**
	*	\brief Загрузка списка мнемоник
	*/
	void parseXml();
	/**
	*	\brief Запись новой мнемоники в файл 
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
	*	\param index - ссылка на индекс для отображения
	*/
	void add1(const QModelIndex& index);
	/**
	*	\brief Удаление из списка выдачи ПШМ
	*	\param index -ссылка на индекс для отображения
	*/
	void del(const QModelIndex& index);
	/**
	*	\brief Выбор из списка МШМ в список выдачи
	*	\param index - ссылка на индекс для отображения
	*/
	void add2(const QModelIndex& index);
	/**
	*	\brief Удаление из списка выдачи МШМ
	*	\param index -ссылка на индекс для отображения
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
	*	\brief Диалоговое окно для выбора пути сохранения параметров 
	*/
	void saveAS();
	/**
	*	\brief Загрузка параметров (бортсеть, ток потребления, длительность МК) из файла
	*/
	void load();
	/**
	*	\brief Диалоговое окно для выбора пути загрузки файла с параметрами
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
	*	\brief Запись и сохрание журнала
	*/
	void TABL();
	/**
	*	\brief Добавление новой мнемоники к существующим
	*/
	void WRIXML();
	/**
	*	\brief Запись новых мнемоник
	*/
	void XMLF();
	void bs_update(double v, double a);
};
#endif //MAINWIDGET_H
