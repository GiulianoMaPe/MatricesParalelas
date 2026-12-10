# Makefile para el menu de pruebas de matriz paralela.
#
# Objetivos:
#   make          - compila el menu en C (y avisa si no hay go)
#   make menu     - compila solo el ejecutable del menu (C)
#   make matmul_go - compila el binario Go (requiere 'go' instalado)
#   make clean    - borra los ejecutables

CC      ?= gcc
CFLAGS  ?= -O2 -fopenmp -Wall -Wextra
GO      ?= go

.PHONY: all menu matmul_go clean help

all: menu
	@echo ""
	@echo "Menu compilado: ./menu"
	@echo ""
	@echo "Para compilar tambien el binario Go (requiere 'go' instalado):"
	@echo "    make matmul_go"

menu: menu.c
	$(CC) $(CFLAGS) -o menu menu.c

matmul_go: matmul_go.go
	$(GO) build -o matmul_go matmul_go.go

clean:
	rm -f menu matmul_go

help:
	@echo "Uso:"
	@echo "  make             compila el menu (C)"
	@echo "  make menu        igual que make"
	@echo "  make matmul_go   compila el binario Go (necesita go)"
	@echo "  make clean       borra ejecutables"
	@echo ""
	@echo "Luego ejecute: ./menu"
