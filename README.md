# Packfile

Packfile is an adjunct library to Allegro that uses zlib's gzip archive functions for file access. It provides a file interface to allow Allegro to work seamlessly with zlib.

## Functions

* `PACKFILE* pack_fopen(const char* file_name, const char* mode)` - Opens a compressed file.
* `PACKFILE* pack_fd_open(int fd, const char* mode)` - Opens a compressed file from a file descriptor.
* `int pack_fclose(PACKFILE* p_file)` - Closes a previously opened compressed file.
* `int pack_fseek(PACKFILE* p_file, int offset)` - Moves the file pointer within the compressed file.
* `int pack_feof(PACKFILE* p_file)` - Checks whether the end-of-file indicator is set.
* `int pack_ferror(PACKFILE* p_file)` - Checks whether the error indicator is set.
* `int pack_getc(PACKFILE* p_file)` - Reads the next character from the file.
* `int pack_ungetc(PACKFILE* p_file, int c)` - Pushes a character back onto the file stream.
* `int pack_putc(PACKFILE* p_file, int c)` - Writes a character to the file.
* `int pack_igetw(PACKFILE* p_file)` - Reads a 16-bit word (Intel/little-endian).
* `int pack_iputw(PACKFILE* p_file, int c)` - Writes a 16-bit word (Intel/little-endian).
* `long pack_igetl(PACKFILE* p_file)` - Reads a 32-bit long integer (Intel/little-endian).
* `long pack_iputl(PACKFILE* p_file, long c)` - Writes a 32-bit long integer (Intel/little-endian).
* `int pack_mgetw(PACKFILE* p_file)` - Reads a 16-bit word (Motorola/big-endian).
* `int pack_mputw(PACKFILE* p_file, int c)` - Writes a 16-bit word (Motorola/big-endian).
* `long pack_mgetl(PACKFILE* p_file)` - Reads a 32-bit long integer (Motorola/big-endian).
* `long pack_mputl(PACKFILE* p_file, long c)` - Writes a 32-bit long integer (Motorola/big-endian).
* `long pack_fread(PACKFILE* p_file, void* p, long item_size)` - Reads a block of data into a buffer.
* `long pack_fwrite(const PACKFILE* p_file, const void* byte_buffer, long item_size)` - Writes a block of data from a buffer to the file.
* `long pack_fread_n(PACKFILE* p_file, void* p, long item_size, int item_count)` - Reads an array of items into a buffer.
* `long pack_fwrite_n(const PACKFILE* p_file, const void* byte_buffer, long item_size, int item_count)` - Writes an array of items from a buffer.
* `char* pack_fgets(PACKFILE* p_file, char* char_array, int max)` - Reads a string from the file.
* `int pack_fputs(PACKFILE* p_file, const char* char_array)` - Writes a string to the file.
* `const ALLEGRO_FILE_INTERFACE *get_packfile_interface()` - Retrieves an Allegro file interface structure for seamless interaction.