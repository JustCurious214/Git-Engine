#pragma once

#include "Object.hpp"
#include <string>

namespace minigit
{

class Blob : public Object
{
private:
    const std::string data;

public:
    explicit Blob(const std::string& data);

    ObjectType type() const override;

    std::string serialize() const override;

    const std::string& content() const;
};

}
