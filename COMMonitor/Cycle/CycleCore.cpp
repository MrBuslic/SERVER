#include "CycleCore.h"

namespace BUCycle
{
	//BUCycle::ValueFilter::ValueFilter( int _valueLo, int _valueHi, int _mask )
	//	: valueLo(_valueLo), valueHi(_valueHi), mask(_mask)
	//{	}

	bool ValueFilter::Check( int value )
	{
		return false;
	}

	bool WaitOperation::SetupWait()
	{

		return false;
	}

	bool OkOperation::SetupWait()
	{

		return false;
	}

	bool MkoOperation::SetupWait()
	{

		return false;
	}
}
