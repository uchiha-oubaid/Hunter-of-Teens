#ifndef ASSETS_H_
#define ASSETS_H_

#include <iostream>

// TODO implement a texture loading system
// TODO implement hot reloading resources


typedef struct {
    const char *data;
    std::size_t count;
} String_View;

// TODO implement String_View functions
String_View sv(const char *cstring);
void chop_string_from_left(String_View  string, std::size_t n);
void chop_string_from_right(String_View string, std::size_t n);
void trim_string(String_View string);
String_View chop_string_until_delim(String_View string, char c);

const char *default_asset_config_file_path = "../assets.conf";

struct Assets {
    void loadTextures(const char *asset_path);
};


#endif //ASSETS_H_
