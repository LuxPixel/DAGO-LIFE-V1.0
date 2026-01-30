CC = gcc
CFLAGS = -Wall -Wextra  -Werror -std=c99 -O2
LIBS = -lraylib -lm -ldl -lpthread -lGL -lX11

BUILD_DIR = ./build
OBJ_DIR = ./build/objs

TARGET_DAGO = $(BUILD_DIR)/dago_life
SRC_DAGO = scripts/data_management.c scripts/main.c scripts/player.c scripts/mouse_func.c \
			scripts/raylib_utils.c scripts/text_func.c scripts/settings_manager.c \
			scripts/timecycle.c scripts/transition_behaviour.c 

TARGET_SETTINGS = $(BUILD_DIR)/settings
SRC_SETTINGS = scripts/settings_ui.c scripts/settings_manager.c scripts/key_management.c \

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
