#pragma warning (push, 0)
#include "MBASEModule.h"
#include <QTextCodec>
#pragma warning (pop)

bool MBASEModule::selfTest(const QString& device)
{
	if(!switchDevice(device))
		return false;

	char tmp_str[max_buf_size];

	ViInt16 test_res;
	ViStatus self_status = unmbase_self_test((**this)->handler, &test_res, tmp_str);
	err_msg = device;
	if(self_status)
	{
		QTextCodec* codec = QTextCodec::codecForName("CP1251");
		err_msg += codec->toUnicode(tmp_str);
		return false;
	}
	err_msg += ": протестирован успешно";
	(**this)->tested = true;
	return true;
}