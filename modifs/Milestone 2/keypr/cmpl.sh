#!/bin/bash
gcc  src/main.c src/utils/*.c -g -I./include -L ./lib -lraylib -lm -ldl -lpthread -lGL -lrt -lX11; \
./a.out;                                                                    
