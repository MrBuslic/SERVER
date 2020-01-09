#ifndef COMAPP1_PLUGIN_H
#define COMAPP1_PLUGIN_H

#include <qobject.h>
#include "ServerPluginInterface.hpp"

class Comapp1Plugin : public QObject, public ServerPluginInterface
{
	Q_OBJECT
	Q_PLUGIN_METADATA(IID "Comapp1Plugin");
	Q_INTERFACES(ServerPluginInterface)

public:
	virtual ~Comapp1Plugin() { if (_interface) delete _interface; }
	virtual void connect(const QString& ip);
	virtual QString get_name() { return "comapp1"; }
};

#endif // COMAPP1_PLUGIN_H


