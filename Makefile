# Détection du système d'exploitation
ifeq ($(OS),Windows_NT)
    # Windows avec w64devkit (MinGW)
    CC = gcc
    CFLAGS = -Wall -Wextra -Werror -std=c99 -O2 -D_POSIX_C_SOURCE=200809L
    LIBS = -lraylib -lopengl32 -lgdi32 -lwinmm -mwindows
    
    # Pour la distribution sur Windows
    DISTCFLAGS = -I$(RAYLIB_PATH)/include -O2
    LDFLAGS = -L$(RAYLIB_PATH)/lib
    DISTLIBS = -l:libraylib.a -lopengl32 -lgdi32 -lwinmm
    
    TARGET_EXT = .exe
    RM = del /Q
    RMDIR = rmdir /S /Q
    MKDIR = mkdir
    CP = copy
    TAR = 7z a -tzip
    SHELL = cmd
    # Déterminer le chemin de Raylib par défaut
    RAYLIB_PATH ?= C:/raylib
    # Séparateur de chemin pour Windows
    PATH_SEP = $(strip \)
else
    # Linux / Unix
    CC = gcc
    CFLAGS = -Wall -Wextra -Werror -std=c99 -O2
    LIBS = -lraylib -lm -ldl -lpthread -lGL -lX11 -Wl,-rpath='$$ORIGIN/lib'
    
    DISTCFLAGS = -I/usr/local/include -O2
    LDFLAGS = -L/usr/local/lib
    DISTLIBS = -l:libraylib.a -lX11 -lXrandr -lXinerama -lXcursor -lXi -lGL -lm -lpthread -ldl -lrt -lasound
    
    TARGET_EXT =
    RM = rm -f
    RMDIR = rm -rf
    MKDIR = mkdir -p
    CP = cp
    TAR = tar -czf
    SHELL = sh
    RAYLIB_PATH ?= /usr/local
    PATH_SEP = /
endif

# Variables communes
BUILD_DIR = .
OBJ_DIR = ./objs

# Fonction pour convertir les chemins avec le bon séparateur
ifeq ($(OS),Windows_NT)
    fixpath = $(subst /,\,$1)
else
    fixpath = $1
endif

TARGET_DAGO = $(BUILD_DIR)/dago_life$(TARGET_EXT)
SRC_DAGO = src/core/dago_life.c src/core/resource_manager.c src/core/data_persistence.c \
			src/entities/player.c src/utils/mouse_func.c \
			src/utils/raylib_utils.c src/utils/text_func.c src/core/settings_manager.c \
			src/entities/timecycle.c src/utils/transition_behaviour.c src/core/music_manager.c\
			src/entities/weather.c src/ui/inventory.c src/ui/inventory_ui.c \
			src/entities/secondary_mission.c src/ui/sellnbuy_panel.c src/ui/minimap.c \
			src/ui/settings_ui.c src/core/menu_screen.c src/utils/key_management.c \
			src/core/game_screen.c src/core/logo_screen.c src/core/intro_screen.c src/core/over_screen.c \
			src/entities/camera.c src/entities/npc.c src/ui/dialogue.c

# Générer la liste des fichiers objets
OBJ_DAGO = $(patsubst src/%.c,$(OBJ_DIR)/%.o,$(SRC_DAGO))

# Cibles principales
all: $(OBJ_DIR) $(TARGET_DAGO)

# Règles de compilation des exécutables
$(TARGET_DAGO): $(OBJ_DAGO)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

# Règle générique pour compiler les .c en .o
$(OBJ_DIR)/%.o: src/%.c
ifeq ($(OS),Windows_NT)
	@if not exist "$(subst /,\,$(dir $@))" $(MKDIR) "$(subst /,\,$(dir $@))"
else
	@$(MKDIR) $(dir $@)
endif
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
ifeq ($(OS),Windows_NT)
	@if not exist "$(OBJ_DIR)" $(MKDIR) "$(subst /,\,$(OBJ_DIR))"
else
	$(MKDIR) $(OBJ_DIR)
endif

clean:
ifeq ($(OS),Windows_NT)
	@if exist "$(subst /,\,$(OBJ_DIR))" $(RMDIR) "$(subst /,\,$(OBJ_DIR))"
else
	$(RM) $(OBJ_DIR)/*.o
	$(RMDIR) $(OBJ_DIR)
endif

fclean: clean
ifeq ($(OS),Windows_NT)
	@if exist "$(subst /,\,$(TARGET_DAGO))" $(RM) "$(subst /,\,$(TARGET_DAGO))"
else
	$(RM) $(TARGET_DAGO)
endif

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
ifeq ($(OS),Windows_NT)
	$(CC) $(DISTCFLAGS) -o $(TARGET_DAGO) $(SRC_DAGO) $(LDFLAGS) $(DISTLIBS)
	@if not exist "release" $(MKDIR) release
	$(CP) "$(TARGET_DAGO)" release\
	@echo "Copie des DLL..."
	@if exist "$(RAYLIB_PATH)/bin/*.dll" $(CP) "$(RAYLIB_PATH)/bin/*.dll" release\
	@if exist "assets" $(CP) assets release\
	@if exist "docs/NORM.md" $(CP) docs/NORM.md release\
	@if exist "README.md" $(CP) README.md release\
	@echo "Compression de l'archive..."
	@if exist "C:\Program Files\7-Zip\7z.exe" ( \
		"C:\Program Files\7-Zip\7z.exe" a -tzip dago_life_dist.zip release\ \
	) else ( \
		echo "7-Zip non trouvé, création d'un simple zip..." \
		powershell Compress-Archive -Path release\* -DestinationPath dago_life_dist.zip \
	)
else
	$(CC) $(DISTCFLAGS) -o $(TARGET_DAGO) $(SRC_DAGO) $(LDFLAGS) $(DISTLIBS)
	@echo "Compilation réussie"
	@$(MKDIR) release/
	@$(CP) $(TARGET_DAGO) release/
	@RAYLIB_PATH=$$(ldd $(TARGET_DAGO) | grep libraylib.so | awk '{print $$3}'); \
	if [ -n "$$RAYLIB_PATH" ] && [ -f "$$RAYLIB_PATH" ]; then \
		echo "Copie de $$RAYLIB_PATH vers release/lib/"; \
		$(MKDIR) release/lib/; \
		$(CP) "$$RAYLIB_PATH" release/lib/; \
	else \
		echo "Avertissement: impossible de trouver libraylib.so. Veuillez vérifier votre installation."; \
	fi
	@$(CP) -r assets release/
	@$(CP) docs/NORM.md release/ 2>/dev/null || echo "docs/NORM.md non trouvé"
	@$(CP) README.md release/ 2>/dev/null || echo "README.md non trouvé"
	@$(TAR) dago_life_dist.tar.gz release/
endif
	@echo "Nettoyage..."
ifeq ($(OS),Windows_NT)
	@if exist "release" $(RMDIR) release
else
	@$(RMDIR) release
endif
	@echo "Archive créée avec succès !"

package: dist