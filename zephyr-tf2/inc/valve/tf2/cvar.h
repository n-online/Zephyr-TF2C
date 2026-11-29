#pragma once

#include "con_var.h"
#include "vphysics.h"
#include "debug_overlay.h"

class c_con_command_base;
class c_con_command;
using cvar_dll_identifier_t = int;

class i_console_display_func
{
public:
	virtual void color_print(const color_t& clr, const char* message) = 0;
	virtual void print(const char* message) = 0;
	virtual void d_print(const char* message) = 0;
};

class i_cvar_query : public i_app_system
{
public:
	virtual bool are_con_vars_linkable(const c_con_var* child, const c_con_var* parent) = 0;
};

class i_cvar : public i_app_system
{
public:
	virtual cvar_dll_identifier_t allocate_dll_identifier() = 0;
	virtual void register_con_command(c_con_command_base* command_base) = 0;
	virtual void unregister_con_command(c_con_command_base* command_base) = 0;
	virtual void unregister_con_commands(cvar_dll_identifier_t id) = 0;
	virtual const char* get_command_line_value(const char* variable_name) = 0;
	virtual c_con_command_base* find_command_base(const char* name) = 0;
	virtual const c_con_command_base* find_command_base(const char* name) const = 0;
	virtual c_con_var* find_var(const char* var_name) = 0;
	virtual const c_con_var* find_var(const char* var_name) const = 0;
	virtual c_con_command* find_command(const char* name) = 0;
	virtual const c_con_command* find_command(const char* name) const = 0;
	virtual c_con_command_base* get_commands(void) = 0;
	virtual const c_con_command_base* get_commands(void) const = 0;
	virtual void install_global_change_callback(fn_change_callback_t callback) = 0;
	virtual void remove_global_change_callback(fn_change_callback_t callback) = 0;
	virtual void call_global_change_callbacks(c_con_var* var, const char* old_string, float old_value) = 0;
	virtual void install_console_display_func(i_console_display_func* display_func) = 0;
	virtual void remove_console_display_func(i_console_display_func* display_func) = 0;
	virtual void console_color_printf(const color_t& clr, const char* format, ...) const = 0;
	virtual void console_printf(const char* format, ...) const = 0;
	virtual void console_d_printf(const char* format, ...) const = 0;
	virtual void revert_flagged_con_vars(int flag) = 0;
	virtual void install_cvar_query(i_cvar_query* query) = 0;
	virtual bool is_material_thread_set_allowed() const = 0;
	virtual void queue_material_thread_set_value(c_con_var* con_var, const char* value) = 0;
	virtual void queue_material_thread_set_value(c_con_var* con_var, int value) = 0;
	virtual void queue_material_thread_set_value(c_con_var* con_var, float value) = 0;
	virtual bool has_queued_material_thread_con_var_sets() const = 0;
	virtual int process_queued_material_thread_con_var_sets() = 0;

	class i_cvar_iterator_internal
	{
	public:
		virtual ~i_cvar_iterator_internal() {}
		virtual void set_first(void) = 0;
		virtual void next(void) = 0;
		virtual	bool is_valid(void) = 0;
		virtual c_con_command_base* get(void) = 0;
	};

	class c_iterator
	{
	public:
		inline c_iterator(i_cvar* cvar);
		inline ~c_iterator(void);
		inline void set_first(void);
		inline void next(void);
		inline bool is_valid(void);
		inline c_con_command_base* get(void);
	private:
		i_cvar_iterator_internal* iter;
	};

	virtual i_cvar_iterator_internal* factory_internal_iterator(void) = 0;
};

inline i_cvar::c_iterator::c_iterator(i_cvar* cvar)
{
	iter = cvar->factory_internal_iterator();
}

inline i_cvar::c_iterator::~c_iterator(void)
{
	//delete iter;
}

inline void i_cvar::c_iterator::set_first(void)
{
	iter->set_first();
}

inline void i_cvar::c_iterator::next(void)
{
	iter->next();
}

inline bool i_cvar::c_iterator::is_valid(void)
{
	return iter->is_valid();
}

inline c_con_command_base* i_cvar::c_iterator::get(void)
{
	return iter->get();
}
