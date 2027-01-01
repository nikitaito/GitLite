#ifndef BLOB_H
#define BLOB_H

#include <string>

class Blob {
    private:
        std::string data_;
        
    public:
        explicit Blob(std::string data);

        const std::string& data() const;

        std::string serialize() const;
        static Blob deserialize(const std::string& raw);
};


#endif // BLOB_H

