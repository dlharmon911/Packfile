#include <zlib.h>
#include <stdlib.h>
#include <stdint.h>
#include "packfile.h"

typedef struct PACKFILE
{
    gzFile m_file;
} PACKFILE;

PACKFILE* pack_fopen(const char* file_name, const char* mode)
{
    PACKFILE* p_file = malloc(sizeof(PACKFILE));
    
    if (p_file == NULL)
    {
        return NULL;
	}

	p_file->m_file = gzopen(file_name, mode);

    if (!p_file->m_file)
    {
        free(p_file);
        return NULL;
	}

    return p_file;
}

PACKFILE* pack_fd_open(int fd, const char* mode)
{
    PACKFILE* p_file = malloc(sizeof(PACKFILE));

    if (p_file == NULL)
    {
        return NULL;
    }

    p_file->m_file = gzdopen(fd, mode);

    if (!p_file->m_file)
    {
        free(p_file);
        return NULL;
    }

    return p_file;
}

int pack_fclose(PACKFILE* p_file)
{
    int result = 0;

    if (!p_file)
    {
        return -1;
	}

    if (p_file->m_file)
    {
        result = gzclose(p_file->m_file);
        free(p_file);
    }

    return result;
}

int pack_fseek(PACKFILE* p_file, int offset)
{
    if (!p_file || !p_file->m_file)
    {
        return -1;
    }

	return gzseek(p_file->m_file, offset, SEEK_SET);
}

int pack_feof(PACKFILE* p_file)
{
    if (!p_file || !p_file->m_file)
    {
        return -1;
    }

    return gzeof(p_file->m_file);
}

int pack_ferror(PACKFILE* p_file)
{
    int errnum = 0;

    if (!p_file || !p_file->m_file)
    {
        return -1;
    }
    
    gzerror(p_file->m_file, &errnum);
	
    return errnum;
}

int pack_getc(PACKFILE* p_file)
{
    if (!p_file || !p_file->m_file)
    {
        return -1;
    }

	return gzgetc(p_file->m_file);
}

int pack_ungetc(PACKFILE* p_file, int c)
{
    if (!p_file || !p_file->m_file)
    {
        return -1;
    }
	
    return gzungetc(c, p_file->m_file);
}

int pack_putc(PACKFILE* p_file, int c)
{
    if (!p_file || !p_file->m_file)
    {
        return -1;
    }
	return gzputc(p_file->m_file, c);
}

int pack_igetw(PACKFILE* p_file)
{
    int c1 = pack_getc(p_file);
    int c2 = pack_getc(p_file);

    if (c1 == -1 || c2 == -1)
    {
        return -1;
    }

    return ((c1 & 0xFF) | ((c2 & 0xFF) << 8));
}

int pack_iputw(PACKFILE* p_file, int c)
{
    if (pack_putc(p_file, c & 0xFF) == -1)
    {
        return -1;
    }
    
    if (pack_putc(p_file, (c >> 8) & 0xFF) == -1)
    {
        return -1;
    }

    return 0;
}

long pack_igetl(PACKFILE* p_file)
{
    int c1 = pack_getc(p_file);
    int c2 = pack_getc(p_file);
    int c3 = pack_getc(p_file);
    int c4 = pack_getc(p_file);

    if (c1 == -1 || c2 == -1 || c3 == -1 || c4 == -1)
    {
        return -1;
    }

    unsigned long v = ((unsigned long)(c1 & 0xFF)) |
                  ((unsigned long)(c2 & 0xFF) << 8) |
                  ((unsigned long)(c3 & 0xFF) << 16) |
                  ((unsigned long)(c4 & 0xFF) << 24);

    return (long)v;
}

long pack_iputl(PACKFILE* p_file, long c)
{
    if (pack_putc(p_file, c & 0xFF) == -1)
    {
        return -1;
    }
    
    if (pack_putc(p_file, (c >> 8) & 0xFF) == -1)
    {
        return -1;
    }
    
    if (pack_putc(p_file, (c >> 16) & 0xFF) == -1)
    {
        return -1;
    }
    
    if (pack_putc(p_file, (c >> 24) & 0xFF) == -1)
    {
        return -1;
    }
    return 0;
}

int pack_mgetw(PACKFILE* p_file)
{
    int c1 = pack_getc(p_file);
    int c2 = pack_getc(p_file);

    if (c1 == -1 || c2 == -1)
    {
        return -1;
    }

    return (((c1 & 0xFF) << 8) | (c2 & 0xFF));
}

int pack_mputw(PACKFILE* p_file, int c)
{
    /* Write in big-endian order: high byte first, then low byte. */
    if (pack_putc(p_file, (c >> 8) & 0xFF) == -1)
    {
        return -1;
    }

    if (pack_putc(p_file, c & 0xFF) == -1)
    {
        return -1;
    }

    return 0;
}

long pack_mgetl(PACKFILE* p_file)
{
    int c1 = pack_getc(p_file);
    int c2 = pack_getc(p_file);
    int c3 = pack_getc(p_file);
    int c4 = pack_getc(p_file);

    if (c1 == -1 || c2 == -1 || c3 == -1 || c4 == -1)
    {
        return -1;
    }

    return (((long)(c1 & 0xFF) << 24) |
        ((long)(c2 & 0xFF) << 16) |
        ((long)(c3 & 0xFF) << 8) |
        ((long)(c4 & 0xFF)));
}

long pack_mputl(PACKFILE* p_file, long c)
{
    /* Write in big-endian order: highest byte first, lowest byte last. */
    if (pack_putc(p_file, (c >> 24) & 0xFF) == -1)
    {
        return -1;
    }
    
    if (pack_putc(p_file, (c >> 16) & 0xFF) == -1)
    {
        return -1;
    }
    
    if (pack_putc(p_file, (c >> 8) & 0xFF) == -1)
    {
        return -1;
    }
    
    if (pack_putc(p_file, c & 0xFF) == -1)
    {
        return -1;
    }
	
    return 0;
}

long pack_fread_n(PACKFILE* p_file, void* p, long item_size, int item_count)
{
    if (!p_file || !p_file->m_file)
    {
        return -1;
    }

	return (long)gzfread(p, (size_t)item_size, (size_t)item_count, p_file->m_file);
}

long pack_fwrite(const PACKFILE* p_file, const void* byte_buffer, long item_size)
{
    if (!p_file || !p_file->m_file)
    {
        return -1;
    }

    return gzwrite(p_file->m_file, byte_buffer, (unsigned int)item_size);
}

long pack_fread(PACKFILE* p_file, void* p, long item_size)
{
    if (!p_file || !p_file->m_file)
    {
        return -1;
    }
    return gzread(p_file->m_file, p, (unsigned int)item_size);
}

long pack_fwrite_n(const PACKFILE* p_file, const void* byte_buffer, long item_size, int item_count)
{
    if (!p_file || !p_file->m_file)
    {
        return -1;
    }

    return (long)gzfwrite(byte_buffer, (size_t)item_size, (size_t)item_count, p_file->m_file);
}

char* pack_fgets(PACKFILE* p_file, char* char_array, int max)
{
    if (!p_file || !p_file->m_file || !char_array || max <= 0)
    {
        return NULL;
    }

	return gzgets(p_file->m_file, char_array, max);

}
int pack_fputs(PACKFILE* p_file, const char* char_array)
{
    if (!p_file || !p_file->m_file || !char_array)
    {
        return -1;
    }

	return gzputs(p_file->m_file, char_array);
}
