#include <QFile>
#include <QString>
#include <QStringList>
#include <QTextStream>
#include <QTextCodec>
#include <QTime>

struct param_struct
{
	QString param_name;
	QString param_type;
	QString param_prefix;
};

struct slot_struct
{
	QString slot_type;
	QString slot_name;
	QList<param_struct> _params;
};

struct prop_struct
{
	QString prop_type;
	QString prop_name;
	QString slot_name;
};

class RPC_PARSER
{
public:
	RPC_PARSER(QString _source_file, QString _target_path, QString _server_name) : source_file(_source_file), target_path(_target_path), server_name(_server_name)
	{
		type_convert_map.insert("int", ".toInt()");
		type_convert_map.insert("uint", ".toUInt()");
		type_convert_map.insert("QDateTime", ".toDateTime()");
		type_convert_map.insert("QString", ".toString()");
		type_convert_map.insert("QStringList", ".toStringList()");
		type_convert_map.insert("QVariantList", ".toList()");
		type_convert_map.insert("double", ".toDouble()");
		type_convert_map.insert("QVariant", "");
		type_convert_map.insert("bool", ".toBool()");

		type_default_map.insert("void", "0");
		type_default_map.insert("int", "1");
		type_default_map.insert("uint", "0");
		type_default_map.insert("QDateTime", "QDateTime()");
		type_default_map.insert("QString", "QString()");
		type_default_map.insert("QVariantList", "QVariantList()");
		type_default_map.insert("double", "0.0");
		type_default_map.insert("QVariant", "QVariant()");
		type_default_map.insert("bool", "false");
	}
	void parse();
	void form_client_cpp();
	void form_client_h();
	void form_srv_cpp();
	void form_srv_h();
private:
	QString source_file;
	QString target_path;
	QString server_name;
	QString class_name;
	QList<slot_struct> slot_list;
	QList<slot_struct> signal_list;
	QList<prop_struct> prop_list;
	QMap<QString, QString> type_convert_map;
	QMap<QString, QString> type_default_map;
	QString exception_signal;
};

