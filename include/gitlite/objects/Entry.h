#ifndef ENTRY_H
#define ENTRY_H

#include <string>
#include "gitlite/objects/ObjectType.h"

class Entry {
    private:
        std::string name_;
        ObjectType type_;
        std::string hash_;

    public:
        Entry(std::string name, ObjectType type, std::string hash);

        const std::string& name() const;
        ObjectType type() const;
        const std::string& hash() const;

};


#endif // ENTRY_H


