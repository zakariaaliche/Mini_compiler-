
CC      = gcc
FLEX    = flex
BISON   = bison

CFLAGS  = -Wall -Wextra -g -I. -std=c99
LDFLAGS =
RM      = rm -rf

BUILDDIR = build
TARGET   = prolang.exe

.PHONY: all clean test help

all: $(BUILDDIR) $(TARGET)

$(BUILDDIR):
	mkdir -p $@

# ==================== Generation ====================

$(BUILDDIR)/syn.tab.c $(BUILDDIR)/syn.tab.h: syn.y
	$(BISON) -d -o $(BUILDDIR)/syn.tab.c syn.y

$(BUILDDIR)/lex.yy.c: Lexical.l $(BUILDDIR)/syn.tab.h
	$(FLEX) -o $@ Lexical.l 2>/dev/null || ($(FLEX) Lexical.l && mv -f lex.yy.c $@)

# ==================== Compilation ====================

$(BUILDDIR)/TS.o: TS.c TS.h
	$(CC) $(CFLAGS) -c TS.c -o $@

$(BUILDDIR)/quad.o: quad.c quad.h TS.h
	$(CC) $(CFLAGS) -c quad.c -o $@

$(BUILDDIR)/syn.tab.o: $(BUILDDIR)/syn.tab.c $(BUILDDIR)/syn.tab.h
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILDDIR)/lex.yy.o: $(BUILDDIR)/lex.yy.c $(BUILDDIR)/syn.tab.h
	$(CC) $(CFLAGS) -c $< -o $@

# ==================== Linking ====================

$(TARGET): $(BUILDDIR)/TS.o $(BUILDDIR)/quad.o $(BUILDDIR)/syn.tab.o $(BUILDDIR)/lex.yy.o
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)
	@echo ""
	@echo "==> Compilateur ProLang construit : ./$(TARGET)"
	@echo ""

# ==================== Tests ====================

test: $(TARGET)
	@echo "================================================================"
	@echo "                      RUNNING TESTS"
	@echo "================================================================"
	@echo "Test 1 → Programme valide"
	@./$(TARGET) prog_valide.prolang && echo "   [SUCCESS]" || echo "   [FAILED]"
	@echo ""
	@echo "Test 2 → Erreurs semantiques"
	@./$(TARGET) prog_erreurs.prolang; echo "   [Done]"
	@echo ""
	@echo "Test 3 → Boucles et conditions"
	@./$(TARGET) prog_boucles.prolang && echo "   [SUCCESS]" || echo "   [FAILED]"
	@echo ""
	@echo "Test 4 → evaluate.prolang"
	@./$(TARGET) evaluate.prolang && echo "   [SUCCESS]" || echo "   [FAILED]"
	@echo ""
	@echo "Test 5 → Toutes erreurs semantiques"
	@./$(TARGET) prog_toutes_erreurs.prolang; echo "   [Done]"
	@echo ""
	@echo "Test 6 → Optimisation"
	@./$(TARGET) prog_optimisation.prolang && echo "   [SUCCESS]" || echo "   [FAILED]"
	@echo ""
	@echo "Test 7 → Iteration 1..5"
	@./$(TARGET) prog_iteration.prolang && echo "   [SUCCESS]" || echo "   [FAILED]"
	@echo "================================================================"

# ==================== Cleanup ====================

clean:
	$(RM) $(BUILDDIR) $(TARGET) output.asm lex.yy.c 2>/dev/null || true
	@echo "Nettoyage terminé."

# ==================== Help ====================

help:
	@echo "  make          - Construire le compilateur"
	@echo "  make test     - Lancer les tests"
	@echo "  make clean    - Nettoyer"
	@echo ""
	@echo "  ./prolang.exe fichier.prolang"
