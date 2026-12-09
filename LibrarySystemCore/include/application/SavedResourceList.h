#pragma once

#include <string>
#include <unordered_set>

class SavedResourceList
{
private:
    std::unordered_set<std::string> savedResourceIds;

public:
    bool addResource(const std::string& resourceId);

    bool removeResource(const std::string& resourceId);

    bool contains(const std::string& resourceId) const;

    const std::unordered_set<std::string>& getSavedResourceIds() const;

    void clear();
};
