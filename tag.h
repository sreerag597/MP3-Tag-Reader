#ifndef TAG_H
#define TAG_H

#include <stdio.h>

// Function Declarations
int validate_mp3(const char *filename);
int validate_tag_header(FILE *fp);
void view_tags(const char *filename);
void edit_tags(const char *filename, char field, const char *newdata);
void help(void);
unsigned int big_to_little(unsigned char bytes[4]);

#endif
