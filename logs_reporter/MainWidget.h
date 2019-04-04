#ifndef MainWidget
#define MainWidget

#include <QDialog>
#include <QMap>
#include <QListView>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QPushButton>
#include <QMainWindow>
#include <qdir.h>
#include <QListWidget>
#include <qdatetime.h>
#include <QTextEdit>

Q_DECLARE_METATYPE(std::wstring);

class LogRWidget : public QWidget
{
	Q_OBJECT

public:
	//	explicit LKA05_widg(QWidget *parent = 0);
	LogRWidget();
	~LogRWidget();
	QString get_logs(QString log_path, QString type_app);

	static std::wstring UTF8ToWide(const std::string &utf8);
private:
	QWidget* widg;
	/// -- Главное окно;
	QMainWindow* main_widg;

	QPushButton *open_button = new QPushButton("Выбрать папку", this);
	QPushButton* save_button = new QPushButton("Создать архив",this);
	QListWidget* list_view;
	QTextEdit* zp_name;
	QTextEdit* logs;
	QLabel* name_z = new QLabel("Имя архива",this);
	QLabel* fllist = new QLabel("Список файлов", this); 
	QLabel* log_l = new QLabel("События", this);

	QString protname;
	QStringList logs_list;
	bool empty_dir;
	QDir currentDir;
	QDateTime ftime;
	QString selected_file;
	QString zipname;
	public slots:
	void opendir();
	void savelogs();
	void load_prots();
signals:


private:


};

#endif




