#pragma once

#include "mail.h"

enum controlAddr 
{
  _From    = 0x405000,
  _To      = 0x405004,
  _Size    = 0x405008,
  _Contact = 0x40500a,
  _Count   = 0x40500c
};