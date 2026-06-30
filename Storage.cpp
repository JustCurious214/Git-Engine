#include "Storage.hpp"

#include <filesystem>
#include <fstream>


	namespace minigit
{

bool Storage::createDirectory(const std::filesystem::path& path)
{
    return std::filesystem::create_directories(path);
}

bool Storage::writeFile(const std::filesystem::path& path,
                        const std::string& content)
{
    std::ofstream file(path);

    if (!file)
        return false;

    file << content;
    return true;
}

bool Storage::exists(const std::filesystem::path& path)
{
    return std::filesystem::exists(path);
}

	bool Storage::writeBinary(const std::filesystem::path& path,
                          const std::string& data)
{
    std::ofstream file(path, std::ios::binary);

    if (!file)
        return false;

    file.write(data.data(), data.size());

    return true;
}




bool Storage::readBinary(const std::filesystem::path& path,
                         std::string& data)
{
    std::ifstream file(path, std::ios::binary);

    if (!file)
        return false;

    data.assign((std::istreambuf_iterator<char>(file)),
                std::istreambuf_iterator<char>());

    return true;
}

bool Storage::createFile(const std::filesystem::path& path)
{
    std::ofstream file(path);

    return file.good();
}

bool Storage::readFile(const std::filesystem::path& path,
                       std::string& content)
{
    std::ifstream file(path);

    if(!file)
        return false;

    content.assign(
        (std::istreambuf_iterator<char>(file)),
        std::istreambuf_iterator<char>());

    return true;
}
}
