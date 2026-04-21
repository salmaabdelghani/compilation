# ============================================================
#  Makefile — Interpréteur SQL (Flex + Bison)
#  Compatible Linux (Ubuntu/Debian)
#  Installer sur Linux : sudo apt install flex bison gcc
# ============================================================

CC      = gcc
CFLAGS  = -Wall -g
TARGET  = sql_parser

# Fichiers générés automatiquement
BISON_C = sql2.tab.c
BISON_H = sql2.tab.h
FLEX_C  = lex.yy.c

all: $(TARGET)

$(TARGET): $(BISON_C) $(FLEX_C)
	$(CC) $(CFLAGS) -o $(TARGET) $(BISON_C) $(FLEX_C) -lfl

$(BISON_C) $(BISON_H): sql2.y
	bison -d sql2.y

$(FLEX_C): sql2.l $(BISON_H)
	flex sql2.l

clean:
	rm -f $(TARGET) $(BISON_C) $(BISON_H) $(FLEX_C)

rebuild: clean all

.PHONY: all clean rebuild
