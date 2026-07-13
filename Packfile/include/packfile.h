#ifndef _PACKFILE_H_
#define _PACKFILE_H_

#include <allegro5/allegro5.h>
#include <stdint.h>

#ifdef CPLUSPLUS
extern "C" {
#endif

	/// <summary>
	/// PACKFILE is a structure that represents a compressed file in the Allegro library. It is used for reading and writing files in a platform-independent manner.
	/// </summary>
	typedef struct PACKFILE PACKFILE;

	/// <summary>
	/// Opens a compressed file for reading or writing using gzip compression. The file is specified by its name and the mode (e.g., "r" for reading, "w" for writing). Caution: The file must be closed using pack_fclose() when done. See zlib's documentation on compression settings for more information. https://zlib.net/manual.html#Gzip
	/// </summary>
	/// <param name="file_name">The name of the file to open.</param>
	/// <param name="mode">The mode in which to open the file ("r" for reading, "w" for writing).</param>
	/// <returns>A pointer to a PACKFILE structure representing the opened file, or NULL if the file could not be opened.</returns>
	PACKFILE* pack_fopen(const char* file_name, const char* mode);

	/// <summary>
	/// Opens a compressed file for reading or writing using gzip compression, based on an existing file descriptor. The mode specifies whether the file is opened for reading ("r") or writing ("w"). Caution: The file must be closed using pack_fclose() when done. See zlib's documentation on compression settings for more information. https://zlib.net/manual.html#Gzip
	/// </summary>
	/// <param name="fd">The file descriptor of the file to open.</param>
	/// <param name="mode">The mode in which to open the file ("r" for reading, "w" for writing).</param>
	/// <returns>A pointer to a PACKFILE structure representing the opened file, or NULL if the file could not be opened.</returns>
	PACKFILE* pack_fd_open(int fd, const char* mode);

	/// <summary>
	///	Closes a previously opened compressed file represented by the PACKFILE structure. It is important to call this function to release resources associated with the file. Returns 0 on success, or a non-zero value if an error occurred during closing.
	/// </summary>
	/// <param name="p_file">A pointer to the PACKFILE structure representing the file to close.</param>
	/// <returns>0 on success, or a non-zero value if an error occurred.</returns>
	int pack_fclose(PACKFILE* p_file);

	/// <summary>
	/// Moves the file pointer to a specified location within the compressed file. The offset is relative to the beginning of the file. Returns 0 on success, or a non-zero value if an error occurred.
	/// </summary>
	/// <param name="p_file">A pointer to the PACKFILE structure representing the file.</param>
	/// <param name="offset">The offset, in bytes, from the beginning of the file.</param>
	/// <returns>0 on success, or a non-zero value if an error occurred.</returns>
	int pack_fseek(PACKFILE* p_file, int offset);

	/// <summary>
	/// Checks whether the end-of-file indicator is set for the given file.
	/// </summary>
	/// <param name="p_file">A pointer to the PACKFILE structure.</param>
	/// <returns>Non-zero if the end of file has been reached, 0 otherwise.</returns>
	int pack_feof(PACKFILE* p_file);

	/// <summary>
	/// Checks whether the error indicator is set for the given file.
	/// </summary>
	/// <param name="p_file">A pointer to the PACKFILE structure.</param>
	/// <returns>Non-zero if an error has occurred, 0 otherwise.</returns>
	int pack_ferror(PACKFILE* p_file);

	/// <summary>
	/// Reads the next character from the specified file and advances the position indicator.
	/// </summary>
	/// <param name="p_file">A pointer to the PACKFILE structure.</param>
	/// <returns>The character read as an integer, or EOF on end of file or error.</returns>
	int pack_getc(PACKFILE* p_file);

	/// <summary>
	/// Pushes a character back onto the file stream so that it is available for the next read operation.
	/// </summary>
	/// <param name="p_file">A pointer to the PACKFILE structure.</param>
	/// <param name="c">The character to push back.</param>
	/// <returns>The pushed character on success, or EOF on error.</returns>
	int pack_ungetc(PACKFILE* p_file, int c);

	/// <summary>
	/// Writes a character to the file.
	/// </summary>
	/// <param name="p_file">A pointer to the PACKFILE structure.</param>
	/// <param name="c">The character to write.</param>
	/// <returns>The written character on success, or EOF on error.</returns>
	int pack_putc(PACKFILE* p_file, int c);

	/// <summary>
	/// Reads a 16-bit word from the file in Intel (little-endian) byte order.
	/// </summary>
	/// <param name="p_file">A pointer to the PACKFILE structure.</param>
	/// <returns>The read 16-bit word, or EOF on error.</returns>
	int pack_igetw(PACKFILE* p_file);

	/// <summary>
	/// Writes a 16-bit word to the file in Intel (little-endian) byte order.
	/// </summary>
	/// <param name="p_file">A pointer to the PACKFILE structure.</param>
	/// <param name="c">The 16-bit word to write.</param>
	/// <returns>The written word on success, or EOF on error.</returns>
	int pack_iputw(PACKFILE* p_file, int c);

	/// <summary>
	/// Reads a 32-bit long integer from the file in Intel (little-endian) byte order.
	/// </summary>
	/// <param name="p_file">A pointer to the PACKFILE structure.</param>
	/// <returns>The read 32-bit long integer, or EOF on error.</returns>
	long pack_igetl(PACKFILE* p_file);

	/// <summary>
	/// Writes a 32-bit long integer to the file in Intel (little-endian) byte order.
	/// </summary>
	/// <param name="p_file">A pointer to the PACKFILE structure.</param>
	/// <param name="c">The 32-bit long integer to write.</param>
	/// <returns>The written long integer on success, or EOF on error.</returns>
	long pack_iputl(PACKFILE* p_file, long c);

	/// <summary>
	/// Reads a 16-bit word from the file in Motorola (big-endian) byte order.
	/// </summary>
	/// <param name="p_file">A pointer to the PACKFILE structure.</param>
	/// <returns>The read 16-bit word, or EOF on error.</returns>
	int pack_mgetw(PACKFILE* p_file);

	/// <summary>
	/// Writes a 16-bit word to the file in Motorola (big-endian) byte order.
	/// </summary>
	/// <param name="p_file">A pointer to the PACKFILE structure.</param>
	/// <param name="c">The 16-bit word to write.</param>
	/// <returns>The written word on success, or EOF on error.</returns>
	int pack_mputw(PACKFILE* p_file, int c);

	/// <summary>
	/// Reads a 32-bit long integer from the file in Motorola (big-endian) byte order.
	/// </summary>
	/// <param name="p_file">A pointer to the PACKFILE structure.</param>
	/// <returns>The read 32-bit long integer, or EOF on error.</returns>
	long pack_mgetl(PACKFILE* p_file);

	/// <summary>
	/// Writes a 32-bit long integer to the file in Motorola (big-endian) byte order.
	/// </summary>
	/// <param name="p_file">A pointer to the PACKFILE structure.</param>
	/// <param name="c">The 32-bit long integer to write.</param>
	/// <returns>The written long integer on success, or EOF on error.</returns>
	long pack_mputl(PACKFILE* p_file, long c);

	/// <summary>
	/// Reads a block of data from the file into the specified buffer.
	/// </summary>
	/// <param name="p_file">A pointer to the PACKFILE structure.</param>
	/// <param name="p">A pointer to the buffer where the read data will be stored.</param>
	/// <param name="item_size">The size of the data block to read, in bytes.</param>
	/// <returns>The number of bytes read.</returns>
	long pack_fread(PACKFILE* p_file, void* p, long item_size);

	/// <summary>
	/// Writes a block of data from the specified buffer to the file.
	/// </summary>
	/// <param name="p_file">A pointer to the PACKFILE structure.</param>
	/// <param name="byte_buffer">A pointer to the buffer containing the data to write.</param>
	/// <param name="item_size">The size of the data block to write, in bytes.</param>
	/// <returns>The number of bytes written.</returns>
	long pack_fwrite(const PACKFILE* p_file, const void* byte_buffer, long item_size);

	/// <summary>
	/// Reads an array of items from the file into the specified buffer.
	/// </summary>
	/// <param name="p_file">A pointer to the PACKFILE structure.</param>
	/// <param name="p">A pointer to the buffer where the read data will be stored.</param>
	/// <param name="item_size">The size of each item.</param>
	/// <param name="item_count">The number of items to read.</param>
	/// <returns>The total number of items successfully read.</returns>
	long pack_fread_n(PACKFILE* p_file, void* p, long item_size, int item_count);

	/// <summary>
	/// Writes an array of items from the specified buffer to the file.
	/// </summary>
	/// <param name="p_file">A pointer to the PACKFILE structure.</param>
	/// <param name="byte_buffer">A pointer to the buffer containing the data to write.</param>
	/// <param name="item_size">The size of each item.</param>
	/// <param name="item_count">The number of items to write.</param>
	/// <returns>The total number of items successfully written.</returns>
	long pack_fwrite_n(const PACKFILE* p_file, const void* byte_buffer, long item_size, int item_count);

	/// <summary>
	/// Reads a string from the file until a newline character or max length is reached.
	/// </summary>
	/// <param name="p_file">A pointer to the PACKFILE structure.</param>
	/// <param name="char_array">A pointer to an array where the string will be stored.</param>
	/// <param name="max">The maximum number of characters to read.</param>
	/// <returns>A pointer to the string on success, or NULL on error or end of file.</returns>
	char* pack_fgets(PACKFILE* p_file, char* char_array, int max);

	/// <summary>
	/// Writes a string to the specified file.
	/// </summary>
	/// <param name="p_file">A pointer to the PACKFILE structure.</param>
	/// <param name="char_array">A pointer to the null-terminated string to be written.</param>
	/// <returns>Non-negative value on success, or EOF on error.</returns>
	int pack_fputs(PACKFILE* p_file, const char* char_array);
	
	/// <summary>
	/// Retrieves an Allegro file interface structure for seamless interaction with Allegro's standard IO system.
	/// </summary>
	/// <returns>A pointer to an ALLEGRO_FILE_INTERFACE structure tailored for PACKFILE stream objects.</returns>
	const ALLEGRO_FILE_INTERFACE *get_packfile_interface();

#ifdef CPLUSPLUS
}
#endif

#endif // _PACKFILE_H_

