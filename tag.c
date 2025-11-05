#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tag.h"

// Convert big-endian bytes to little-endian integer
unsigned int big_to_little(unsigned char bytes[4])
{
    return (bytes[0] << 24) | (bytes[1] << 16) | (bytes[2] << 8) | bytes[3];
}

// Common fn to read and validate ID3 header
int read_id3_header(FILE *fp)
{
    unsigned char header[10];
    fseek(fp, 0, SEEK_SET);


    if (fread(header, 1, 10, fp) != 10)
    {
        printf("Error: Could not read header.\n");
        return 0;
    }

    if (header[0] != 'I' || header[1] != 'D' || header[2] != '3')
    {
        printf("Error: No ID3v2 tag found in this file.\n");
        return 0;
    }

    return 1; // Valid header
}

// Validate MP3 file and ID3v2 tag
int validate_mp3(const char *filename)
{
    if (!strstr(filename, ".mp3"))
    {
        printf("Error: File must have .mp3 extension.\n");
        return 0;
    }

    FILE *fp = fopen(filename, "rb");
    if (!fp)
    {
        printf("Error: Cannot open file.\n");
        return 0;
    }

    int valid = read_id3_header(fp);
    fclose(fp);
    return valid;
}

// Display all ID3v2 tags
void view_tags(const char *filename)
{
    FILE *fp = fopen(filename, "rb");
    if (!fp)
    {
        printf("Error: Cannot open file.\n");
        return;
    }

    if (!read_id3_header(fp))
    {
        fclose(fp);
        return;
    }

    printf("\n-------------------------------------------------\n");
    printf("-------MP3 TAG READER AND EDITOR FOR ID3v2-------\n");
    printf("-------------------------------------------------\n");

    char frame[5] = {0};
    unsigned char size_bytes[4];

    while (fread(frame, 1, 4, fp) == 4)
    {
        if (frame[0] == 0)
            break;

        if (fread(size_bytes, 1, 4, fp) != 4)
            break;

        fseek(fp, 2, SEEK_CUR); // skip flags
                                                        //4byte int to 28 bit int
        int size = ((size_bytes[0] & 0x7F) << 21) |     //keep only low 7 bits , moves to pos(21-27)
                   ((size_bytes[1] & 0x7F) << 14) |     //other 7 bits to pos (14-20)
                   ((size_bytes[2] & 0x7F) << 7) |      //next 7 bits to pos (7-13)
                   (size_bytes[3] & 0x7F);             //(0-6) no shift

        if (size <= 0)
            continue;

        char *data = malloc(size + 1); //dynamically allocates memory with +1 for null char
        if (!data)
        {
            printf("Memory allocation failed.\n");
            break;
        }

        fread(data, 1, size, fp);             //read size bytes of frame content to data(loads to memory)
        data[size] = '\0';
        char *text = data + 1; // skip encoding byte

        if (strcmp(frame, "TIT2") == 0)
            printf("🎵 Title    :   %s\n", text);
        else if (strcmp(frame, "TPE1") == 0)
            printf("🎙️  Artist   :   %s\n", text);
        else if (strcmp(frame, "TALB") == 0)
            printf("💽 Album    :   %s\n", text);
        else if (strcmp(frame, "TYER") == 0)
            printf("📆 Year     :   %s\n", text);
        else if (strcmp(frame, "TCON") == 0)
            printf("📄 Content  :   %s\n", text);
        else if (strcmp(frame, "COMM") == 0)
            printf("💬 Comment  :   %s\n", text);
        
        free(data);
    }

    printf("-------------------------------------------------\n");
    printf("----------DETAILS DISPLAYED SUCCESSFULLY---------\n");

    fclose(fp);
}

