#include "ObjectDatabase.hpp"

#include "Hasher.hpp"

#include <filesystem>
#include <fstream>

namespace minigit
{

	std::string ObjectDatabase::store(const Object& object)
{
    std::string serialized = object.serialize();

    std::string hash = Hasher::hash(serialized);

    std::filesystem::path path = ".mygit/objects/" + hash;

    if (!storage.exists(path)) storage.writeBinary(path, serialized);


    return hash;
}


bool ObjectDatabase::exists(const std::string& hash) const
{
    return std::filesystem::exists(".mygit/objects/" + hash);
}

std::string ObjectDatabase::load(const std::string& hash)
{
    std::string data;

    storage.readBinary(".mygit/objects/" + hash, data);

    return data;
}


}
