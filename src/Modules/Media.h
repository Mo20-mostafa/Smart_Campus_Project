#ifndef MEDIA_H
#define MEDIA_H

#include "Resource.h"

class Media : public Resource {
private:
    std::string mediaType;

public:
    Media(int id, std::string name, double price, int stock, std::string type);
    void displayReport() const override;
};

#endif //