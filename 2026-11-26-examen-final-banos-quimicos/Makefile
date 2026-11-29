SHELL := /bin/bash
.DEFAULT_GOAL := help

BUILD_DIR ?= build
COVERAGE_DIR ?= build-coverage
CMAKE ?= cmake
CTEST ?= ctest

.PHONY: help build run seed unseed clock advance set-date logs test test-filter coverage clean clean-build

##@ Ayuda

help: ## Muestra esta ayuda
	@awk 'BEGIN {FS = ":.*##"; printf "\nUso: make <target>\n"} \
		/^##@/ {printf "\n\033[1m%s\033[0m\n", substr($$0, 5)} \
		/^[a-zA-Z0-9_-]+:.*?##/ {printf "  \033[36m%-14s\033[0m %s\n", $$1, $$2}' $(MAKEFILE_LIST)

##@ Desarrollo

build: ## Configura y compila el proyecto
	$(CMAKE) -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Debug
	$(CMAKE) --build $(BUILD_DIR) -j

run: build ## Abre el menú de alquileres (vacío, salvo que haya un fixture pendiente)
	./$(BUILD_DIR)/qbgotec

seed: build ## Prepara los datos de demostración para el próximo arranque
	./$(BUILD_DIR)/qbgotec-seed write

unseed: build ## Descarta el fixture de demostración pendiente
	./$(BUILD_DIR)/qbgotec-seed clear

clock: build ## Muestra la fecha simulada
	./$(BUILD_DIR)/qbgotec-clock show

advance: build ## Avanza el reloj N días (DAYS=1)
	./$(BUILD_DIR)/qbgotec-clock advance $(or $(DAYS),1)

set-date: build ## Fija la fecha simulada (DATE=YYYY-MM-DD)
	@test -n "$(DATE)" || (echo "Uso: make set-date DATE=YYYY-MM-DD" >&2; exit 1)
	./$(BUILD_DIR)/qbgotec-clock set "$(DATE)"

logs: ## Muestra las últimas líneas de los logs
	@tail -n 40 logs/acciones.log logs/mensajes.log 2>/dev/null || true

##@ Tests

test: build ## Corre todos los tests (uno por caso)
	cd $(BUILD_DIR) && $(CTEST) --output-on-failure

test-filter: build ## Corre un subconjunto de tests (FILTER=regex)
	@test -n "$(FILTER)" || (echo "Uso: make test-filter FILTER=<regex>" >&2; exit 1)
	cd $(BUILD_DIR) && $(CTEST) -R "$(FILTER)" --output-on-failure

coverage: ## Genera la cobertura de src/ (requiere nix-shell con gcovr)
	$(CMAKE) -S . -B $(COVERAGE_DIR) -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=ON
	$(CMAKE) --build $(COVERAGE_DIR) -j
	cd $(COVERAGE_DIR) && $(CTEST) --output-on-failure
	nix-shell -p gcovr --run "gcovr -r .. --filter 'src/' --exclude '.*main.*\.cpp' --fail-under-line 80 ."

##@ Limpieza

clean: ## Borra build, cobertura, logs y runtime
	rm -rf $(BUILD_DIR) $(COVERAGE_DIR) logs runtime

clean-build: ## Borra solo los directorios de build
	rm -rf $(BUILD_DIR) $(COVERAGE_DIR)
