#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tag.h"

int main(int argc, char *argv[])
{
    if (argc < 2)        //argc - no of cmnd line argmnts argv - array of arg strings
    {
        printf("Usage:\n");
        printf("👁️  To view please pass like:  %s -v mp3filename\n", argv[0]);
        printf("✏️  To edit please pass like:  %s -e mp3filename\n", argv[0]);
        printf("💡 To get help pass like:  %s --help\n", argv[0]);
        return 1;
    }

    char *option = argv[1];

    if (strcmp(option, "--help") == 0)
    {
        help();
        return 0;
    }

    if (argc < 3)
    {
        printf("Error: Please provide an MP3 filename or correct command.\n");
        printf("Usage: %s -v|-e mp3filename\n", argv[0]);
        return 1;
    }

    char *filename = argv[2];

    if (!validate_mp3(filename))
    {
        return 1;
    }

    if (strcmp(option, "-v") == 0)
    {
        view_tags(filename);
    }
    else if (strcmp(option, "-e") == 0)
    {
        char field, newdata[100];  //field store single char sel    newdata - buffer to hold new tag
        printf("🎵 t - Title\n🎙️  a - Artist\n💽 A - Album\n📆 y - Year\n📄 g - Content\n💬 c - Comment\n");
        printf("Enter field to edit : ");
        scanf(" %c", &field);
        getchar();

        printf("Enter new value: ");
        fgets(newdata, 100, stdin);
        newdata[strcspn(newdata, "\n")] = 0;   //trims trailing newline

        edit_tags(filename, field, newdata);
        
    }
    else
    {
        printf("Invalid option! Use --help for help.\n");
    }

    return 0;
}
