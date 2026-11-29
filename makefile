SRC = src/main.c src/check_grid.c src/print_grid.c src/input.c src/drop_chip.c src/key_input.c src/select_column.c src/popout.c src/rotate.c src/freeze.c src/ability.c src/reset_animation.c 

connect_four: $(SRC) include/*.h
	gcc -Wall -Wextra -g -Iinclude $(SRC) -o connect_four

clean:
	rm -f connect_four connect_four.exe

.PHONY: clean
