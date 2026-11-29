#include "config.h"

#include <nlohmann/json.hpp>
#include <fstream>
#include <filesystem>
#include <algorithm>

#include <imgui/imgui.h>

namespace fs = std::filesystem;

std::string get_config_dir()
{
    char exe_path[MAX_PATH]{};
    if (GetModuleFileNameA(nullptr, exe_path, MAX_PATH) == 0)
        return "zephyr_configs";

    std::string full(exe_path);
    size_t slash = full.find_last_of("\\/");
    if (slash == std::string::npos)
        return "zephyr_configs";

    std::string tf2_folder = full.substr(0, slash);
    std::string zephyr_dir = tf2_folder + "\\zephyr";
    std::string config_dir = zephyr_dir + "\\configs";

    CreateDirectoryA(zephyr_dir.c_str(), nullptr);
    CreateDirectoryA(config_dir.c_str(), nullptr);
    return config_dir;
}

bool is_valid_config_name(const std::string& name)
{
    if (name.empty() || name.size() > 64)
        return false;

    constexpr const char* forbidden = "\\/:*?\"<>|";
    for (char c : name)
        if (std::strchr(forbidden, c))
            return false;

    return true;
}

std::vector<std::string> list_configs()
{
    std::vector<std::string> names;

    std::error_code ec;
    for (auto& entry : fs::directory_iterator(get_config_dir(), ec))
    {
        if (!entry.is_regular_file())
            continue;
        if (entry.path().extension() != ".json")
            continue;
        names.push_back(entry.path().stem().string());
    }

    std::sort(names.begin(), names.end());
    return names;
}

bool save_config(const std::string& name)
{
    if (!is_valid_config_name(name))
        return false;

    nlohmann::json j;
    for (auto* v : config_vars())
    {
        if (v->type_hash == typeid(bool).hash_code())
            j[v->name] = *static_cast<bool*>(v->ptr);
        else if (v->type_hash == typeid(int).hash_code())
            j[v->name] = *static_cast<int*>(v->ptr);
        else if (v->type_hash == typeid(float).hash_code())
            j[v->name] = *static_cast<float*>(v->ptr);
        else if (v->type_hash == typeid(std::string).hash_code())
            j[v->name] = *static_cast<std::string*>(v->ptr);
        else if (v->type_hash == typeid(ImVec4).hash_code())
        {
            auto* vec = static_cast<ImVec4*>(v->ptr);
            j[v->name] = { vec->x, vec->y, vec->z, vec->w };
        }
        else if (v->type_hash == typeid(ImColor).hash_code())
        {
            auto* col = static_cast<ImColor*>(v->ptr);
            j[v->name] = { col->Value.x, col->Value.y, col->Value.z, col->Value.w };
        }
    }

    const std::string path = get_config_dir() + "\\" + name + ".json";
    const std::string tmp = path + ".tmp";

    {
        std::ofstream f(tmp);
        if (!f.is_open())
            return false;
        f << j.dump(4);
    }

    std::error_code ec;
    fs::remove(path, ec);
    fs::rename(tmp, path, ec);

    if (!ec)
        active_config() = name;

    return !ec;
}

bool load_config(const std::string& name)
{
    if (!is_valid_config_name(name))
        return false;

    std::ifstream f(get_config_dir() + "\\" + name + ".json");
    if (!f.is_open())
        return false;

    nlohmann::json j;
    try { f >> j; }
    catch (...) { return false; }

    for (auto* v : config_vars())
    {
        if (!j.contains(v->name))
            continue;

        try
        {
            // yuck
            if (v->type_hash == typeid(bool).hash_code())
                *static_cast<bool*>(v->ptr) = j[v->name].get<bool>();
            else if (v->type_hash == typeid(int).hash_code())
                *static_cast<int*>(v->ptr) = j[v->name].get<int>();
            else if (v->type_hash == typeid(float).hash_code())
                *static_cast<float*>(v->ptr) = j[v->name].get<float>();
            else if (v->type_hash == typeid(std::string).hash_code())
                *static_cast<std::string*>(v->ptr) = j[v->name].get<std::string>();
            else if (v->type_hash == typeid(ImVec4).hash_code())
            {
                auto* vec = static_cast<ImVec4*>(v->ptr);
                vec->x = j[v->name][0]; vec->y = j[v->name][1];
                vec->z = j[v->name][2]; vec->w = j[v->name][3];
            }
            else if (v->type_hash == typeid(ImColor).hash_code())
            {
                auto* col = static_cast<ImColor*>(v->ptr);
                col->Value.x = j[v->name][0]; col->Value.y = j[v->name][1];
                col->Value.z = j[v->name][2]; col->Value.w = j[v->name][3];
            }
        }
        catch (...) {}
    }

    active_config() = name;
    return true;
}

bool delete_config(const std::string& name)
{
    if (!is_valid_config_name(name))
        return false;

    std::error_code ec;
    return fs::remove(get_config_dir() + "\\" + name + ".json", ec);
}