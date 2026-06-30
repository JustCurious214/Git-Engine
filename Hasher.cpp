#include "Hasher.hpp"

#include <functional>
#include <sstream>
#include <iomanip>

namespace minigit
{

std::string Hasher::hash(const std::string& data)
{
    std::size_t value = std::hash<std::string>{}(data);

    std::stringstream ss;

    ss << std::hex << value;

    return ss.str();
}

}
