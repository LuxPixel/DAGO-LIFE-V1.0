[1mdiff --git a/scripts/main.c b/scripts/main.c[m
[1mindex 1df8593..4fdef76 100644[m
[1m--- a/scripts/main.c[m
[1m+++ b/scripts/main.c[m
[36m@@ -60,7 +60,6 @@[m [mint	main(void)[m
 					res.current_substate = GAME_NAME_ZOOM;[m
 				break ;[m
 			case GAME_NAME_ZOOM:[m
[31m-				printf("%d\n", text_size);[m
 				if (text_size < 100)[m
 					text_size += 1;[m
 				else[m
[36m@@ -112,7 +111,8 @@[m [mint	main(void)[m
 		else if (res.current_state == INTRO)[m
 		{[m
 			DrawRectangle(player_x - 40, screen_height - 80 - 15, 30, 80, RED);[m
[31m-			DrawText("DAGO LIFE", CenterTextPositionX("DAGO LIFE", text_size, screen_width), CenterTextPositionY(text_size, screen_height) / 2, text_size, YELLOW);[m
[32m+[m			[32mif (text_size > 0)[m
[32m+[m				[32mDrawText("DAGO LIFE", CenterTextPositionX("DAGO LIFE", text_size, screen_width), CenterTextPositionY(text_size, screen_height) / 2, text_size, YELLOW);[m
 		}[m
 		else if (res.current_state == GAME_SCREEN)[m
 		{[m
