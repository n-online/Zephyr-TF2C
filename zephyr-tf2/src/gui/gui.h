#pragma once

#include "menu/menu.h"
#include "debug/debug.h"

namespace gui
{
	singleton(mainmenu, c_main_menu);
	singleton(debug, c_debug);
}