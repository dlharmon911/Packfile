#ifndef _PACKFILE_H_
#define _PACKFILE_H_

#include <allegro5/allegro5.h>
#include <stdint.h>

#ifdef CPLUSPLUS
extern "C" {
#endif

	typedef struct PACKFILE PACKFILE;

	PACKFILE* pack_fopen(const char* file_name, const char* mode);
	PACKFILE* pack_fd_open(int fd, const char* mode);
	int pack_fclose(PACKFILE* p_file);
	int pack_fseek(PACKFILE* p_file, int offset);
	int pack_feof(PACKFILE* p_file);
	int pack_ferror(PACKFILE* p_file);
	int pack_getc(PACKFILE* p_file);
	int pack_ungetc(PACKFILE* p_file, int c);
	int pack_putc(PACKFILE* p_file, int c);
	int pack_igetw(PACKFILE* p_file);
	int pack_iputw(PACKFILE* p_file, int c);
	long pack_igetl(PACKFILE* p_file);
	long pack_iputl(PACKFILE* p_file, long c);
	int pack_putc(PACKFILE* p_file, int c);
	int pack_mgetw(PACKFILE* p_file);
	int pack_mputw(PACKFILE* p_file, int c);
	long pack_mgetl(PACKFILE* p_file);
	long pack_mputl(PACKFILE* p_file, long c);
	long pack_fread(PACKFILE* p_file, void* p, long item_size);
	long pack_fwrite(const PACKFILE* p_file, const void* byte_buffer, long item_size);
	long pack_fread_n(PACKFILE* p_file, void* p, long item_size, int item_count);
	long pack_fwrite_n(const PACKFILE* p_file, const void* byte_buffer, long item_size, int item_count);
	char* pack_fgets(PACKFILE* p_file, char* char_array, int max);
	int pack_fputs(PACKFILE* p_file, const char* char_array);
	
	const ALLEGRO_FILE_INTERFACE *get_packfile_interface();

#ifdef CPLUSPLUS
}
#endif

#endif // _PACKFILE_H_

