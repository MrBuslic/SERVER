#include "graphic_msg.h"
#include <tchar.h>
#include "client/windows/sender/crash_report_sender.h"
#include <qlayout.h>
#include <client/windows/crash_generation/minidump_generator.h>
#include "common/windows/http_upload.h"
#include <qgroupbox.h>
#include <zip.h>
#include <QProcess>
#include <QDateTime>
#include <QApplication>
#include <QThread>

using namespace google_breakpad;

void SignalDumpMsg::emitShowMsg(const std::map<std::wstring, std::wstring>& params, const std::wstring& dump_path, const QString& program, const QString& msg)
{
	_params.insert(params.begin(), params.end());
	emit msgReadyToShow(dump_path, program, msg);
}

std::map<std::wstring, std::wstring> SignalDumpMsg::getParams()
{
	return _params;
}

MsgCatcher::MsgCatcher(QObject* parent)
{
	err_widg = new ErrorWidget(this);
	connect(signal_emitter, SIGNAL(msgReadyToShow(std::wstring, QString, QString)), this, SLOT(showMsg(std::wstring, QString, QString)));
}

void _cdecl MsgCatcher::ShowClientConnected(void* context, const ClientInfo* client_info) 
{
	TCHAR* line = new TCHAR[255];
	line[0] = _T('\0');
	int result = swprintf_s(line, kMaximumLineLength, L"Client connected:\t\t%d\r\n", client_info->pid());

	if (result == -1) 
	{
		delete[] line;
		return;
	}

	OutputDebugString(line);
}

void _cdecl MsgCatcher::ShowClientExited(void* context, const ClientInfo* client_info) 
{
	TCHAR* line = new TCHAR[kMaximumLineLength];
	line[0] = _T('\0');
	int result = swprintf_s(line, kMaximumLineLength, TEXT("Client exited:\t\t%d\r\n"), client_info->pid());

	if (result == -1) 
	{
		delete[] line;
		return;
	}

	OutputDebugString(line);
}

void _cdecl MsgCatcher::ShowClientCrashed(void* context, const ClientInfo* client_info, const wstring* dump_path)
{
	TCHAR* line = new TCHAR[kMaximumLineLength];
	line[0] = _T('\0');
	int result = swprintf_s(line, kMaximumLineLength, TEXT("Client requested dump:\t%d\r\n"), client_info->pid());
	DWORD client_thread_id = 0;
	client_info->GetClientThreadId(&client_thread_id);
	
	if (result == -1) 
	{
		delete[] line;
		return;
	}

	OutputDebugString(line);

	CustomClientInfo custom_info = client_info->GetCustomInfo();
	if (custom_info.count <= 0) 
		return;

	std::map<std::wstring, std::wstring> params;
	wstring str_line;
	for (size_t i = 0; i < custom_info.count; ++i)
	{
		if (i > 0)
			str_line += L", ";

		str_line += custom_info.entries[i].name;
		str_line += L": ";
		str_line += custom_info.entries[i].value;
	
		params[custom_info.entries[i].name] = custom_info.entries[i].value;
	}


	line = new TCHAR[kMaximumLineLength];
	line[0] = _T('\0');
	result = swprintf_s(line, kMaximumLineLength, L"%s\n", str_line.c_str());
	if (result == -1) 
	{
		delete[] line;
		return;
	}
	OutputDebugString(line);

	int nn = dump_path->find_last_of(L"\\");
	std::wstring dump_name = dump_path->substr(nn + 1);
	nn = dump_name.find_last_of(L".");
	dump_name = dump_name.substr(0, nn);
	QProcess walk_proc;
	std::string utf_dump_path = WideToUTF8(*dump_path);

	walk_proc.start("c:\\Dumps\\minidump_stackwalk\\minidump_stackwalk.exe", QStringList() << QString(utf_dump_path.c_str())/* << "c:\\Dumps\\syms"*/);
	walk_proc.waitForFinished();
	QByteArray tmp_arr = walk_proc.readAll();
	QFile walk_file("c:\\Dumps\\walk.txt");
	QString ttt;
	walk_file.open(QIODevice::WriteOnly);
	walk_file.write(tmp_arr);
	walk_file.close();
	std::wstring zip_name = params[std::wstring(L"prod")] + std::wstring(L"_") + dump_name;
	std::wstring zip_path = std::wstring(L"c:\\Dumps\\") + zip_name + std::wstring(L".zip");
	HZIP hz = CreateZip(zip_path.c_str(), "");
	ZipAdd(hz, (dump_name + L".dmp").c_str(), dump_path->c_str());
	QString pdb_file_path = QApplication::applicationDirPath() + "/" + QString(WideToUTF8(params[std::wstring(L"prod")]).c_str()) + ".pdb";
	QString log_file_path = QApplication::applicationDirPath() + "/" + QString(WideToUTF8(params[std::wstring(L"prod")]).c_str()) + ".log";
	QString exe_file_path = QApplication::applicationDirPath() + "/" + QString(WideToUTF8(params[std::wstring(L"prod")]).c_str()) + ".exe";

	ZipAdd(hz, L"pdb_file.pdb", pdb_file_path.toStdWString().c_str());
	ZipAdd(hz, L"log_file.log", log_file_path.toStdWString().c_str());
	ZipAdd(hz, L"exe_file.exe", exe_file_path.toStdWString().c_str());
	ZipAdd(hz, L"walk.txt", L"c:\\Dumps\\walk.txt");
	CloseZip(hz);

	QProcess::execute("taskkill /F /IM " + QString(WideToUTF8(params[std::wstring(L"prod")]).c_str()));
	//QThread::currentThread()->wait(2000);
	//QProcess::startDetached("\""+QString(WideToUTF8(params[std::wstring(L"full_name")]).c_str())+"\"");


	//signal_emitter->emitShowMsg(params, *dump_path, "Crash detected", QString(WideToUTF8(params[std::wstring(L"full_name")]).c_str()));

}

