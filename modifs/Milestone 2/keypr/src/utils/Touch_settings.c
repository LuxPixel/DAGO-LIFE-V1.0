#include "keypress_dlf.h"

void	set_touch(int touch)
{
	FILE	*fichier;
	int		nombre;
	char	my_key[2];

	my_key[0] = (char)touch;
	my_key[1] = '\0';
	fichier = fopen("test_keypress.txt", "w");
	fprintf(fichier, "UP = ");
	fprintf(fichier, my_key);
	fprintf(fichier, "\nDOWN = ");
	fprintf(fichier, my_key);
	fprintf(fichier, "\nLEFT = ");
	fprintf(fichier, my_key);
	fprintf(fichier, "\nRIGHT = ");
	fprintf(fichier, my_key);
	fclose(fichier);
}
