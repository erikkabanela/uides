#pragma once

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#include "../cjson/cJSON.h"
#include "../include/raylib.h"

void parse_color_item(const cJSON* color_item, unsigned int* color_hex) {
    char hex_str[10];
    int i;

    // Skip the first character (usually '#')
    for (i = 1; color_item->valuestring[i] != '\0'; i++) {
        hex_str[i - 1] = color_item->valuestring[i];
    }
    hex_str[i - 1] = '\0';
    strcat(hex_str, "ff");

    *color_hex = (unsigned int)strtoul(hex_str, NULL, 16);
}

int parse_colors(const char* filename, unsigned int* bg_colorhex, unsigned int* fg_colorhex, unsigned int* text_colorhex){
    FILE* file = fopen(filename, "rb");

    if(file == NULL){
        printf("Could not open file...\n");
        return -1;
    }

    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    rewind(file);

    char* string = (char*) malloc(length + 1);
    fread(string, 1, length, file);
    string[length] = '\0';

    fclose(file);

    cJSON* json = cJSON_Parse(string);

    if(json == NULL){
        const char* error = cJSON_GetErrorPtr();
        if(error != NULL){
            fprintf(stderr, "Error: %s\n", error);
        }

        free(string);
        return 1;
    }

    const cJSON* colors = cJSON_GetObjectItemCaseSensitive(json, "colors");

    if(colors != NULL){
        const cJSON* mode_dark = cJSON_GetObjectItemCaseSensitive(colors, "dark");
        const cJSON* mode_light = cJSON_GetObjectItemCaseSensitive(colors, "light");

        if(mode_dark != NULL){
            cJSON* color_name = NULL;
            cJSON_ArrayForEach(color_name, mode_dark){
                if (strcmp(color_name->string, "background") == 0) {
                    parse_color_item(color_name, bg_colorhex);
                }
                else if (strcmp(color_name->string, "surface_container_highest") == 0) {
                    parse_color_item(color_name, fg_colorhex);
                }
                else if (strcmp(color_name->string, "on_primary_container") == 0) {
                    parse_color_item(color_name, text_colorhex);
                }
            }
        }
    }

    char* pretty_json = cJSON_Print(json);

    FILE* out = fopen(filename, "w");

    if (out == NULL) {
        perror("Failed to open output file");
        cJSON_Delete(json);
        free(pretty_json);
        free(string);
        return 1;
    }

    fputs(pretty_json, out);
    fclose(out);

    cJSON_Delete(json);
    
    free(pretty_json);
    free(string);

    return 0;
}