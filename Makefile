# Détection du système d'exploitation
ifeq ($(OS),Windows_NT)
    # Windows avec w64devkit (MinGW)
    CC = gcc
    CFLAGS = -Wall -Wextra -Werror -std=c99 -O2 -D_POSIX_C_SOURCE=200809L
    LIBS = -lraylib -lopengl32 -lgdi32 -lwinmm -mwindows
    # Pour une compilation sans fenêtre console (optionnel)
    # LIBS = -lraylib -lopengl32 -lgdi32 -lwinmm -mwindows -Wl,-subsystem,windows
    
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
endif

# Variables communes
BUILD_DIR = .
OBJ_DIR = ./objs

TARGET_DAGO = $(BUILD_DIR)/dago_life$(TARGET_EXT)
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
OBJ_DAGO = $(patsubst src/%.c,$(OBJ_DIR)/%.o,$(SRC_DAGO))

# Cibles principales
all: $(TARGET_DAGO)

# Règles de compilation des exécutables
$(TARGET_DAGO): $(OBJ_DAGO)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

# Règle générique pour compiler les .c en .o
$(OBJ_DIR)/%.o: src/%.c
	@$(MKDIR) $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	$(MKDIR) $(OBJ_DIR)

clean:
	$(RM) $(OBJ_DIR)/*.o
	$(RMDIR) $(OBJ_DIR)

fclean: clean
	$(RM) $(TARGET_DAGO)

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
	@echo "Compilation réussie"
	@$(MKDIR) release/
	@$(CP) $(TARGET_DAGO) release/
ifeq ($(OS),Windows_NT)
	# Sur Windows, copier les DLL nécessaires
	@echo "Copie des DLL..."
	@$(CP) $(RAYLIB_PATH)/bin/*.dll release/ 2>nul || echo "Aucune DLL trouvée"
else
	# Sur Linux, copier libraylib.so
	@RAYLIB_PATH=$$(ldd $(TARGET_DAGO) | grep libraylib.so | awk '{print $$3}'); \
	if [ -n "$$RAYLIB_PATH" ] && [ -f "$$RAYLIB_PATH" ]; then \
		echo "Copie de $$RAYLIB_PATH vers release/lib/"; \
		$(MKDIR) release/lib/; \
		$(CP) "$$RAYLIB_PATH" release/lib/; \
	else \
		echo "Avertissement: impossible de trouver libraylib.so. Veuillez vérifier votre installation."; \
	fi
endif
	@$(CP) -r assets release/
	@$(CP) docs/NORM.md release/ 2>nul || echo "docs/NORM.md non trouvé"
	@$(CP) README.md release/ 2>nul || echo "README.md non trouvé"
ifeq ($(OS),Windows_NT)
	# Compression avec 7-Zip (si installé)
	@if exist "C:\Program Files\7-Zip\7z.exe" ( \
		"C:\Program Files\7-Zip\7z.exe" a -tzip dago_life_dist.zip release/ \
	) else ( \
		echo "7-Zip non trouvé, création d'un simple zip avec tar..."; \
		tar -czf dago_life_dist.tar.gz release/ \
	)
else
	@$(TAR) dago_life_dist.tar.gz release/
endif
	@$(RMDIR) release
	@echo "Archive créée : dago_life_dist.tar.gz"

package: dist

# Pour spécifier le chemin de Raylib sur Windows
# Définissez RAYLIB_PATH dans l'environnement ou en ligne de commande
# Exemple: make RAYLIB_PATH=C:/raylib
ifeq ($(RAYLIB_PATH),)
    ifeq ($(OS),Windows_NT)
        # Chemin par défaut pour Raylib sur Windows
        RAYLIB_PATH ?= C:/raylib
    else
        RAYLIB_PATH ?= /usr/local
    endif
endif