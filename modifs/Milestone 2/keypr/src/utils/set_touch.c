#include "keypress_dlf.h"

char	*get_touch(char *print_key)
{
	int	letter_count;
	int	key;

	letter_count = 0;
	key = GetCharPressed();
	while (key > 0)
	{
		if ((key >= 32) && (key <= 125) && (letter_count < 1))
		{
			print_key[letter_count] = (char)key;
			letter_count++;
			print_key[1] = '\0';
		}
		key = GetCharPressed();
	}
	if (IsKeyPressed(KEY_ENTER))
		set_touch(print_key[0]);
	return (print_key);
}
