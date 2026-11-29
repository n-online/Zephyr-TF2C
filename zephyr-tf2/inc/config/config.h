#pragma once

#include <vector>
#include <string>
#include <typeinfo>

#include <windows.h>

class c_config_var_base
{
public:
    const char* name = nullptr;
    void* ptr = nullptr;
    size_t      type_hash = 0;
};

inline std::vector<c_config_var_base*>& config_vars()
{
    static std::vector<c_config_var_base*> v;
    return v;
}

template<typename T>
class c_config_var : public c_config_var_base
{
public:
    c_config_var(const char* n, T def) : value(def)
    {
        name = n;
        ptr = &value;
        type_hash = typeid(T).hash_code();
        config_vars().push_back(this);
    }

    operator T& () { return value; }
    operator const T& () const { return value; }
    T* operator->() { return &value; }
    const T* operator->() const { return &value; }
    T* operator&() { return &value; }
    const T* operator&() const { return &value; }

    c_config_var& operator=(const T& v) { value = v; return *this; }

    T value;
};

std::string get_config_dir();
std::vector<std::string> list_configs();
bool save_config(const std::string& name);
bool load_config(const std::string& name);
bool delete_config(const std::string& name);
bool is_valid_config_name(const std::string& name);

inline std::string& active_config()
{
    static std::string name = "default";
    return name;
}