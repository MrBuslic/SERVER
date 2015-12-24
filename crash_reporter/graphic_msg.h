#ifndef MY_MSG_HPP
#define MY_MSG_HPP

//URL

#include <qmessagebox.h>
#include "client/windows/crash_generation/client_info.h"
#include <map>
#include <qplaintextedit.h>
#include <qpushbutton.h>
#include <qlabel.h>

Q_DECLARE_METATYPE(std::wstring);


class ErrorWidget : public QDialog
{
	Q_OBJECT
public:
	ErrorWidget(QObject* slotObj, QWidget* parent = 0);
	void showMsg(QString program, QString msg, QString detail_inf);
	QString getComment();
private:
	QString msg;
	QLabel msg_lab;
	QPushButton* send_btn;
	QPushButton* cancel_btn;
	QTextEdit detail_te;
	QTextEdit comment_te;
};

class SignalDumpMsg : public QObject
{
	Q_OBJECT
public:
	SignalDumpMsg(QObject* parent = 0){}
	void emitShowMsg(const std::map<std::wstring, std::wstring>& params, const std::wstring& dump_path, const QString& program, const QString& msg);
	std::map<std::wstring, std::wstring> getParams();
private:
	std::map<std::wstring, std::wstring> _params;
signals:
	void msgReadyToShow(std::wstring dump_path, QString program, QString msg);
};

using namespace google_breakpad;

class MsgCatcher : public QObject
{
	Q_OBJECT
public:
	MsgCatcher(QObject* parent = 0);
	static void _cdecl ShowClientConnected(void* context, const ClientInfo* client_info);
	static void _cdecl ShowClientExited(void* context, const ClientInfo* client_info);
	static void _cdecl ShowClientCrashed(void* context, const ClientInfo* client_info, const wstring* dump_path);
	static std::wstring url;
	static SignalDumpMsg* signal_emitter;
	// Converts a UTF8 string to UTF16.
	static std::wstring UTF8ToWide(const std::string &utf8);

	// Converts a UTF16 string to UTF8.
	static std::string WideToUTF8(const std::wstring &wide);
public slots:
	void showMsg(std::wstring dump_path, QString program, QString msg);
	void sendDump();
private:
	ErrorWidget* err_widg;
	static const size_t kMaximumLineLength = 256;
	std::wstring dump_path;
};

#endif




