#include "../../omnibus/OMNI_controller.h"
#include "../../omnibus/omnibus.h"

#include <boost/format.hpp>
#include <stdexcept> 

int OMNI_Controller::last_cwd_res = 0;

OMNI_Controller::OMNI_Controller(OMNIBUS_INTERFACE* omni_interface, CHANNELS channel)
{
}
OMNI_Controller::~OMNI_Controller()
{
}

bool OMNI_Controller::send(int address, int subaddress, int word_count, bool with_answer, XMITFIELDS1553* Msg)
{
	return true;
}

bool OMNI_Controller::send_data(int address, int subaddress, int word_count, unsigned short* words)
{
	bool res = false;
	return res;
}
bool OMNI_Controller::send_nep(int ks, int word_count, unsigned short* words)
{
	bool res = false;
	return res;
}
bool OMNI_Controller::send_command(int address, F4_COMMAND code, USHORT* data)
{
	bool res = false;
	return res;
}
bool OMNI_Controller::query_data(int address, int subaddress, int word_count, unsigned short* words)
{
	bool res = false;
	return res;//false если NORESP
}
int OMNI_Controller::get_last_cwd()
{
	return last_cwd_res;
}
void OMNI_Controller::set_bus(bool reserve)
{
}
