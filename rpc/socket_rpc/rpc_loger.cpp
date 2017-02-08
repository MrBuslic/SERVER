#include "rpc_loger.h"

LogWidget::LogWidget() : QWidget(), auto_scroll(true)
{
	QVBoxLayout* v_lay = new QVBoxLayout(this);
	edit = new QTextEdit(this);
	_scroll_bar = edit->verticalScrollBar();
	_doc = new QTextDocument();
	_cursor = new QTextCursor(_doc);
	edit->setDocument(_doc);
	edit->setReadOnly(true);
	connect(&SRPCSignalClass::Instance(), SIGNAL(rpc_toLog(QString)), this, SLOT(log_append(QString)));
	setMinimumSize(490, 300);
	auto_scroll_box = new QCheckBox(this);
	auto_scroll_box->setText("Автопрокрутка");
	auto_scroll_box->setChecked(true);
	connect(auto_scroll_box, &QCheckBox::stateChanged, this, &LogWidget::auto_scroll_clicked);
	v_lay->addWidget(edit);
	v_lay->addWidget(auto_scroll_box);
}

void LogWidget::log_append(QString _msg)
{
	_cursor->insertText(_msg+"\n");
	if (auto_scroll)
		_scroll_bar->setValue(_scroll_bar->maximum());
}

void LogWidget::auto_scroll_clicked(int _state)
{
	auto_scroll = (_state != 0);
}
