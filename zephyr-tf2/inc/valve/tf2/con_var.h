#pragma once

#define FCVAR_NONE 0 
#define FCVAR_UNREGISTERED (1<<0)
#define FCVAR_DEVELOPMENTONLY (1<<1)
#define FCVAR_GAMEDLL (1<<2)
#define FCVAR_CLIENTDLL (1<<3)
#define FCVAR_HIDDEN (1<<4)
#define FCVAR_PROTECTED (1<<5)
#define FCVAR_SPONLY (1<<6)
#define	FCVAR_ARCHIVE (1<<7)
#define	FCVAR_NOTIFY (1<<8)
#define	FCVAR_USERINFO (1<<9)
#define FCVAR_CHEAT (1<<14)
#define FCVAR_PRINTABLEONLY (1<<10)
#define FCVAR_UNLOGGED (1<<11)
#define FCVAR_NEVER_AS_STRING (1<<12)
#define FCVAR_REPLICATED (1<<13)
#define FCVAR_DEMO (1<<16)
#define FCVAR_DONTRECORD (1<<17) 
#define FCVAR_RELOAD_MATERIALS (1<<20)
#define FCVAR_RELOAD_TEXTURES (1<<21)
#define FCVAR_NOT_CONNECTED (1<<22)
#define FCVAR_MATERIAL_SYSTEM_THREAD (1<<23)
#define FCVAR_ARCHIVE_XBOX (1<<24)
#define FCVAR_ACCESSIBLE_FROM_THREADS (1<<25)
#define FCVAR_SERVER_CAN_EXECUTE (1<<28)
#define FCVAR_SERVER_CANNOT_QUERY (1<<29)
#define FCVAR_CLIENTCMD_CAN_EXECUTE (1<<30)
#define FCVAR_EXEC_DESPITE_DEFAULT (1<<31)
#define FCVAR_INTERNAL_USE (1<<15)
#define FCVAR_ALLOWED_IN_COMPETITIVE (1<<18)
#define FCVAR_MATERIAL_THREAD_MASK ( FCVAR_RELOAD_MATERIALS | FCVAR_RELOAD_TEXTURES | FCVAR_MATERIAL_SYSTEM_THREAD )

#define COMMAND_COMPLETION_MAXITEMS 64
#define COMMAND_COMPLETION_ITEM_LENGTH 64

class i_con_var;
class c_con_var;
class c_command;
class c_con_command;
class c_con_command_base;
class c_utl_string;
template <class t>
class c_utl_vector;
struct characterset_t;

using fn_change_callback_t = void (*)(i_con_var* var, const char* old_value, float old_float_value);
using fn_command_callback_void_t = void (*)(void);
using fn_command_callback_t = void (*)(const c_command& command);
using fn_command_completion_callback = int (*)(const char* partial, char commands[COMMAND_COMPLETION_MAXITEMS][COMMAND_COMPLETION_ITEM_LENGTH]);

enum
{
	command_max_argc = 64,
	command_max_length = 512
};

class i_con_var
{
public:
	virtual void set_value(const char* value) = 0;
	virtual void set_value(float value) = 0;
	virtual void set_value(int value) = 0;
	virtual const char* get_name(void) const = 0;
	virtual bool is_flag_set(int flag) const = 0;
};

class i_con_command_base_accessor
{
public:
	virtual bool register_con_command_base(c_con_command_base* var) = 0;
};

class i_command_callback
{
public:
	virtual void command_callback(const c_command& command) = 0;
};

class i_command_completion_callback
{
public:
	virtual int command_completion_callback(const char* partial, c_utl_vector<c_utl_string>& commands) = 0;
};

class c_con_command_base
{
public:
	virtual ~c_con_command_base(void) = 0;
	virtual	bool is_command(void) const = 0;
	virtual bool is_flag_set(int flag) const = 0;
	virtual void add_flags(int add) = 0;
	virtual const char* get_name(void) const = 0;
	virtual const char* get_help_text(void) const = 0;
	virtual bool is_registered(void) const = 0;
	virtual void* get_dll_identifier() const = 0;
	virtual void create_base(const char* base_name, const char* base_help_string = 0, int base_flags = 0) = 0;
	virtual void init() = 0;

public:
	c_con_command_base* next;
	bool registered;
	const char* name;
	const char* help_string;
	int flags;

protected:
	static c_con_command_base* s_con_command_bases;
	static i_con_command_base_accessor* s_accessor;
};

