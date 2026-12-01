#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Step 2: 定义要比较的两个文件的路径（填入你创建的文件名）
#define FILE_1_PATH "file_1.txt"
#define FILE_2_PATH "file_2.txt"

#define MAX_LINE_LEN 1000

int compare_files( FILE *file_1, FILE *file_2,
                   char *line_1, char *line_2, int *line_number )
{
    char buf1[MAX_LINE_LEN];
    char buf2[MAX_LINE_LEN];
    int current_line = 1;

    while (1)
    {
        char *r1 = fgets(buf1, MAX_LINE_LEN, file_1);
        char *r2 = fgets(buf2, MAX_LINE_LEN, file_2);

        if (r1 == NULL && r2 == NULL) {
            return 0;
        }

        if (r1 == NULL) {
            strcpy(line_1, "");
            strcpy(line_2, buf2);
            *line_number = current_line;
            return current_line;
        }

        if (r2 == NULL) {
            strcpy(line_1, buf1);
            strcpy(line_2, "");
            *line_number = current_line;
            return current_line;
        }

        if (strcmp(buf1, buf2) != 0) {
            strcpy(line_1, buf1);
            strcpy(line_2, buf2);
            *line_number = current_line;
            return current_line;
        }

        current_line++;
    }
}

// DO NOT change the code below
#ifndef __TEST__
int main()
{
    char line_1[MAX_LINE_LEN];
    char line_2[MAX_LINE_LEN];
    int line_number = 1;
    FILE *file_1;
    FILE *file_2;

    file_1 = fopen(FILE_1_PATH, "r");
    file_2 = fopen(FILE_2_PATH, "r");

    if ( compare_files(file_1, file_2, line_1, line_2, &line_number) != 0 )
    {
        printf("file1 [%d]: %s", line_number, line_1);
        printf("file2 [%d]: %s", line_number, line_2);
    }

    fclose(file_1);
    fclose(file_2);
    return 0;
}
#endif
// DO NOT change the code above
