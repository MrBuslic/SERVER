#include "ADSModule.h"
class ADSModule_mock : public ADSModule
{
public:
	MOCK_METHOD1(switch_to_device, boost::shared_ptr<ADSModuleDevice>(int num));
};