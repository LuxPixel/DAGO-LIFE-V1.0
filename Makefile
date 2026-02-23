CC = gcc
CFLAGS = -Wall -Wextra  -Werror -std=c99 -O2
LIBS = -lraylib -lm -ldl -lpthread -lGL -lX11 -Wl,-rpath='$$ORIGIN/lib'

BUILD_DIR = ./build
OBJ_DIR = ./build/objs

TARGET_DAGO = $(BUILD_DIR)/dago_life
SRC_DAGO = scripts/data_management.c scripts/main.c scripts/player.c scripts/mouse_func.c \
			scripts/raylib_utils.c scripts/text_func.c scripts/settings_manager.c \
			scripts/timecycle.c scripts/transition_behaviour.c 

TARGET_SETTINGS = $(BUILD_DIR)/settings
SRC_SETTINGS = scripts/settings_ui.c scripts/settings_manager.c scripts/key_management.c \
			   scripts/data_management.c scripts/raylib_utils.c

# Générer la liste des fichiers objets pour chaque cible
OBJ_DAGO = $(patsubst scripts/%.c,$(OBJ_DIR)/%.o,$(SRC_DAGO))
OBJ_SETTINGS = $(patsubst scripts/%.c,$(OBJ_DIR)/%.o,$(SRC_SETTINGS))

all: $(TARGET_DAGO) $(TARGET_SETTINGS)

# Règles de compilation des exécutables
$(TARGET_DAGO): $(OBJ_DAGO)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

$(TARGET_SETTINGS): $(OBJ_SETTINGS)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

# Règle générique pour compiler les .c en .o
$(OBJ_DIR)/%.o: scripts/%.c | $(OBJ_DIR)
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
