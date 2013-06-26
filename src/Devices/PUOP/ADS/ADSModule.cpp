#pragma warning (push, 0)
extern "C"
{
	#include <unads128.h>
}

#include "ADSModule.h"
#include <QTextCodec>
#include <bitset>
#include <QTimer>
#pragma warning (pop)

bool ADSModule::selfTest(const QString& device)
{
	if(!switchDevice(device))
		return false;
	err_msg = device + ": ";
	return (**this)->selfTest(err_msg);
}

void ADSModule::set_dev_num(int i, boost::shared_ptr<HWDevice> _dev)
{
	dev_map[i] = boost::shared_dynamic_cast<ADSModuleDevice, HWDevice>(_dev);
}

bool ADSModule::set_levels(double u0_plus, double u1_plus, double u0_minus, double u1_minus)
{
	switch_to_device(1)->conf_analog_mask(ads1_plus_mask, u0_plus, u1_plus);
	switch_to_device(1)->conf_analog_mask(ads1_minus_mask, -u0_minus, -u1_minus);

	switch_to_device(2)->conf_analog_mask(ads2_plus_mask, u0_plus, u1_plus);
	switch_to_device(2)->conf_analog_mask(ads2_minus_mask, -u0_minus, -u1_minus);
	return true;
}

ADSModule::ADSModule()
{
	RenewDevices();
	add_dep("АДС128 №1");
	add_dep("АДС128 №2");
}

void ADSModule::RenewDevices()
{
	SearchDevices<ADSModuleDevice>("АДС128", UNADS128_MODEL_CODE);
}

