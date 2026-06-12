#include "./assets.hpp"
#include <cstddef>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>
#include <cstring>

Assets assets = {};

String_View sv(const char *cstring){
    return (String_View) {
        .data = cstring,
        .count = std::strlen(cstring)
    };
}

void chop_string_from_left(String_View  string, std::size_t n){
    if (string.count == 0) {
        std::cout << "ERROR: EMPTY STRING VIEW\n";
        exit(1);
    }
    string.count -= n;
    string.data += n;
}
void chop_string_from_right(String_View string, std::size_t n) {
    if (string.count == 0) {
        std::cout << "ERROR: EMPTY STRING VIEW\n";
        exit(1);
    }
    string.count -= n;
    string.data -= n;
}
void trim_string(String_View string) {
    if (string.count == 0) {
        std::cout << "ERROR: EMPTY STRING VIEW\n";
        exit(1);
    }
    std::size_t i = 0;
    while (i <= string.count - 1 && std::isspace(string.data[i])) {
        i++;
        chop_string_from_left(string, 1);
    }
    std::size_t j = string.count - 1;
    while (j >= 0 && std::isspace(string.data[j])) {
        j--;
        chop_string_from_right(string, 1);
    } 
}
String_View chop_string_until_delim(String_View string, char c) {
    if (string.count == 0) {
        std::cout << "ERROR: EMPTY STRING VIEW\n";
        exit(1);
    }
    std::size_t count = 0;
    // HELLO, WORLD
    //      ^
    while (count <= string.count && string.data[count] != c) {
        count++;
    }

    if (count <= string.count) {
        String_View result = {
            .data = string.data,
            .count = count // HELLO
        };
        chop_string_from_left(string, count + 1);
        return result;
    }else {
        String_View result = string;
        chop_string_from_left(string, string.count);
        return result;
    }
}

void Assets::loadTextures(const char *asset_path) {
    std::FILE *f = std::fopen(asset_path, "rb");
    if (!f) {
        std::cout << "ERROR: FILE '" << asset_path << "' NOT FOUND\n";
        exit(1);
    }
    std::size_t buffer_size = 1024*1024; // 1MB buffer size
    char *buffer[buffer_size];

    std::size_t readed_bytes = 
        std::fread(buffer, sizeof(char), buffer_size, f);


    String_View file_result = {
        .data = *buffer,
        .count = readed_bytes
    };

    while (file_result.count > 0) {
        String_View *file_line = chop_string_until_delim(file_result, '\n');
        std::cout << file_line << std::endl;
    }
}

Assets::loadAssets(default_asset_config_file_path);
