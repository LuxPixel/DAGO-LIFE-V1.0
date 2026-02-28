CC = gcc
CFLAGS = -Wall -Wextra  -Werror -std=c99 -O2
LIBS = -lraylib -lm -ldl -lpthread -lGL -lX11 -Wl,-rpath='$$ORIGIN/lib'

BUILD_DIR = ./build
OBJ_DIR = ./build/objs

TARGET_DAGO = $(BUILD_DIR)/dago_life
SRC_DAGO = src/core/data_management.c src/core/main.c src/entities/player.c src/ui/mouse_func.c \
			src/utils/raylib_utils.c src/ui/text_func.c src/ui/settings_manager.c \
			src/entities/timecycle.c src/core/transition_behaviour.c \
			src/entities/weather.c src/core/inventory.c src/ui/inventory_ui.c \
			src/core/secondary_mission.c src/ui/sellnbuy_panel.c src/ui/minimap.c

TARGET_SETTINGS = $(BUILD_DIR)/settings
SRC_SETTINGS = src/ui/settings_ui.c src/ui/settings_manager.c src/ui/key_management.c \
			   src/core/data_management.c src/utils/raylib_utils.c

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

# Création du dossier build s'il n'existe pas
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -rf $(BUILD_DIR)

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
dist: all
	@echo "Création de l'archive de distribution..."
	@mkdir -p release/lib
	@cp $(TARGET_DAGO) release/
	@cp $(TARGET_SETTINGS) release/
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
