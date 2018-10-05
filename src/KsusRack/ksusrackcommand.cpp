// ibkupicommand.cpp - реализация функций структуры KsusRackCommand

#include <QtCore>
#include "ksusrackcommand.h"

KsusRackCommand::KsusRackCommand(quint16 number, QString name, QVariantList arg, bool chain, bool need_report, int report_timeout, QObject * parent) :
	QObject(parent),
	number_(number),
	name_(name),
	arg_(arg),
	status_(ksus_rack_codes::new_command),
	data_(),
	chain_(chain),
	sender_id_(-1),
	need_report_(need_report),
	report_timeout_(report_timeout),
	stream_(&data_, QIODevice::ReadWrite)
{
}

KsusRackCommand::KsusRackCommand() :
	QObject(nullptr),
	number_(0),
	name_(""),
	arg_(QList<QVariant>()),
	status_(ksus_rack_codes::new_command),
	data_(),
	chain_(false),
	sender_id_(-1),
	need_report_(true),
	report_timeout_(0),
	stream_(&data_, QIODevice::ReadWrite)
{
}

KsusRackCommand::KsusRackCommand(const KsusRackCommand & obj) :
	QObject(obj.parent()),
	stream_(&data_, QIODevice::ReadWrite)
{
	number_ = obj.number_;
	name_ = obj.name_;
	arg_ = obj.arg_;
	status_ = obj.status_;
	chain_ = obj.chain_;
	sender_id_ = obj.sender_id_;
	need_report_ = obj.need_report_;
	report_timeout_ = obj.report_timeout_;
	if (obj.data_.size() == 0)
		data_.resize(0);
	else
		data_ = obj.data_;
	if (stream_.device() != nullptr)
		stream_.device()->seek(0);
}

KsusRackCommand & KsusRackCommand::operator=(const KsusRackCommand & obj)
{
	if (this == &obj)
		return *this;

	setParent(obj.parent());
	number_ = obj.number_;
	name_ = obj.name_;
	arg_ = obj.arg_;
	status_ = obj.status_;
	chain_ = obj.chain_;
	sender_id_ = obj.sender_id_;
	need_report_ = obj.need_report_;
	report_timeout_ = obj.report_timeout_;
	if (obj.data_.size() == 0)
		data_.resize(0);
	else
		data_ = obj.data_;
	if (stream_.device() != nullptr)
		stream_.device()->seek(0);

	return *this;
}