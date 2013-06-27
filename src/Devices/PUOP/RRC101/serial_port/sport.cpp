#include "sport.h"


#ifdef __WIN32__
	#include "hal/windows/sport.cpp"
#endif

#ifdef linux
	#include "hal/linux/sport.cpp"
#endif
