#pragma once

#include <string>

namespace minigit
{

class Hasher
{
public:
    static std::string hash(const std::string& data);
};

}