class c_command
{
public:
	int arg_c() const;
	const char** arg_v() const;
	const char* arg_s() const;
	const char* get_command_string() const;
	const char* operator[](int index) const;
	const char* arg(int index) const;

	int argc;
	int argv0_size;
	char arg_s_buffer[command_max_length];
	char argv_buffer[command_max_length];
	const char* argv[command_max_argc];
};
inline int c_command::arg_c() const
{
	return argc;
}
inline const char** c_command::arg_v() const
{
	return argc ? (const char**)argv : nullptr;
}
inline const char* c_command::arg_s() const
{
	return argv0_size ? &arg_s_buffer[argv0_size] : "";
}
inline const char* c_command::get_command_string() const
{
	return argc ? arg_s_buffer : "";
}
inline const char* c_command::operator[](int index) const
{
	return arg(index);
}
inline const char* c_command::arg(int index) const
{
	if (index < 0 || index >= argc)
		return "";
	return argv[index];
}

class c_con_command : public c_con_command_base
{
public:
	virtual ~c_con_command(void) = 0;
	virtual	bool is_command(void) const = 0;
	virtual int auto_complete_suggest(const char* partial, c_utl_vector<c_utl_string>& commands) = 0;
	virtual bool can_auto_complete(void) = 0;
	virtual void dispatch(const c_command& command) = 0;

private:
	union
	{
		fn_command_callback_void_t fn_command_callback_v1;
		fn_command_callback_t fn_command_callback;
		i_command_callback* command_callback_interface;
	};

	union
	{
		fn_command_completion_callback fn_completion_callback;
		i_command_completion_callback* completion_callback_interface;
	};

	bool has_completion_callback : 1;
	bool using_new_command_callback : 1;
	bool using_command_callback_interface : 1;
};

class c_con_var : public c_con_command_base, public i_con_var
{
public:
	virtual ~c_con_var(void) {};
	virtual bool is_flag_set(int flag) const = 0;
	virtual const char* get_help_text(void) const = 0;
	virtual bool is_registered(void) const = 0;
	virtual const char* get_name(void) const = 0;
	virtual void add_flags(int add) = 0;
	virtual	bool is_command(void) const = 0;

	inline float get_float(void) const;
	inline int get_int(void) const;
	inline bool get_bool() const { return !!get_int(); }
	inline char const* get_string(void) const;

	virtual void set_value(const char* value) = 0;
	virtual void set_value(float value) = 0;
	virtual void set_value(int value) = 0;

private:
	virtual void internal_set_value(const char* value) = 0;
	virtual void internal_set_float_value(float new_value, bool force = false) = 0;
	virtual void internal_set_int_value(int value) = 0;
	virtual bool clamp_value(float& value) = 0;
	virtual void change_string_value(const char* temp_value, float old_value) = 0;
	virtual void init() = 0;

	int get_flags() { return parent->flags; }

public:
	c_con_var* parent;
	const char* default_value;
	char* string;
	int string_length;
	float float_value;
	int int_value;
	bool has_min;
	float min_val;
	bool has_max;
	float max_val;
	bool has_comp_min;
	float comp_min_val;
	bool has_comp_max;
	float comp_max_val;
	bool competitive_restrictions;
	fn_change_callback_t fn_change_callback;
};

inline float c_con_var::get_float(void) const
{
	return parent->float_value;
}

inline int c_con_var::get_int(void) const
{
	return parent->int_value;
}

inline const char* c_con_var::get_string(void) const
{
	if (flags & FCVAR_NEVER_AS_STRING)
		return "FCVAR_NEVER_AS_STRING";

	return (parent->string) ? parent->string : "";
}
