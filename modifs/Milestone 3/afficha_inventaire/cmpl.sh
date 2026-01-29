#!/bin/bash
gcc main.c list_utils.c -g -I./include -L ./lib -lraylib -lm -ldl -lpthread -lGL -lrt -lX11 \
; ./a.out
