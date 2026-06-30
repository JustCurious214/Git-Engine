#include "Commit.hpp"

namespace minigit
{

Commit::Commit(const std::string& treeHash,
               const std::string& parentHash,
               const std::string& message)
    : treeHash(treeHash),
      parentHash(parentHash),
      message(message)
{
}

ObjectType Commit::type() const
{
    return ObjectType::Commit;
}

std::string Commit::serialize() const
{
    std::string body;

    body += "tree " + treeHash + "\n";

    if (!parentHash.empty())
        body += "parent " + parentHash + "\n";

    body += "message " + message + "\n";

    return "commit " + std::to_string(body.size()) + '\0' + body;
}

}
