# Definition of folders with sources and executables
FOLDERS = Abteilung1.1 Abteilung1.2 Abteilung1.3 Abteilung1.4 Abteilung1.5 Abteilung1.6
SRC = Include/functions.c
CC = gcc
CFLAGS = -Wall -Wextra

# Executable file for main_menu
MAIN_MENU = mainmenu

# All folder compilation rule
all: $(MAIN_MENU) $(FOLDERS:%=%/main)

# Rule for compiling individual folder executables
%/main: %/main.c $(SRC)
	$(CC) $(CFLAGS) $^ -o $@

# Rule to compile main_menu.c
$(MAIN_MENU): main_menu.c $(SRC)
	$(CC) $(CFLAGS) -o $(MAIN_MENU) $^

# Cleanup (removal of executables)
clean:
	rm -f $(MAIN_MENU) $(FOLDERS:%=%/main)

.PHONY: all clean
