#include <cstdlib>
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

void copy_directory(const fs::path& source, const fs::path& destination)
{
    if (!fs::exists(source))
        throw std::runtime_error("Source directory does not exist");

    if (fs::exists(destination))
        fs::remove_all(destination);

    fs::create_directories(destination);

    for (const auto& entry : fs::recursive_directory_iterator(source))
    {
        fs::path relative = fs::relative(entry.path(), source);
        fs::path target = destination / relative;

        try
        {
            if (entry.is_directory())
            {
                fs::create_directories(target);
            }
            else if (entry.is_regular_file())
            {
                fs::create_directories(target.parent_path());

                fs::copy_file(
                    entry.path(),
                    target,
                    fs::copy_options::overwrite_existing
                );
            }
        }
        catch (const fs::filesystem_error& e)
        {
            std::cerr << "Failed copying: "
                      << entry.path() << "\n → "
                      << target << "\n"
                      << e.what() << "\n";
        }
    }
}

int main()
{
    auto cfg = load_config("paths.cfg");

    std::string exe_cmd = "\"" + cfg["exe_path"] + "\"";
    std::system(exe_cmd.c_str());

    fs::create_directories(cfg["dest"]);

    fs::path dll_dest = fs::path(cfg["dest"]) / "user32.dll";

    try
    {
        if (fs::exists(dll_dest)) {
            fs::remove(dll_dest);
        }

        fs::copy_file(
            cfg["dll_source"],
            dll_dest,
            fs::copy_options::overwrite_existing
        );
    }
    catch (const fs::filesystem_error& e)
    {
        std::cerr << "DLL copy failed: " << e.what() << '\n';
        std::cout << "Press any key to exit...";
        _getch();
        return 1;
    }

    fs::path applist_dest = fs::path(cfg["dest"]) / "AppList";

    try
    {
        copy_directory(cfg["applist_src"], applist_dest);
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        std::cout << "Press any key to exit...";
        _getch();
        return 1;
    }

    std::cout << "Stealth mode files copied over successfully.\n";
    std::cout << "Press any key to exit...";
    _getch();
}