void MsgCatcher::showMsg(std::wstring _dump_path, QString program, QString msg)
{
	err_widg->showMsg(program, msg, "No details");
	dump_path = _dump_path;
}

void MsgCatcher::sendDump()
{
	std::map<std::wstring, std::wstring> params = signal_emitter->getParams();
	//params.insert(std::pair<std::wstring, std::wstring>(std::wstring(L"comment"), err_widg->getComment()));
	int nn = dump_path.find_last_of(L"\\");
	std::wstring dump_name = dump_path.substr(nn+1);
	nn = dump_name.find_last_of(L".");
	dump_name = dump_name.substr(0,nn);
	QProcess walk_proc;
	std::string utf_dump_path = WideToUTF8(dump_path);


	walk_proc.start("c:\\Dumps\\minidump_stackwalk\\minidump_stackwalk.exe", QStringList() << QString( utf_dump_path.c_str())/* << "c:\\Dumps\\syms"*/);
	walk_proc.waitForFinished();
	QByteArray tmp_arr = walk_proc.readAll();
	QFile walk_file("c:\\Dumps\\walk.txt");
	QString ttt;
	walk_file.open(QIODevice::WriteOnly);
	walk_file.write((err_widg->getComment()+"\n").toLocal8Bit());
	walk_file.write(tmp_arr);
	walk_file.close();
	std::wstring zip_name = params[std::wstring(L"prod")] + std::wstring(L"_") + dump_name;
	std::wstring zip_path = std::wstring(L"c:\\Dumps\\")+zip_name + std::wstring(L".zip");
	HZIP hz = CreateZip(zip_path.c_str(),"");
	ZipAdd(hz,(dump_name+L".dmp").c_str(),  dump_path.c_str());
	QString pdb_file_path = QApplication::applicationDirPath()+"/"+QString(WideToUTF8(params[std::wstring(L"prod")]).c_str())+".pdb";
	ZipAdd(hz,L"pdb_file.pdb",  pdb_file_path.toStdWString().c_str());
	ZipAdd(hz,L"walk.txt",  L"c:\\Dumps\\walk.txt");
	CloseZip(hz);
}

ErrorWidget::ErrorWidget(QObject* slotObj, QWidget* parent) : QDialog(parent, Qt::WindowStaysOnTopHint)
{
	QVBoxLayout* main_lay = new QVBoxLayout;
	main_lay->setSizeConstraint(QLayout::SizeConstraint::SetFixedSize);
	
	comment_te.setWindowTitle("Please, add your comment.");
	comment_te.setFixedHeight(110);

	send_btn = new QPushButton("Send Error Report");
	cancel_btn = new QPushButton("Don't Send");

	QHBoxLayout* h_lay = new QHBoxLayout;
	h_lay->addWidget(send_btn);
	h_lay->addWidget(cancel_btn);

	main_lay->addWidget(&msg_lab);
	msg_lab.setStyleSheet("qproperty-alignment: AlignCenter;");
	main_lay->addLayout(h_lay);
	main_lay->addWidget(new QLabel("Place for your comments"));
	main_lay->addWidget(&comment_te);

	connect(send_btn, SIGNAL(clicked()), slotObj, SLOT(sendDump()));
	connect(send_btn, SIGNAL(clicked()), this, SLOT(hide()));
	connect(cancel_btn, SIGNAL(clicked()), this, SLOT(hide()));

	setLayout(main_lay);
	this->setSizePolicy(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
}

QString ErrorWidget::getComment()
{
	return comment_te.toPlainText();
}

void ErrorWidget::showMsg(QString program, QString msg, QString detail_inf)
{
	setWindowTitle(program);
	msg_lab.setText(msg);
	comment_te.clear();
	show();
}


// static
std::wstring MsgCatcher::UTF8ToWide(const std::string &utf8) {
  if (utf8.length() == 0) {
    return std::wstring();
  }

  // compute the length of the buffer we'll need
  int charcount = MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, NULL, 0);

  if (charcount == 0) {
    return wstring();
  }

  // convert
  wchar_t* buf = new wchar_t[charcount];
  MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, buf, charcount);
  std::wstring result(buf);
  delete[] buf;
  return result;
}

// static
std::string MsgCatcher::WideToUTF8(const std::wstring &wide) {
  if (wide.length() == 0) {
    return std::string();
  }

  // compute the length of the buffer we'll need
  int charcount = WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), -1,
                                      NULL, 0, NULL, NULL);
  if (charcount == 0) {
    return string();
  }

  // convert
  char *buf = new char[charcount];
  WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), -1, buf, charcount,
                      NULL, NULL);

  std::string result(buf);
  delete[] buf;
  return result;
}