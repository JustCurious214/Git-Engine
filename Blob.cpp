#include "Blob.hpp"

namespace minigit
{

Blob::Blob(const std::string& text)
    : data(text)
{
}

ObjectType Blob::type() const
{
    return ObjectType::Blob;
}

std::string Blob::serialize() const
{
    return "blob " +
           std::to_string(data.size()) +
           '\0' +
           data;
}

const std::string& Blob::content() const
{
    return data;
}

}
