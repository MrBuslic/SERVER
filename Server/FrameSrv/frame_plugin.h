#ifndef FRAMESERVER_PLUGIN_H
#define FRAMESERVER_PLUGIN_H

#include <qobject.h>
#include "ServerPluginInterface.hpp"

class Comapp1Plugin : public QObject, public ServerPluginInterface
{
	Q_OBJECT
	Q_PLUGIN_METADATA(IID "FramePlugin");
	Q_INTERFACES(ServerPluginInterface)

public:
	virtual ~Comapp1Plugin() { if (_interface) delete _interface; }
	virtual void connect(const QString& ip);
	virtual QString get_name() { return "frame"; }
};

#endif // FRAMESERVER_PLUGIN_H


