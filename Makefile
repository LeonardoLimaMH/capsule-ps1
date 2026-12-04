# Yu-Gi-Oh! Monster Capsule Breed & Battle (SLPM-86096) - decompilação
# Executar dentro do container do toolchain:  ./run.sh make [alvo]


# erro em qualquer etapa do pipe (cpp | cc1 | maspsx) falha o build
SHELL       := /bin/bash
.SHELLFLAGS := -o pipefail -c
BUILD_DIR   := build
CROSS       := mips-linux-gnu-
AS          := $(CROSS)as
LD          := $(CROSS)ld
OBJCOPY     := $(CROSS)objcopy
CPP         := $(CROSS)cpp
PYTHON      := python3
SPLAT       := splat split

# Compilador original: GCC 2.7.2 (cc1 do PsyQ) + maspsx (emula o ASPSX)
.DELETE_ON_ERROR:  # objeto de compilação que falhou não pode ficar para trás

GCC_VERSION ?= 2.7.2-psx
CC1         := /opt/gcc-$(GCC_VERSION)/cc1
# compilador por arquivo (config/compilers.txt: "src/x/y.c 2.8.1-psx"); padrão: GCC_VERSION
cc1_for      = /opt/gcc-$(or $(shell awk '$$1=="$(1)"{print $$2}' config/compilers.txt 2>/dev/null),$(GCC_VERSION))/cc1
MASPSX      := $(PYTHON) tools/psx_as.py
# perfil das bibliotecas PsyQ (config/g0fill.txt): -G0 + delay slot do ASPSX antigo
g0fill_for   = $(shell grep -qx '$(1)' config/g0fill.txt 2>/dev/null && echo 1)
# bibliotecas da PsyQ 4.0 (config/sdk_o3.txt): -O3 -funsigned-char, como o build da Sony
# objetos do SDK compilados sem o 2o CSE (config/nocse2.txt): -fno-rerun-cse-after-loop; o endereco-base
# das variaveis da libds fica num registrador (com o 2o CSE o endereco volta a ser absoluto)
sdkflags_for = $(shell grep -qx '$(1)' config/sdk_o3.txt 2>/dev/null && echo -O3 -funsigned-char) \
               $(shell grep -qx '$(1)' config/nocse2.txt 2>/dev/null && echo -fno-rerun-cse-after-loop)
spfill_for   = $(shell grep -qx '$(1)' config/spfill.txt 2>/dev/null && echo --sp)
MASPSX_NOAS := --aspsx-version=2.79 --expand-div --use-comm-section --dont-force-G0
MASPSX_FLAGS:= --aspsx-version=2.79 --expand-div --use-comm-section --dont-force-G0 --run-assembler --gnu-as-path $(AS) \
               -EL -Iinclude -march=r3000 -mtune=r3000 -no-pad-sections -O1 -G8

CPP_FLAGS   := -Iinclude -Iinclude/psyq -undef -Wall -lang-c -nostdinc \
               -D__GNUC__=2 -D__OPTIMIZE__ -Dmips -D__mips__ -D__mips -Dpsx -D__psx__ -D__psx \
               -D_PSYQ -D__EXTENSIONS__ -D_MIPSEL -D_LANGUAGE_C -DLANGUAGE_C -DUSE_INCLUDE_ASM
CC_FLAGS    := -O2 -G8 -quiet -mcpu=3000 -fgnu-linker -mgas -msoft-float -gcoff
AS_FLAGS    := -EL -Iinclude -march=r3000 -mtune=r3000 -no-pad-sections -O1 -G0

# --- executáveis: nome -> arquivo original ------------------------------------
TARGETS     := yuugi slpm chess raise etc
yuugi_ORIG  := disc/YUUGI.EXE
slpm_ORIG   := disc/SLPM_860.96
chess_ORIG  := disc/MASTER/PSF/CHESS.BIN
raise_ORIG  := disc/MASTER/PSF/RAISE.BIN
etc_ORIG    := disc/MASTER/PSF/ETC.BIN

.PHONY: all clean split check progress report test bench wip catalog
.SECONDEXPANSION:

all: check

define TARGET_RULES
$(1)_C_SRCS   := $$(shell find src/$(1) -name '*.c' 2>/dev/null)
$(1)_S_SRCS   := $$(shell find asm/$(1) -name '*.s' -not -path '*/nonmatchings/*' 2>/dev/null)
$(1)_OBJS     := $$(patsubst %,$(BUILD_DIR)/%.o,$$($(1)_C_SRCS) $$($(1)_S_SRCS))

