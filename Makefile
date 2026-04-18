# ==============================================================================
# Makefile - Orange Language Compiler (A4: Intermediate Code Generation)
#
# Targets:
#   make              Build the Orange compiler
#   make clean        Remove all generated files
#   make test         Run all test cases in lexer-only mode
#   make test-parse   Run all test cases in parser mode
#   make test-ir      Run A4 IR example programs
#   make gen-ir-examples  Save A4 IR outputs for the 10 required examples
#   make test-table   Show LALR(1) parsing table
#   make test-conflicts  Show conflict analysis report
#
# Prerequisites: flex, bison, gcc
# ==============================================================================

# ---- Toolchain ----
CC       = gcc
CFLAGS   = -Wall -g
LEX      = flex
YACC     = bison

# ---- Directories ----
SRCDIR   = src
BUILDDIR = build
TESTDIR  = tests

# ---- Output binary ----
TARGET   = orange

# ---- Generated files ----
LEX_SRC  = $(SRCDIR)/lexer.l
YACC_SRC = $(SRCDIR)/parser.y
AST_HDR  = $(SRCDIR)/ast.h
IR_HDR   = $(SRCDIR)/ir.h
LEX_OUT  = $(BUILDDIR)/lex.yy.c
YACC_OUT = $(BUILDDIR)/parser.tab.c
YACC_HDR = $(BUILDDIR)/parser.tab.h
YACC_RPT = $(BUILDDIR)/parser.output

# ---- A4 outputs ----
OUTDIR   = outputs

# ==============================================================================
# Build Rules
# ==============================================================================

.PHONY: all clean test test-parse test-table test-conflicts test-ir gen-ir-examples

all: $(TARGET)

$(BUILDDIR):
	@mkdir -p $(BUILDDIR)

# Step 1: Bison with -v flag to generate .output file for parsing table
$(YACC_OUT) $(YACC_HDR) $(YACC_RPT): $(YACC_SRC) $(AST_HDR) $(IR_HDR) | $(BUILDDIR)
	@echo "[BISON] Generating parser, token header, and state report..."
	$(YACC) -d -v -o $(YACC_OUT) $(YACC_SRC)

# Step 2: Flex
$(LEX_OUT): $(LEX_SRC) $(YACC_HDR) | $(BUILDDIR)
	@echo "[FLEX]  Generating lexical analyzer..."
	$(LEX) -o $(LEX_OUT) $(LEX_SRC)

# Step 3: Compile
$(TARGET): $(LEX_OUT) $(YACC_OUT)
	@echo "[GCC]   Compiling Orange compiler..."
	$(CC) $(CFLAGS) -I$(BUILDDIR) -I$(SRCDIR) -o $(TARGET) $(LEX_OUT) $(YACC_OUT)
	@echo ""
	@echo "  Build successful: ./$(TARGET)"
	@echo "  Usage:"
	@echo "    ./$(TARGET) -l <file.og>       Lexer mode (A2)"
	@echo "    ./$(TARGET)    <file.og>       Parser + IR mode (A4)"
	@echo "    ./$(TARGET) -a <file.og>       Parser + IR + AST/Derivation"
	@echo "    ./$(TARGET) -t <file.og>       Show parsing table"
	@echo "    ./$(TARGET) -c                 Show conflict report"
	@echo ""

# ==============================================================================
# Test Rules
# ==============================================================================

test: $(TARGET)
	@echo "========================================================"
	@echo "  Running Orange Lexer Tests"
	@echo "========================================================"
	@for f in $(TESTDIR)/*.og; do \
		echo ""; \
		echo "--- Testing: $$f ---"; \
		./$(TARGET) -l "$$f"; \
	done
	@echo ""
	@echo "  All tests completed."
	@echo "========================================================"

test-parse: $(TARGET)
	@echo "========================================================"
	@echo "  Running Orange Parser Tests (A3)"
	@echo "========================================================"
	@for f in $(TESTDIR)/*.og; do \
		echo ""; \
		echo "--- Testing: $$f ---"; \
		./$(TARGET) "$$f"; \
	done
	@echo ""
	@echo "  All tests completed."
	@echo "========================================================"

test-ir: $(TARGET)
	@echo "========================================================"
	@echo "  Running A4 IR Tests (Quadruple Generation)"
	@echo "========================================================"
	@for f in $(TESTDIR)/a4_test*.og; do \
		echo ""; \
		echo "--- IR Test: $$f ---"; \
		./$(TARGET) "$$f"; \
	done
	@echo ""
	@echo "  All A4 IR tests completed."
	@echo "========================================================"

gen-ir-examples: $(TARGET)
	@mkdir -p $(OUTDIR)
	@echo "========================================================"
	@echo "  Generating A4 IR Example Outputs in $(OUTDIR)/"
	@echo "========================================================"
	@for f in $(TESTDIR)/a4_test*.og; do \
		base=$$(basename "$$f" .og); \
		echo "[IR] $$f -> $(OUTDIR)/$${base}.txt"; \
		./$(TARGET) "$$f" > "$(OUTDIR)/$${base}.txt"; \
	done
	@echo ""
	@echo "  Example IR outputs generated in $(OUTDIR)/"
	@echo "========================================================"

test-table: $(TARGET)
	@echo "========================================================"
	@echo "  Showing LALR(1) Parsing Table"
	@echo "========================================================"
	@./$(TARGET) -t $(TESTDIR)/test1_basic.og

test-conflicts: $(TARGET)
	@echo "========================================================"
	@echo "  Showing Conflict Analysis Report"
	@echo "========================================================"
	@./$(TARGET) -c

# ==============================================================================
# Clean
# ==============================================================================

clean:
	@echo "Cleaning generated files..."
	rm -rf $(BUILDDIR) $(TARGET)
	@echo "Clean complete."
