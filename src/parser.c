#include "parser.h"

#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define PARSER_BUFFER_SIZE 512

static void trim(char *text) {
    char *start = text;
    char *end;

    while (*start != '\0' && isspace((unsigned char)*start)) {
        ++start;
    }

    if (start != text) {
        memmove(text, start, strlen(start) + 1);
    }

    end = text + strlen(text);
    while (end > text && isspace((unsigned char)end[-1])) {
        --end;
    }
    *end = '\0';
}

static void strip_comment(char *text) {
    for (size_t i = 0; text[i] != '\0'; ++i) {
        if (text[i] == '#') {
            text[i] = '\0';
            return;
        }
        if (text[i] == ';') {
            text[i] = '\0';
            return;
        }
        if (text[i] == '/' && text[i + 1] == '/') {
            text[i] = '\0';
            return;
        }
    }
}

static int copy_token(char *dest, size_t dest_size, const char *src) {
    size_t len = strlen(src);
    if (len >= dest_size) {
        return -1;
    }
    memcpy(dest, src, len + 1);
    return 0;
}

int parse_line(const char *line, ParsedLine *out) {
    char buffer[PARSER_BUFFER_SIZE];
    char *cursor;
    char *token;
    char *save_ptr = 0;
    char *colon;

    if (line == 0 || out == 0) {
        return -1;
    }

    memset(out, 0, sizeof(*out));

    if (strlen(line) >= sizeof(buffer)) {
        return -1;
    }

    strcpy(buffer, line);
    strip_comment(buffer);
    trim(buffer);

    if (buffer[0] == '\0') {
        return 0;
    }

    cursor = buffer;
    colon = strchr(cursor, ':');
    if (colon != 0) {
        *colon = '\0';
        trim(cursor);
        if (cursor[0] == '\0' || copy_token(out->label, sizeof(out->label), cursor) != 0) {
            return -1;
        }
        out->has_label = 1;
        cursor = colon + 1;
        trim(cursor);
        if (cursor[0] == '\0') {
            return 0;
        }
    }

    token = strtok_r(cursor, " \t,\r\n", &save_ptr);
    if (token == 0) {
        return 0;
    }

    if (copy_token(out->mnemonic, sizeof(out->mnemonic), token) != 0) {
        return -1;
    }
    out->has_instruction = 1;

    while ((token = strtok_r(0, " \t,\r\n", &save_ptr)) != 0) {
        if (out->operand_count >= MAX_OPERANDS) {
            return -1;
        }
        if (copy_token(out->operands[out->operand_count], sizeof(out->operands[0]), token) != 0) {
            return -1;
        }
        ++out->operand_count;
    }

    return 0;
}
