#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
#include <conio.h>

std::string strip_quotes(std::string s)
{
    if (s.size() >= 2 &&
        ((s.front() == '"' && s.back() == '"') ||
         (s.front() == '\'' && s.back() == '\'')))
    {
        s = s.substr(1, s.size() - 2);
    }
    return s;
}

std::string normalize_path(const std::string& input)
{
    std::string cleaned = strip_quotes(input);
    return std::filesystem::path(cleaned).lexically_normal().string();
}

int main()
{
    std::ofstream cfg("paths.cfg");
    if (!cfg)
    {
        std::cerr << "Failed to create config file\n";
        std::cout << "Press any key to exit...";
        _getch();
        return 1;
    }

    std::string exe, dllSrc, appSrc, dst;

    std::cout << "Enter path for DeleteSteamAppCache.exe: ";
    std::getline(std::cin, exe);
    exe = normalize_path(exe);

    std::cout << "Enter path for user32.dll: ";
    std::getline(std::cin, dllSrc);
    dllSrc = normalize_path(dllSrc);

    std::cout << "Enter path for AppList folder: ";
    std::getline(std::cin, appSrc);
    appSrc = normalize_path(appSrc);
    
    std::cout << "Enter destination (Steam) directory: ";
    std::getline(std::cin, dst);
    dst = normalize_path(dst);

    cfg << "exe_path=" << exe << '\n';
    cfg << "dll_source=" << dllSrc << '\n';
    cfg << "applist_src=" << appSrc << '\n';
    cfg << "dest=" << dst << '\n';

    std::cout << "Paths saved to paths.cfg\n";
}
