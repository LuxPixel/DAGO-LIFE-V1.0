#!/bin/bash

gcc ./src/*.c -o app -I./include \
-L./lib -lraylib -lm -ldl -lpthread -lGL -lrt -lX11 
