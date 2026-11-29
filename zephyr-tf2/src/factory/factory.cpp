#include "factory.h"
#include "../../inc/config/config.h"
#include "../cheat/projectile/simulation/projectile_simulation.h"

void c_factory::startup()
{
	g_tf2.get_interfaces();
	g_tf2.get_signatures();

	load_config("default");

	Sleep(350);
	g_hooks->startup_hooks();
}

void c_factory::shutdown()
{
	save_config("default");
	g_hooks->shutdown_hooks();
	f::projectile_simulation.shutdown();
}

bool c_factory::should_unload()
{
	if (GetAsyncKeyState(VK_F11))
		return true;

	return false;
}

void c_hook_manager::startup_hooks() {
	using namespace hooks;

	client::startup();
	model_render::startup();
	death_notice::startup();
	directx::startup();
	surface::startup();
	wndproc::startup();
}

void c_hook_manager::shutdown_hooks() {
	using namespace hooks;

	client::shutdown();
	model_render::shutdown();
	death_notice::shutdown();
	directx::shutdown();
	surface::shutdown();
	wndproc::shutdown();
}