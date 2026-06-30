#pragma once

#include <string>

namespace minigit
{

enum class ObjectType
{
    Blob,
    Tree,
    Commit
};

class Object
{
public:
    virtual ~Object() = default;

    virtual ObjectType type() const = 0;

    virtual std::string serialize() const = 0;
};

}
