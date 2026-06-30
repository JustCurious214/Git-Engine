#pragma once

#include "Object.hpp"

#include <string>

#include "Storage.hpp"

namespace minigit
{

class ObjectDatabase
{
private:
Storage storage ; 
public:
    std::string store(const Object& object);

    bool exists(const std::string& hash) const;

	std::string load(const std::string& hash);
};

}
