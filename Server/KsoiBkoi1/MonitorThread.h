#ifndef MONTHREAD_H
#define MONTHREAD_H

#include <QThread>
#include "omnibus.h"
#include "../Tools/log_message.hpp"
#include "HWModule.h"
class Monitor_Thread : public QThread
{
	Q_OBJECT
public:
	Monitor_Thread(OMNIBUS_INTERFACE* _omni_ptr);
	void run();
private:
	typedef std::unique_ptr<OMNIBUS_INTERFACE> OMNI_PTR;
	OMNI_PTR omnibus;
signals:
	void toLogsList(QVariantList message_list);

};


#endif