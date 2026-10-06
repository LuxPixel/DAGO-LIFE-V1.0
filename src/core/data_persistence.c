#include "../../includes/dlf.h"

void LoadData(Data *data)
{
	FILE *file = fopen(DATA_PATH, "rb");
	if (!file)
	{
		data->life = DEFAULT_LIFE;
		data->money = DEFAULT_MONEY;

		SaveData(data);
		return;
	}

	size_t ret;
	ret = fread(&data->life, sizeof(int), 1, file);
	ret = fread(&data->money, sizeof(int), 1, file);
	(void)ret;

	fclose(file);
}

void SaveData(Data *data)
{
	FILE *file = fopen(DATA_PATH, "wb");
	if (!file)
		return;

	size_t ret;
	ret = fwrite(&data->life, sizeof(int), 1, file);
	ret = fwrite(&data->money, sizeof(int), 1, file);
	(void)ret;

	fclose(file);
}
