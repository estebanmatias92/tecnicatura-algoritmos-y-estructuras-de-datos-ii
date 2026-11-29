BUILD_DIR ?= build
COVERAGE_DIR ?= build-coverage
CMAKE ?= cmake
CTEST ?= ctest

.PHONY: build run test coverage clean

build:
	$(CMAKE) -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Debug
	$(CMAKE) --build $(BUILD_DIR) -j

run: build
	./$(BUILD_DIR)/qbgotec

test: build
	cd $(BUILD_DIR) && $(CTEST) --output-on-failure

coverage:
	$(CMAKE) -S . -B $(COVERAGE_DIR) -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=ON
	$(CMAKE) --build $(COVERAGE_DIR) -j
	cd $(COVERAGE_DIR) && $(CTEST) --output-on-failure
	nix-shell -p gcovr --run "gcovr -r .. --filter 'src/' --exclude '.*main.cpp' --fail-under-line 80 ."

clean:
	rm -rf $(BUILD_DIR) $(COVERAGE_DIR)
