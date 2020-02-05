#ifndef COMAPP2_PLUGIN_H
#define COMAPP2_PLUGIN_H

#include <qobject.h>
#include "ServerPluginInterface.hpp"

class Comapp2Plugin : public QObject, public ServerPluginInterface
{
	Q_OBJECT
	Q_PLUGIN_METADATA(IID "Comapp2Plugin");
	Q_INTERFACES(ServerPluginInterface)

public:
	virtual ~Comapp2Plugin() { if (_interface) delete _interface; }
	virtual void connect(const QString& ip);
	virtual QString get_name() { return "comapp2"; }
};

#endif // COMAPP1_PLUGIN_H