$(BUILD_DIR)/$(1).elf: $$($(1)_OBJS) $(BUILD_DIR)/$(1).ld config/extra_syms.$(1).ld
	+$$(MAKE) --no-print-directory $$(patsubst %,$(BUILD_DIR)/%.o,$$(shell find src/$(1) -name '*.c' 2>/dev/null) $$(shell find asm/$(1) -name '*.s' -not -path '*/nonmatchings/*' 2>/dev/null))
	$(LD) -EL -nostdlib --no-check-sections -Map $(BUILD_DIR)/$(1).map \
	    -T $(BUILD_DIR)/$(1).ld \
	    -T config/undefined_syms_auto.$(1).txt -T config/undefined_funcs_auto.$(1).txt \
	    -T config/extra_syms.$(1).ld \
	    -o $$@

$$($(1)_OBJS): | $(BUILD_DIR)/$(1).ld

$(BUILD_DIR)/$(1).exe: $(BUILD_DIR)/$(1).elf
	$(OBJCOPY) -O binary $$< $$@
endef
$(foreach t,$(TARGETS),$(eval $(call TARGET_RULES,$(t))))

$(BUILD_DIR)/%.ld: config/%.yaml
	$(SPLAT) $<
	$(PYTHON) tools/postsplit.py asm
	$(PYTHON) tools/full_asm.py $*
	$(PYTHON) tools/ldpad.py $*

# Um .c depende de todos os .s que ele inclui via INCLUDE_ASM
# (src/<alvo>/<arq>.c -> asm/<alvo>/nonmatchings/<arq>/*.s)
C_ASM_DEPS = $$(wildcard asm/$$(dir $$*)nonmatchings/$$(notdir $$*)/*.s)

$(BUILD_DIR)/src/%.c.o: src/%.c $(C_ASM_DEPS) include/macro.inc $$(wildcard include/*.h) $$(wildcard config/compilers.txt) $$(wildcard config/g0fill.txt) $$(wildcard config/sdk_o3.txt) $$(wildcard config/nocse2.txt) $$(wildcard config/spfill.txt) $(wildcard config/rawdiv.*.txt) $(wildcard config/destload.*.txt) tools/aspsx_fill.py tools/psx_as.py
	@mkdir -p $(dir $@)
	$(if $(call g0fill_for,$<),\
	  $(CPP) $(CPP_FLAGS) $< | $(call cc1_for,$<) $(subst -G8,-G0,$(CC_FLAGS)) $(call sdkflags_for,$<) | $(MASPSX) --target $(firstword $(subst /, ,$*)) $(MASPSX_NOAS) | $(PYTHON) tools/aspsx_fill.py $(call spfill_for,$<) | $(AS) $(AS_FLAGS) -o $@,\
	  $(CPP) $(CPP_FLAGS) $< | $(call cc1_for,$<) $(CC_FLAGS) $(call sdkflags_for,$<) | $(MASPSX) --target $(firstword $(subst /, ,$*)) $(MASPSX_FLAGS) -o $@)

$(BUILD_DIR)/%.s.o: %.s include/macro.inc
	@mkdir -p $(dir $@)
	$(AS) $(AS_FLAGS) -o $@ $<

check: $(foreach t,$(TARGETS),$(BUILD_DIR)/$(t).exe)
	@$(PYTHON) tools/check.py $(foreach t,$(TARGETS),$(BUILD_DIR)/$(t).exe:$($(t)_ORIG))

split:
	$(foreach t,$(TARGETS),$(SPLAT) config/$(t).yaml;)
	$(PYTHON) tools/postsplit.py asm
	$(PYTHON) tools/full_asm.py $(TARGETS)
	$(PYTHON) tools/ldpad.py $(TARGETS)

progress:
	@$(PYTHON) tools/progress.py

# relatório do objdiff para o ByteMatch (build/objdiff/); o envio é feito no host:
# python tools/objdiff_report.py --upload
report:
	$(PYTHON) tools/objdiff_report.py

test:
	@$(PYTHON) -m pytest -q tests

# bancada fixa do pipeline automático (docs/PROCESS.md); ex.: make bench LABEL=teste
bench:
	$(PYTHON) tools/full_asm.py
	$(PYTHON) tools/bench.py --run $(or $(LABEL),manual)

# recompila as hipóteses do trabalho manual e atualiza docs/wip/STATUS.md
wip:
	$(PYTHON) tools/wip.py check

# confere o disco extraído contra config/disc_files.txt
catalog:
	$(PYTHON) tools/disc_catalog.py --check

clean:
	rm -rf $(BUILD_DIR)
