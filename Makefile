CC = gcc
CFLAGS = -Wall -std=c99 -O2
LIBS = -lraylib -lm -ldl -lpthread -lGL -lX11

BUILD_DIR = ./build

TARGET_DAGO = $(BUILD_DIR)/dago_life
SRC_DAGO = scripts/data_management.c scripts/main.c scripts/player.c scripts/mouse_func.c \
			scripts/raylib_utils.c scripts/text_func.c scripts/settings_manager.c

TARGET_SETTINGS = $(BUILD_DIR)/settings
SRC_SETTINGS = scripts/settings_ui.c scripts/settings_manager.c scripts/key_management.c \

all: $(TARGET_DAGO) $(TARGET_SETTINGS)

$(TARGET_DAGO): $(SRC_DAGO)
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $(SRC_DAGO) $(LIBS)

$(TARGET_SETTINGS): $(SRC_SETTINGS)
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $(SRC_SETTINGS) $(LIBS)

clean:
	rm -f $(TARGET_DAGO) $(TARGET_SETTINGS)

rebuild: clean all