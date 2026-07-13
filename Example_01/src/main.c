#include <allegro5/allegro5.h>
#include <allegro5/allegro_image.h>
#include <stdint.h>
#include <string.h>
#include <packfile.h>

static int32_t save_to_packfile(const char* archive_name, ALLEGRO_BITMAP* bitmap)
{
	const ALLEGRO_FILE_INTERFACE* interface = NULL;
	ALLEGRO_FILE* file = NULL;
	int32_t result = 0;

	if (!bitmap || !archive_name)
	{
		return -1;
	}

	if (al_filename_exists(archive_name) && !al_remove_filename(archive_name))
	{
		return -1;
	}

	interface = al_get_new_file_interface();
	al_set_new_file_interface(get_packfile_interface());
	file = al_fopen(archive_name, "wb");

	if (file)
	{
		if (!al_save_bitmap_f(file, ".bmp", bitmap))
		{
			result = -1;
		}

		al_fclose(file);
	}

	al_set_new_file_interface(interface);

	return result;
}

static ALLEGRO_BITMAP* load_from_packfile(const char* archive_name)
{
	const ALLEGRO_FILE_INTERFACE* interface = NULL;
	ALLEGRO_FILE* file = NULL;
	ALLEGRO_BITMAP* bitmap = NULL;

	interface = al_get_new_file_interface();
	al_set_new_file_interface(get_packfile_interface());
	file = al_fopen(archive_name, "rb");

	if (file)
	{
		bitmap = al_load_bitmap_f(file, ".bmp");
		al_fclose(file);
	}

	al_set_new_file_interface(interface);

	return bitmap;
}

int main()
{
	ALLEGRO_BITMAP* bitmap[2] = { NULL, NULL };

	if (!al_init())
	{
		return -1;
	}

	if (!al_init_image_addon())
	{
		return -1;
	}

	al_set_new_bitmap_flags(ALLEGRO_MEMORY_BITMAP);

	bitmap[0] = al_load_bitmap("assets\\icon.png");

	if (!bitmap[0])
	{
		return -1;
	}

	if (save_to_packfile("test.gz", bitmap[0]) < 0)
	{
		return -1;
	}

	bitmap[1] = load_from_packfile("test.gz");

	if (!bitmap[1])
	{
		return -1;
	}

	al_save_bitmap("output.png", bitmap[1]);

	return 0;
}