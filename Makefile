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
SRC_DAGO = src/core/data_management.c src/core/main.c src/entities/player.c src/ui/mouse_func.c \
			src/utils/raylib_utils.c src/ui/text_func.c src/ui/settings_manager.c \
			src/entities/timecycle.c src/core/transition_behaviour.c src/core/music_manager.c\
			src/entities/weather.c src/core/inventory.c src/ui/inventory_ui.c \
			src/core/secondary_mission.c src/ui/sellnbuy_panel.c src/ui/minimap.c

TARGET_SETTINGS = $(BUILD_DIR)/settings
SRC_SETTINGS = src/ui/settings_ui.c src/ui/settings_manager.c src/ui/key_management.c \
			   src/core/data_management.c src/utils/raylib_utils.c src/core/music_manager.c

# Générer la liste des fichiers objets pour chaque cible
# La structure des dossiers .o copiera celle de src/
OBJ_DAGO = $(patsubst src/%.c,$(OBJ_DIR)/%.o,$(SRC_DAGO))
OBJ_SETTINGS = $(patsubst src/%.c,$(OBJ_DIR)/%.o,$(SRC_SETTINGS))

all: $(TARGET_DAGO) $(TARGET_SETTINGS)

# Règles de compilation des exécutables
$(TARGET_DAGO): $(OBJ_DAGO)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

$(TARGET_SETTINGS): $(OBJ_SETTINGS)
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
	rm -f $(TARGET_SETTINGS)

rebuild: clean all

# Démarrer le jeu 
run: $(TARGET_DAGO)
	$(TARGET_DAGO)

# Vérifier la norme (Check coding norms)
norm:
	bash scripts/check_norm.sh

# Auto-fix coding norm
fix-norm:
	bash scripts/auto_fix_norm.sh

# Créer un package de release (Create release package)
dist: $(SRC_DAGO) $(SRC_SETTINGS)
	@echo "Création de l'archive de distribution..."
	@echo "Compilation en mode statique..."
	$(CC) $(DISTCFLAGS) -o $(TARGET_DAGO) $(SRC_DAGO) $(LDFLAGS) $(DISTLIBS)
	$(CC) $(DISTCFLAGS) -o $(TARGET_SETTINGS) $(SRC_SETTINGS) $(LDFLAGS) $(DISTLIBS)
	@echo "Compilation réussi"
	@mkdir release/
	@cp $(TARGET_DAGO) release/
	@cp $(TARGET_SETTINGS) release/
	@cp -r assets release/
	@cp docs/NORM.md release/
	@cp README.md release/
	@tar -czf dago_life_dist.tar.gz release/
	@rm -rf release
	@echo "Archive créée : dago_life_dist.tar.gz"

package: dist
