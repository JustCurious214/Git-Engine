#pragma once

#include "Object.hpp"

#include <string>

namespace minigit
{

class Commit : public Object
{
private:
    std::string treeHash;
    std::string parentHash;
    std::string message;

public:
    Commit(const std::string& treeHash,
           const std::string& parentHash,
           const std::string& message);

    ObjectType type() const override;

    std::string serialize() const override;
};

}
