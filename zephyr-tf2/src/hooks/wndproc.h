#pragma once

#include "../../inc/link.h"

namespace wndproc
{
	inline HWND    window;
	inline WNDPROC original;

	LONG __stdcall wnd_proc(HWND window, UINT message, WPARAM wide_param, LPARAM long_param);

	void startup();
	void shutdown();
}