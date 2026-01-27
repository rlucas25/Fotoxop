# ==========================================================
# Makefile - FotoXop
# ==========================================================

# Use "make ASAN=1" quando quiser ligar com AddressSanitizer
ASAN ?= 0

BASE_CFLAGS = -O0 -std=c11 -Wall -Werror -Wextra -Wno-sign-compare -Wno-unused-parameter -Wno-unused-variable -Wshadow
CLIBS = -lm
PKG = $(shell pkg-config --cflags --libs gtk+-3.0)
EXECUTAVEL = FotoXop.exe

ifeq ($(ASAN),1)
	SANITIZE = -fsanitize=address,undefined,leak
else
	SANITIZE =
endif

CFLAGS = $(BASE_CFLAGS) $(SANITIZE)
LDFLAGS = $(SANITIZE)

OBJS = main.o Cor.o Filtros.o Imagem.o AVL.o Lista.o Pilha.o UI.o Testes.o Util.o

all: $(EXECUTAVEL)

$(EXECUTAVEL): $(OBJS)
	@echo "🔧 Ligando objetos e gerando executável..."
	@gcc $(OBJS) $(CLIBS) $(LDFLAGS) $(PKG) -o $(EXECUTAVEL)
	@echo "✅ Compilação concluída."
	@echo "🚀 Para executar o programa digite ./$(EXECUTAVEL) no terminal."

%.o: %.c
	@echo "🧩 Compilando $<"
	@gcc $(CFLAGS) $(PKG) -c $< -o $@

.PHONY: clean run

clean:
	@echo "🧹 Limpando arquivos compilados..."
	@rm -rf *.o $(EXECUTAVEL)
	@echo "🧼 Diretório limpo!"

run: $(EXECUTAVEL)
	@echo "🚀 Executando o programa"
ifeq ($(ASAN),1)
	@ASAN_OPTIONS=detect_leaks=1 LSAN_OPTIONS=suppressions=gtk.supp:print_suppressions=0 ./$(EXECUTAVEL)
else
	@./$(EXECUTAVEL)
endif
