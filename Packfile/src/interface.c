#include <allegro5/allegro5.h>
#include <zlib.h>
#include <stdlib.h>

static void* gz_fopen_wrapper(const char* path, const char* mode)
{
	void* gz = NULL;

	if (!path || !mode)
	{
		return NULL;
	}

	gz = (void*)gzopen(path, mode);

	return gz;
}

static bool gz_fclose_wrapper(ALLEGRO_FILE* f_ptr)
{
	gzFile gz = NULL;

	if (!f_ptr)
	{
		return false;
	}

	gz = (gzFile)al_get_file_userdata(f_ptr);

	if (!gz)
	{
		return false;
	}

	return Z_OK == gzclose(gz);
}

static size_t gz_fread_wrapper(ALLEGRO_FILE* f_ptr, void* ptr, size_t size)
{
	gzFile gz = NULL;
	int32_t byte_count = 0;

	if (!f_ptr)
	{
		return false;
	}

	gz = (gzFile)al_get_file_userdata(f_ptr);

	if (!gz)
	{
		return false;
	}

	byte_count = gzread(gz, ptr, (unsigned int)size);

	if (byte_count != size)
	{
		return 0;
	}

	return byte_count;
}

static size_t gz_fwrite_wrapper(ALLEGRO_FILE* f_ptr, const void* ptr, size_t size)
{
	gzFile gz = NULL;
	int32_t byte_count = 0;

	if (!f_ptr)
	{
		return false;
	}

	gz = (gzFile)al_get_file_userdata(f_ptr);

	if (!gz)
	{
		return false;
	}

	byte_count = gzwrite(gz, ptr, (unsigned int)size);

	if (byte_count != size)
	{
		return 0;
	}

	return byte_count;
}

static bool gz_fflush_wrapper(ALLEGRO_FILE* f_ptr)
{
	gzFile gz = NULL;
	int result = Z_OK;

	if (!f_ptr)
	{
		return false;
	}

	gz = (gzFile)al_get_file_userdata(f_ptr);

	if (!gz)
	{
		return false;
	}

	result = gzflush(gz, Z_SYNC_FLUSH);

	return Z_OK == result;
}

static int64_t gz_ftell_wrapper(ALLEGRO_FILE* f_ptr)
{
	gzFile gz = NULL;
	int64_t position = -1;

	if (!f_ptr)
	{
		return -1;
	}

	gz = (gzFile)al_get_file_userdata(f_ptr);

	if (!gz)
	{
		return -1;
	}

	position = (int64_t)gztell(gz);

	return position;
}

static bool gz_fseek_wrapper(ALLEGRO_FILE* f_ptr, int64_t offset, int whence)
{
	gzFile gz = NULL;
	int result = Z_OK;

	if (!f_ptr)
	{
		return false;
	}

	gz = (gzFile)al_get_file_userdata(f_ptr);

	if (!gz)
	{
		return false;
	}

	result = gzseek(gz, (z_off_t)offset, whence);

	return (result != -1);
}

static bool gz_feof_wrapper(ALLEGRO_FILE* f_ptr)
{
	gzFile gz = NULL;

	if (!f_ptr)
	{
		return false;
	}

	gz = (gzFile)al_get_file_userdata(f_ptr);

	if (!gz)
	{
		return false;
	}

	return gzeof(gz) != 0;
}

static int gz_ferror_wrapper(ALLEGRO_FILE* f_ptr)
{
	gzFile gz = NULL;
	int errnum = 0;

	if (!f_ptr)
	{
		return -1;
	}

	gz = (gzFile)al_get_file_userdata(f_ptr);

	if (!gz)
	{
		return -1;
	}

	gzerror(gz, &errnum);

	return errnum;
}

static const char* gz_ferrmsg_wrapper(ALLEGRO_FILE* f_ptr)
{
	gzFile gz = NULL;

	if (!f_ptr)
	{
		return "Invalid file pointer";
	}

	gz = (gzFile)al_get_file_userdata(f_ptr);

	if (!gz)
	{
		return "Invalid gzFile pointer";
	}

	return gzerror(gz, NULL);
}

static void gz_fclearerr_wrapper(ALLEGRO_FILE* f_ptr)
{
	gzFile gz = NULL;

	if (!f_ptr)
	{
		return;
	}

	gz = (gzFile)al_get_file_userdata(f_ptr);

	if (!gz)
	{
		return;
	}

	gzclearerr(gz);
}
static int gz_fungetc_wrapper(ALLEGRO_FILE* f_ptr, int c)
{
	gzFile gz = NULL;

	if (!f_ptr)
	{
		return -1;
	}

	gz = (gzFile)al_get_file_userdata(f_ptr);

	if (!gz)
	{
		return -1;
	}

	return gzungetc(c, gz);
}

static off_t gz_fsize_wrapper(ALLEGRO_FILE* f_ptr)
{
	gzFile gz = NULL;
	int64_t current_pos = -1;
	int64_t end_pos = -1;

	if (!f_ptr)
	{
		return -1;
	}
	
	gz = (gzFile)al_get_file_userdata(f_ptr);
	
	if (!gz)
	{
		return -1;
	}
	
	current_pos = (int64_t)gztell(gz);
	
	if (current_pos == -1)
	{
		return -1;
	}
	
	end_pos = (int64_t)gzseek(gz, 0, SEEK_END);
	
	if (end_pos == -1)
	{
		return -1;
	}
	
	if (gzseek(gz, current_pos, SEEK_SET) == -1)
	{
		return -1;
	}
	
	return (off_t)end_pos;
}

const ALLEGRO_FILE_INTERFACE* get_packfile_interface()
{
	static const ALLEGRO_FILE_INTERFACE gz_interface =
	{
		gz_fopen_wrapper,
		gz_fclose_wrapper,
		gz_fread_wrapper,
		gz_fwrite_wrapper,
		gz_fflush_wrapper,
		gz_ftell_wrapper,
		gz_fseek_wrapper,
		gz_feof_wrapper,
		gz_ferror_wrapper,
		gz_ferrmsg_wrapper,
		gz_fclearerr_wrapper,
		gz_fungetc_wrapper,
		gz_fsize_wrapper
	};

	return &gz_interface;
}
