C = gcc
CFLAGS =-std=c11 -Wall -Werror
LDLIBS= -lm
CPPCHECK = cppcheck --enable=performance --error-exitcode=1
FORMAT_CODE = uncrustify --no-backup --replace -q *.c
OUTPUT = adventure
all:adventure

$(OUTPUT): main.o backpack.o item.o command.o container.o game.o room.o parser.o world.o
	@$(FORMAT_CODE) *.c||true
	@$(CPPCHECK) *.c
	@$(CC) $(CFLAGS) $^ -o $@ $(LDLIBS)
main.o: main.c
	@$(FORMAT_CODE) *.c||true
	@$(CPPCHECK) *.c
	@echo "Building main module"
	@$(CC) $(CFLAGS) -c $^ -o $@ $(LDLIBS)
backpack.o: backpack.c
	@$(FORMAT_CODE) *.c||true
	@$(CPPCHECK) *.c
	@echo "Building backpack module"
	@$(CC) $(CFLAGS) -c $^ -o $@ $(LDLIBS)
item.o: item.c
	@$(FORMAT_CODE) *.c||true
	@$(CPPCHECK) *.c
	@echo "Building item module"
	@$(CC) $(CFLAGS) -c $^ -o $@ $(LDLIBS)
command.o: command.c
	@$(FORMAT_CODE) *.c||true
	@$(CPPCHECK) *.c
	@echo "Building command module"
	@$(CC) $(CFLAGS) -c $^ -o $@ $(LDLIBS)
room.o: room.c
	@$(FORMAT_CODE) *.c||true
	@$(CPPCHECK) *.c
	@echo "Building room module"
	@$(CC) $(CFLAGS) -c $^ -o $@ $(LDLIBS)
game.o: game.c
	@$(FORMAT_CODE) *.c||true
	@$(CPPCHECK) *.c
	@echo "Building game module"
	@$(CC) $(CFLAGS) -c $^ -o $@ $(LDLIBS)
parser.o: parser.c
	@$(FORMAT_CODE) *.c||true
	@$(CPPCHECK) *.c
	@echo "Building parcer module"
	@$(CC) $(CFLAGS) -c $^ -o $@ $(LDLIBS)
world.o: world.c
	@$(FORMAT_CODE) *.c||true
	@$(CPPCHECK) *.c
	@echo "Building world module"
	@$(CC) $(CFLAGS) -c $^ -o $@ $(LDLIBS)
clean:
	rm -rf *.o $(OUTPUT)
