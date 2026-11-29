#pragma once

#include "bitbuf.h"
#include "definitions.h"

class key_values;
class c_game_event;

class i_base_interface
{
public:
    virtual ~i_base_interface() = default;
};

class i_game_event
{
public:
    virtual ~i_game_event() = default;

    virtual const char* get_name() const = 0;
    virtual bool is_reliable() const = 0;
    virtual bool is_local() const = 0;
    virtual bool is_empty(const char* key_name = nullptr) = 0;

    virtual bool get_bool(const char* key_name = nullptr, bool default_value = false) = 0;
    virtual int get_int(const char* key_name = nullptr, int default_value = 0) = 0;
    virtual float get_float(const char* key_name = nullptr, float default_value = 0.0f) = 0;
    virtual const char* get_string(const char* key_name = nullptr, const char* default_value = "") = 0;

    virtual void set_bool(const char* key_name, bool value) = 0;
    virtual void set_int(const char* key_name, int value) = 0;
    virtual void set_float(const char* key_name, float value) = 0;
    virtual void set_string(const char* key_name, const char* value) = 0;
};

class i_game_event_listener2
{
public:
    virtual ~i_game_event_listener2() = default;
    virtual void fire_game_event(i_game_event* event) = 0;
};

class i_game_event_manager2 : public i_base_interface
{
public:
    virtual ~i_game_event_manager2() = default;

    virtual int load_events_from_file(const char* filename) = 0;
    virtual void reset() = 0;

    virtual bool add_listener(i_game_event_listener2* listener, const char* name, bool server_side) = 0;
    virtual bool find_listener(i_game_event_listener2* listener, const char* name) = 0;
    virtual void remove_listener(i_game_event_listener2* listener) = 0;

    virtual i_game_event* create_event(const char* name, bool force = false) = 0;
    virtual bool fire_event(i_game_event* event, bool dont_broadcast = false) = 0;
    virtual bool fire_event_client_side(i_game_event* event) = 0;
    virtual i_game_event* duplicate_event(i_game_event* event) = 0;
    virtual void free_event(i_game_event* event) = 0;

    virtual bool serialize_event(i_game_event* event, bf_write* buf) = 0;
    virtual i_game_event* unserialize_event(bf_read* buf) = 0;
};

class i_game_event_listener
{
public:
    virtual ~i_game_event_listener() = default;
    virtual void fire_game_event(key_values* event) = 0;
};

class i_game_event_manager : public i_base_interface
{
public:
    virtual ~i_game_event_manager() = default;

    virtual int load_events_from_file(const char* filename) = 0;
    virtual void reset() = 0;

    virtual key_values* get_event(const char* name) = 0;

    virtual bool add_listener(i_game_event_listener* listener, const char* event, bool server_side) = 0;
    virtual bool add_listener(i_game_event_listener* listener, bool server_side) = 0;
    virtual void remove_listener(i_game_event_listener* listener) = 0;

    virtual bool fire_event(key_values* event) = 0;
    virtual bool fire_event_server_only(key_values* event) = 0;
    virtual bool fire_event_client_only(key_values* event) = 0;

    virtual bool serialize_key_values(key_values* event, bf_write* buf, c_game_event* event_type = nullptr) = 0;
    virtual key_values* unserialize_key_value(bf_read* msg) = 0;
};