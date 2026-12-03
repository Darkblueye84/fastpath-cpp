.PHONY: all test bench demo clean

BUILD_DIR := build

all:
	cmake -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Release
	cmake --build $(BUILD_DIR)

test: all
	ctest --test-dir $(BUILD_DIR) --output-on-failure

bench: all
	./$(BUILD_DIR)/fastpath_bench

demo: all
	FASTPATH_LIB=$(PWD)/$(BUILD_DIR)/libfastpath.so python3 python/demo.py

clean:
	rm -rf $(BUILD_DIR)