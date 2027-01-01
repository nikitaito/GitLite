#ifndef TREE_H
#define TREE_H

#include <string>
#include <vector>
#include "gitlite/objects/Entry.h"

class Tree {
    private:
        std::vector<Entry> entries_; 
         
    public:
        Tree() = default;
        explicit Tree(std::vector<Entry> entries);

        const std::vector<Entry>& entries() const;

        std::string serialize() const;
        static Tree deserialize(const std::string& raw);

};


#endif // TREE_H


