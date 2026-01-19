#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int compare_files(const char *path1, const char *path2)
{
    FILE *f1 = fopen(path1, "rb");
    if (!f1)
    {
        fprintf(stderr, "Error opening %s\n", path1);
        return 2;
    }
    FILE *f2 = fopen(path2, "rb");
    if (!f2)
    {
        fprintf(stderr, "Error opening %s\n", path2);
        fclose(f1);
        return 2;
    }

    unsigned char buf1[8192];
    unsigned char buf2[8192];

    for (;;)
    {
        size_t n1 = fread(buf1, 1, sizeof(buf1), f1);
        size_t n2 = fread(buf2, 1, sizeof(buf2), f2);

        if (n1 != n2)
        {
            fclose(f1);
            fclose(f2);
            return 1;
        }

        if (n1 == 0)
        {
            int e1 = ferror(f1);
            int e2 = ferror(f2);
            fclose(f1);
            fclose(f2);
            if (e1 || e2)
                return 2;
            return 0;
        }

        if (memcmp(buf1, buf2, n1) != 0)
        {
            fclose(f1);
            fclose(f2);
            return 1;
        }
    }
}

int main(int argc, char **argv)
{
    if (argc != 3)
    {
        fprintf(stderr, "Usage: %s <file1> <file2>\n", argv[0]);
        return 2;
    }

    return compare_files(argv[1], argv[2]);
}
