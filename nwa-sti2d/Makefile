# NOTE: the device part follows numworks/epsilon-sample-app-c; confirm names there.
NWLINK ?= npx --yes -- nwlink@0.0.19
CC = arm-none-eabi-gcc
BUILD = output
SRC = src/main.c src/ui.c src/screens.c src/search.c src/wrap.c src/fmt.c src/mini_libc.c src/content_data.c src/blockblast.c src/chess.c src/game_blockblast.c src/game_chess.c
CFLAGS = -std=c11 -DNWA_DEVICE -Os -Wall -ffunction-sections -fdata-sections -Isrc $(shell $(NWLINK) eadk-cflags-device)
LDFLAGS = -Wl,--relocatable -Wl,-e,main -Wl,--gc-sections -nostartfiles

.PHONY: gen test check-ui build clean
gen:
	python3 tools/gen_content.py
test: gen
	sh tests/run_tests.sh
	$(MAKE) check-ui
check-ui:
	gcc -fsyntax-only -std=c11 -Wall -Wextra -Werror -Itests/stub -Isrc $(SRC)
	gcc -fsyntax-only -std=c11 -Wall -Wextra -Werror -ffreestanding -DNWA_DEVICE -Isrc src/mini_libc.c
build: gen
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) $(SRC) $(LDFLAGS) -o $(BUILD)/app.elf
	$(NWLINK) png-icon-o assets/icon.png $(BUILD)/icon.o 2>/dev/null || true
	$(NWLINK) elf-to-nwa $(BUILD)/app.elf $(BUILD)/app.nwa
	@sz=$$(stat -c %s $(BUILD)/app.nwa); echo "app.nwa = $$sz octets"; \
	 [ $$sz -lt 1000000 ] || { echo "ERREUR: .nwa trop gros, reduire les fiches"; exit 1; }
clean:
	rm -rf $(BUILD) build
