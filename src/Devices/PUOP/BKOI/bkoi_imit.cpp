#include "bkoi_imit.h"

BKOI_Imitator::BKOI_Imitator()
{
	interval_map.insert(1, I1_INT);
	interval_map.insert(3, I3_INT);
	interval_map.insert(4, I4_INT);
	interval_map.insert(5, I5_INT);
	interval_map.insert(6, I6_INT);
	interval_map.insert(10, I10_INT);
	interval_map.insert(12, I12_INT);

	command_map.insert(1, I1_COM);
	command_map.insert(3, I3_COM);
	command_map.insert(4, I4_COM);
	command_map.insert(5, I5_COM);
	command_map.insert(6, I6_COM);
	command_map.insert(10, I10_COM);
	command_map.insert(12, I12_COM);

	msgs_map.insert(1, I1_MSGS);
	msgs_map.insert(3, I3_MSGS);
	msgs_map.insert(4, I4_MSGS);
	msgs_map.insert(5, I5_MSGS);
	msgs_map.insert(6, I6_MSGS);
	msgs_map.insert(10, I10_MSGS);
	msgs_map.insert(12, I12_MSGS);

	ind_map.insert(1, 0);
	ind_map.insert(3, 0);
	ind_map.insert(4, 0);
	ind_map.insert(5, 0);
	ind_map.insert(6, 0);
	ind_map.insert(10, 0);
	ind_map.insert(12, 0);

};
