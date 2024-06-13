#include "cmn.h"

bool cmn::waitForSignal(int msecsWaitMaximum, QObject *obj, const char *signalName)
{
    int signalIndex = obj->metaObject()->indexOfSignal(signalName);
    QMetaMethod signalMeta = obj->metaObject()->method(signalIndex);
    QEventLoop loop;
    int quitIndex = loop.metaObject()->indexOfSlot("quit()");
    QMetaMethod loopMeta = loop.metaObject()->method(quitIndex);
    QTimer timer;
    QObject::connect(obj,signalMeta,&loop,loopMeta,Qt::DirectConnection);
    QObject::connect(&timer,&QTimer::timeout,&loop,&QEventLoop::quit,Qt::DirectConnection);
    timer.setSingleShot(true);
    timer.start(msecsWaitMaximum);
    loop.exec();
    int remainingTime = timer.remainingTime();
    if ( remainingTime >0 ){
        return true;
    } else {
        return false;
    }
}
