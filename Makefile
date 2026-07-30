CC = gcc
CFLAGS = -Wall -Wextra  -Werror -std=c99 -O2 
LIBS = -lraylib -lm -ldl -lpthread -lGL -lX11 -Wl,-rpath='$$ORIGIN/lib'

# Pour le distribution
DISTCFLAGS = -I/usr/local/include -O2
LDFLAGS = -L/usr/local/lib
DISTLIBS = -l:libraylib.a -lX11 -lXrandr -lXinerama -lXcursor -lXi -lGL -lm -lpthread -ldl -lrt -lasound

BUILD_DIR = .
OBJ_DIR = ./objs

TARGET_DAGO = $(BUILD_DIR)/dago_life
SRC_DAGO = src/core/dago_life.c src/core/resource_manager.c src/core/data_persistence.c \
			src/entities/player.c src/utils/mouse_func.c \
			src/utils/raylib_utils.c src/utils/text_func.c src/core/settings_manager.c \
			src/entities/timecycle.c src/utils/transition_behaviour.c src/core/music_manager.c\
			src/entities/weather.c src/ui/inventory.c src/ui/inventory_ui.c \
			src/entities/secondary_mission.c src/ui/sellnbuy_panel.c src/ui/minimap.c \
			src/ui/settings_ui.c src/ui/main_menu.c src/utils/key_management.c \
			src/core/game_screen.c src/core/logo_screen.c src/core/intro_screen.c src/core/over_screen.c \
			src/entities/camera.c

# Générer la liste des fichiers objets
# La structure des dossiers .o copiera celle de src/
OBJ_DAGO = $(patsubst src/%.c,$(OBJ_DIR)/%.o,$(SRC_DAGO))

all: $(TARGET_DAGO)

# Règles de compilation des exécutables
$(TARGET_DAGO): $(OBJ_DAGO)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

# Règle générique pour compiler les .c en .o
$(OBJ_DIR)/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(TARGET_DAGO)

rebuild: fclean all

# Démarrer le jeu 
run:
	$(TARGET_DAGO)

# Vérifier la norme (Check coding norms)
norm:
	bash scripts/check_norm.sh

# Auto-fix coding norm
fix-norm:
	bash scripts/auto_fix_norm.sh

# Créer un package de release 
dist: all
	@echo "Création de l'archive de distribution..."
	@echo "Compilation en mode statique..."
	$(CC) $(DISTCFLAGS) -o $(TARGET_DAGO) $(SRC_DAGO) $(LDFLAGS) $(DISTLIBS)
	@echo "Compilation réussi"
	@mkdir release/
	@cp $(TARGET_DAGO) release/
	@RAYLIB_PATH=$$(ldd $(TARGET_DAGO) | grep libraylib.so | awk '{print $$3}'); \
	if [ -n "$$RAYLIB_PATH" ] && [ -f "$$RAYLIB_PATH" ]; then \
		echo "Copie de $$RAYLIB_PATH vers release/lib/"; \
		cp "$$RAYLIB_PATH" release/lib/; \
	else \
		echo "Avertissement: impossible de trouver libraylib.so. Veuillez vérifier votre installation."; \
	fi
	@cp -r assets release/
	@cp docs/NORM.md release/
	@cp README.md release/
	@tar -czf dago_life_dist.tar.gz release/
	@rm -rf release
	@echo "Archive créée : dago_life_dist.tar.gz"

package: dist