void edit_tags(const char *filename, char field, const char *newdata)
{
    FILE *fp1=fopen(filename,"rb");
    if(!fp1)
    {
        printf("Error ! Cannot open file.\n");
        return ;
    } 
    
    FILE *fp2=fopen("new.mp3","wb");
    if(!fp2)
    {
        printf("Error ! Cannot open new file.\n");
        fclose(fp1);
        return ;
    }
    char frame_id[5]={0};
    switch(field)
    {
        case 't':
                strcpy(frame_id,"TIT2");
                break;

        case 'a':
                strcpy(frame_id,"TPE1");
                break;

        case 'A':
                strcpy(frame_id,"TALB");
                break;

        case 'y':
                strcpy(frame_id,"TYER");
                break;

        case 'g':
                strcpy(frame_id,"TCON");
                break;

        case 'c':
                strcpy(frame_id,"COMM");
                break;

        default:
                printf("Invalid field option.\n");
                fclose(fp1);
                fclose(fp2);
                remove("new.mp3");
                return ;
    }
    unsigned char header[10];
    if(fread(header,1,10,fp1)!=10)
    {
        printf("Error reading ID3 header.\n");
        fclose(fp1);
        fclose(fp2);
        remove("new.mp3");
        return ;
    }
    fwrite(header,1,10,fp2);

    char frame[5]={0};   //hold 4 byte frame id
    unsigned char size_bytes[4];  //hold 4 byte frame size
    unsigned char flags[2];       //hold 2 flag bytes
    int found=0;

    while(fread(frame,1,4,fp1)==4) //reads frame ids 4 bytes at a time
    {
        if(frame[0]==0)
        {
            fputc(0,fp2);
            break;
        }
        if(fread(size_bytes,1,4,fp1)!=4)
        {
            break;
        }
        if(fread(flags,1,2,fp1)!=2)
        {
            break;
        }

        unsigned int size=((size_bytes[0] & 0x7F) << 21) |  // convert to int size
                          ((size_bytes[1] & 0x7F) << 14) |
                          ((size_bytes[2] & 0x7F) << 7)  |
                          (size_bytes[3] & 0x7F);

        unsigned char *data=malloc(size);
        if(!data)
        {
            printf("Memory allocation failed.\n");
            break;
        }
        fread(data,1,size,fp1);

        if(strcmp(frame,frame_id)==0)
        {
            found=1;
            fwrite(frame_id,1,4,fp2);
            unsigned int new_size=strlen(newdata)+1;  //+1 for text encoding byte
            unsigned char new_size_bytes[4];
            new_size_bytes[0]=(new_size >> 21) & 0x7F;   //new size back to 4 bytes
            new_size_bytes[1]=(new_size >> 14) & 0x7F;
            new_size_bytes[2]=(new_size >> 7) & 0x7F;
            new_size_bytes[3]=new_size & 0x7F;

            fwrite(new_size_bytes,1,4,fp2);
            fwrite(flags,1,2,fp2);

            unsigned char encoding=0;   //defines encoding byte
            fwrite(&encoding,1,1,fp2);  //writes single byte to new file
            fwrite(newdata,1,strlen(newdata),fp2);

            printf("Updated %s tag✅\n",frame_id);
        }
        else
        {
            fwrite(frame,1,4,fp2);
            fwrite(size_bytes,1,4,fp2);
            fwrite(flags,1,2,fp2);
            fwrite(data,1,size,fp2);
        }
        free(data);
    }

    int ch;
    while((ch=fgetc(fp1))!=EOF)
    {
        fputc(ch,fp2);
    }
    

    fclose(fp1);
    fclose(fp2);

    remove(filename);
    rename("new.mp3",filename);

    if(found)
    {
        printf("Tag successfully updated in %s✅\n",filename);
    }
    else
    {
        printf("Tag not found in %s - no changes made.\n",filename);
    }
}
// Help menu
void help()
{
    printf("\n--------------------HELP MENU--------------------\n");
    printf("1. -v -> to view MP3 file contents\n");
    printf("2. -e -> to edit MP3 file contents\n");
    printf("\t2.1  -t -> to edit song title\n");
    printf("\t2.2  -a -> to edit artist name\n");
    printf("\t2.3  -A -> to edit album name\n");
    printf("\t2.4  -y -> to edit year\n");
    printf("\t2.5  -g -> to edit content\n");
    printf("\t2.6  -c -> to edit comment\n");
    printf("-------------------------------------------------\n");
}



