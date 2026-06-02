#pragma once

#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <mutex>

inline std::mutex log_mutex;

inline std::string GetCurrentTime()
{
    auto now = std::chrono::system_clock::now();

    auto now_sec = std::chrono::time_point_cast<std::chrono::seconds>(now);
    std::time_t time = std::chrono::system_clock::to_time_t(now_sec);
    std::tm *local_time = std::localtime(&time);

    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now - now_sec).count();

    std::ostringstream oss;
    oss << std::put_time(local_time, "%Y-%m-%d %H:%M:%S")
        << "." << std::setfill('0') << std::setw(3) << ms;

    return "[" + oss.str() + "] ";
}

namespace logtap
{
    inline std::ofstream createFile(const std::string &filename = "log")
    {
        std::filesystem::path filePath = filename + ".txt";

        if (std::filesystem::exists(filePath))
        {
            int logsAmount = 0;
            while (std::filesystem::exists(filename + "_" + std::to_string(logsAmount + 1) + ".txt"))
            {
                logsAmount++;
            }

            for (int i = logsAmount; i >= 1; i--)
            {
                std::filesystem::path old_name = filename + "_" + std::to_string(i) + ".txt";
                std::filesystem::path new_name = filename + "_" + std::to_string(i + 1) + ".txt";

                try
                {
                    std::filesystem::rename(old_name, new_name);
                }
                catch (const std::filesystem::filesystem_error &e)
                {
                    std::cerr << "Error rotating file: " << e.what() << '\n';
                }
            }

            try
            {
                std::filesystem::rename(filePath, filename + "_1.txt");
            }
            catch (const std::filesystem::filesystem_error &e)
            {
                std::cerr << "Error moving base file: " << e.what() << '\n';
            }
        }

        return std::ofstream(filename + ".txt");
    }

    inline void Log(std::ofstream &file, const std::string &log)
    {
        std::lock_guard<std::mutex> lock(log_mutex);

        if (!file.is_open())
        {
            std::cerr << "Error: File is not open\n";
            return;
        }
        file << GetCurrentTime() << "[INFO] " << log << "\n";
    }

    inline void LogWarning(std::ofstream &file, const std::string &log)
    {
        std::lock_guard<std::mutex> lock(log_mutex);

        if (!file.is_open())
        {
            std::cerr << "Error: File is not open\n";
            return;
        }
        file << GetCurrentTime() << "[WARN] " << log << "\n";
    }

    inline void LogError(std::ofstream &file, const std::string &log)
    {
        std::lock_guard<std::mutex> lock(log_mutex);

        if (!file.is_open())
        {
            std::cerr << "Error: File is not open\n";
            return;
        }
        file << GetCurrentTime() << "[ERROR] " << log << "\n";
    }
};
