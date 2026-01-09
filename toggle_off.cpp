#include <filesystem>
#include <fstream>
#include <unordered_map>
#include <string>
#include <iostream>
#include <conio.h>

namespace fs = std::filesystem;

std::unordered_map<std::string, std::string> load_config(const std::string& file)
{
    std::ifstream in(file);
    std::unordered_map<std::string, std::string> cfg;
    std::string line;

    while (std::getline(in, line))
    {
        auto pos = line.find('=');
        if (pos != std::string::npos)
            cfg[line.substr(0, pos)] = line.substr(pos + 1);
    }
    return cfg;
}

int main()
{
    auto cfg = load_config("paths.cfg");

    fs::path dest = cfg["dest"];
    fs::path dll_path = dest / "user32.dll";
    fs::path applist_path = dest / "AppList";

    try
    {
        if (fs::exists(dll_path))
        {
            fs::remove(dll_path);
            std::cout << "Deleted: " << dll_path << '\n';
        }
        else
        {
            std::cout << "DLL not found: " << dll_path << '\n';
            std::cout << "Press any key to exit...";
            _getch();
            return 1;
        }

        if (fs::exists(applist_path))
        {
            fs::remove_all(applist_path);
            std::cout << "Deleted folder: " << applist_path << '\n';
        }
        else
        {
            std::cout << "AppList folder not found: " << applist_path << '\n';
            std::cout << "Press any key to exit...";
            _getch();
            return 1;
        }
    }
    catch (const fs::filesystem_error& e)
    {
        std::cerr << "Deletion failed: " << e.what() << '\n';
        std::cout << "Press any key to exit...";
        _getch();
        return 1;
    }

    std::cout << "Steath mode file removal complete.\n";
    std::cout << "Press any key to exit...";
    _getch();
}
