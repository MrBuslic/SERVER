#include <boost/scoped_array.hpp>
#include <boost/format/exceptions.hpp>

#include "mbk07_application.h"

MBK07Appl::MBK07Appl(QObject *parent)
: QObject(parent)
{
	this->QObject::setObjectName("Сервер КПА МБК07");


}
