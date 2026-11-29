#pragma once

#include "../../inc/typedefs.h"
#include "../../inc/link.h"
#include "../hooks/hooks.h"

class c_factory
{
public:
	void startup();
	void shutdown();

	bool should_unload();
};

singleton(factory, c_factory);
singleton(g_hooks, c_hook_manager);