#include "factory/factory.h"

DWORD WINAPI entry(LPVOID param)
{
	g_console->spawn("zephyr console");

	g_console->print(icon_type::CON_OK, "initialized.");

	factory->startup();

	int total = 0;
	client_class* classes = g_tf2.hl_client->get_all_classes();
	for (auto node = classes; node; node = node->m_pNext) {
		auto table = node->m_pRecvTable;
		if (table) {
			for (int i = 0; i < table->m_nProps; i++) {
				total++;
			}
		}
	}
	g_console->print(icon_type::CON_OK, "populated %d netvars.", total); // those who know...

	while (!factory->should_unload())
		Sleep(500);

	g_console->print(icon_type::CON_STAGE, "unload requested...");

	factory->shutdown();

	g_console->print(icon_type::CON_OK, "unloaded!");

	Sleep(1000);

	g_console->kill();
	Sleep(50);

	FreeLibraryAndExitThread((HMODULE)param, 0);
}

i32 WINAPI DllMain(HMODULE inst, DWORD reason, void* arg) {
	switch (reason) {
	case DLL_PROCESS_ATTACH: {
		auto thread = CreateThread(nullptr, 0, entry, inst, 0, nullptr);
		if (!thread)
			return 0;
		CloseHandle(thread);
		return 1;
	}
	default:
		return 1;
	}
}