BUILD := build
OPENSSL := $(shell brew --prefix openssl@3)

.PHONY: configure build run clean

configure:
	cmake -B $(BUILD) -DOPENSSL_ROOT_DIR=$(OPENSSL) -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

build: configure
	cmake --build $(BUILD)

run:
	./$(BUILD)/git-clone $(ARGS)	

build-run: build run	


clean:
	rm -rf $(BUILD)