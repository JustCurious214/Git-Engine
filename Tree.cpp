#include "Tree.hpp"

namespace minigit
{

void Tree::addEntry(const TreeEntry& entry)
{
    entries.push_back(entry);
}

ObjectType Tree::type() const
{
    return ObjectType::Tree;
}

std::string Tree::serialize() const
{
    std::string result;

    for(const auto& entry : entries)
    {
        result += entry.name + " ";

        result += entry.hash + " ";

        result += (entry.type == ObjectType::Blob ?
                   "blob\n" :
                   "tree\n");
    }

    return result;
}

const std::vector<TreeEntry>& Tree::getEntries() const
{
    return entries;
}

}
