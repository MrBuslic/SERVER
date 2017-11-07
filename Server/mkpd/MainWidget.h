#ifndef MAINWIDGET_H
#define MAINWIDGET_H
#include <application.h>
#include <SearchBox.h>
#include <qapplication>
//#include <QWidget.h>
#include <QMainWindow>
#include <QtWidgets>
//#include <QWidget>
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


//	QLineEdit* password_edit;
//	QPushButton* accept_btn;
//	QPushButton* exit_btn;
//	public slots:
//	void acceptBtnClicked();

class QueryThread : public QThread
{
	Q_OBJECT
public:
	QueryThread(MApplication* _app) : app(_app){}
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

	QLabel *duration_MK_label; //Длительность МК
	QLabel *extradition_MK_label; //Линии выдачи МК
	QLabel *bortnet_label; //Бортсеть
	QLabel *bortnet_lbl; 
	QLabel *cons_cur_label; //Ток потребления 
	QLabel *limit_cur_label; //Ток ограничения
	QLabel *bortnet_label2;//Бортсеть значение
	QLabel *vol_lab; //B
	QLabel *vol_lab2;
	QLabel *am_lab; //А
	QLabel *am_lab2; 
	QLabel *mc_lab; //мс
	QLabel *PSHM_lab;
	QLabel *MSHM_lab;
	QLabel *extradition1_lab;
	QLabel *extradition2_lab;
	
	QLineEdit *duration_MK_edit; //Продолжительность МК 
	QLineEdit *bortnet_edit; // Бортсеть
	QLineEdit *cons_cur_edit; //Ток потребления
	
	SearchBox* mnemonica_edit;
	QComboBox *line_MK; //Линии выдачи МК
//	QComboBox *mnemonica; //Мнемоника
	QStringList lst;

	QListWidget *List_PSHM; //Список ПМШ
	QListWidget *List_extradition1; //Список выдачи
	QListWidget *List_MSHM; //Список МШМ
	QListWidget *List_extradition2;//Список выдачи
	
	QString list_setting; //путь к ini
	
	QListWidgetItem* item;
	QTableWidget *table;
	QTableView *mainTable; //Таблица событий 
	MyModel *table_model;
	QStringListModel *model;
	bool i; //Переключатель 
	MApplication app;
	QTimer queryTimer;
public slots:
	void begin();
	void add(const QModelIndex& index);
	void del(const QModelIndex& index);
	void add2(const QModelIndex& index);
	void del2(const QModelIndex& index);
	void extradition(int);
	void save();
	void saveAS();
	void load();
	void loadAS();
	void clear();
//	void savetab();
//	void saveTABL();
	void openTABL();
	void outCmd();
	void setBS();
	void clearBS();
	void querySlot();
};
#endif //MAINWIDGET_H
