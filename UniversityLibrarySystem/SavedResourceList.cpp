#include "SavedResourceList.h"

bool SavedResourceList::addResource(const std::string& resourceId)
{
    if (resourceId.empty())
        return false;

    auto result = savedResourceIds.insert(resourceId);

    return result.second;
}


bool SavedResourceList::removeResource(const std::string& resourceId)
{
    return savedResourceIds.erase(resourceId) > 0;
}


bool SavedResourceList::contains(const std::string& resourceId) const
{
    return savedResourceIds.find(resourceId) != savedResourceIds.end();
}


const std::unordered_set<std::string>&
SavedResourceList::getSavedResourceIds() const
{
    return savedResourceIds;
}


void SavedResourceList::clear()
{
    savedResourceIds.clear();
}