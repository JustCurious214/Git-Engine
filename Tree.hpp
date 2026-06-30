#pragma once

#include "Object.hpp"

#include <string>
#include <vector>

namespace minigit
{

struct TreeEntry
{
    std::string name;
    std::string hash;
    ObjectType type;
};

class Tree : public Object
{
private:
    std::vector<TreeEntry> entries;

public:
    void addEntry(const TreeEntry& entry);

    ObjectType type() const override;

    std::string serialize() const override;

    const std::vector<TreeEntry>& getEntries() const;
};

}
